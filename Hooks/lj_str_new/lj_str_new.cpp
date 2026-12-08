#include "lj_str_new.h"
#include "../../Lua/Lua.h"

// LuaJIT headers for ya
// We are missing some stuff but this is enough

#include <cstdint>
#include <string>
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"
bool IsBadReadPtr(void* p)
{
    MEMORY_BASIC_INFORMATION mbi = { 0 };
    if (::VirtualQuery(p, &mbi, sizeof(mbi)))
    {
        DWORD mask = (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY);
        bool b = !(mbi.Protect & mask);
        // check the page is not a guard page
        if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) b = true;

        return b;
    }
    return true;
}

namespace LJ
{
    typedef int (*lua_CFunction)(void* L);
#define LJ_ALIGN(n)	__declspec(align(n))
#define LJ_ENDIAN_LOHI(lo, hi)		lo hi

    /* Memory reference */
    typedef struct MRef {
        uint64_t ptr64;	/* True 64 bit pointer. */
    } MRef;

    /* GCobj reference */
    typedef struct GCRef {
        uint64_t gcptr64;	/* True 64 bit pointer. */
    } GCRef;

    /* Frame link. */
    typedef union {
        int32_t ftsz;		/* Frame type and size of previous frame. */
        MRef pcr;		/* Or PC for Lua frames. */
    } FrameLink;

    /* Tagged value. */
    typedef LJ_ALIGN(8) union TValue {
        uint64_t u64;		/* 64 bit pattern overlaps number. */
        double n;		/* Number object overlaps split tag/value object. */
#if LJ_GC64
        GCRef gcr;		/* GCobj reference with tag. */
        int64_t it64;
        struct {
            LJ_ENDIAN_LOHI(
                int32_t i;	/* Integer value. */
            , uint32_t it;	/* Internal object tag. Must overlap MSW of number. */
                )
        };
#else
        struct {
            LJ_ENDIAN_LOHI(
                union {
                GCRef gcr;	/* GCobj reference (if any). */
                int32_t i;	/* Integer value. */
            };
            , uint32_t it;	/* Internal object tag. Must overlap MSW of number. */
                )
        };
#endif
#if LJ_FR2
        int64_t ftsz;		/* Frame type and size of previous frame, or PC. */
#else
        struct {
            LJ_ENDIAN_LOHI(
                GCRef func;	/* Function for next frame (or dummy L). */
            , FrameLink tp;	/* Link to previous frame. */
                )
        } fr;
#endif
        struct {
            LJ_ENDIAN_LOHI(
                uint32_t lo;	/* Lower 32 bits of number. */
            , uint32_t hi;	/* Upper 32 bits of number. */
                )
        } u32;
    } TValue;

    /* Common GC header for all collectable objects. */
#define GCHeader	GCRef nextgc; uint8_t marked; uint8_t gct

#define GCfuncHeader \
    GCHeader; uint8_t ffid; uint8_t nupvalues; \
    GCRef env; GCRef gclist; MRef pc

    typedef struct GCfuncC {
        GCfuncHeader;
        lua_CFunction f;	/* C function to be called. */
        TValue upvalue[1];	/* Array of upvalues (TValue). */
    } GCfuncC;

    typedef struct GCfuncL {
        GCfuncHeader;
        GCRef uvptr[1];	/* Array of _pointers_ to upvalue objects (GCupval). */
    } GCfuncL;

    typedef union GCfunc {
        GCfuncC c;
        GCfuncL l;
    } GCfunc;

    typedef uint32_t MSize;

    /* Per-thread state object. */
    struct lua_State {
        GCHeader;
        uint8_t dummy_ffid;	/* Fake FF_C for curr_funcisL() on dummy frames. */
        uint8_t status;	/* Thread status. */
        MRef glref;		/* Link to global state. */
        GCRef gclist;		/* GC chain. */
        TValue* base;		/* Base of currently executing function. */
        TValue* top;		/* First free slot in the stack. */
        MRef maxstack;	/* Last free slot in the stack. */
        MRef stack;		/* Stack base. */
        GCRef openupval;	/* List of open upvalues in the stack. */
        GCRef env;		/* Thread environment (table of globals). */
        void* cframe;		/* End of C stack frame chain. */
        MSize stacksize;	/* True stack size (incl. LJ_STACK_EXTRA). */
    };

    typedef struct GChead {
        GCHeader;
        uint8_t unused1;
        uint8_t unused2;
        GCRef env;
        GCRef gclist;
        GCRef metatable;
    } GChead;

    typedef uint32_t StrHash;	/* String hash value. */
    typedef uint32_t StrID;		/* String ID. */

    /* String object header. String payload follows. */
    typedef struct GCstr {
        GCHeader;
        uint8_t reserved;	/* Used by lexer for fast lookup of reserved words. */
        uint8_t hashalg;	/* Hash algorithm. */
        StrID sid;		/* Interned string ID. */
        StrHash hash;		/* Hash of string. */
        MSize len;		/* Size of string. */
    } GCstr;

    /* Userdata object. Payload follows. */
    typedef struct GCudata {
        GCHeader;
        uint8_t udtype;	/* Userdata type. */
        uint8_t unused2;
        GCRef env;		/* Should be at same offset in GCfunc. */
        MSize len;		/* Size of payload. */
        GCRef metatable;	/* Must be at same offset in GCtab. */
        uint32_t align1;	/* To force 8 byte alignment of the payload. */
    } GCudata;

    /* C data object. Payload follows. */
    typedef struct GCcdata {
        GCHeader;
        uint16_t ctypeid;	/* C type ID. */
    } GCcdata;

    /* Prepended to variable-sized or realigned C data objects. */
    typedef struct GCcdataVar {
        uint16_t offset;	/* Offset to allocated memory (relative to GCcdata). */
        uint16_t extra;	/* Extra space allocated (incl. GCcdata + GCcdatav). */
        MSize len;		/* Size of payload. */
    } GCcdataVar;

    typedef int32_t BCLine;  /* Bytecode line number. */

    typedef struct GCproto {
        GCHeader;
        uint8_t numparams;	/* Number of parameters. */
        uint8_t framesize;	/* Fixed frame size. */
        MSize sizebc;		/* Number of bytecode instructions. */
        uint32_t unused_gc64;
        GCRef gclist;
        MRef k;		/* Split constant array (points to the middle). */
        MRef uv;		/* Upvalue list. local slot|0x8000 or parent uv idx. */
        MSize sizekgc;	/* Number of collectable constants. */
        MSize sizekn;		/* Number of lua_Number constants. */
        MSize sizept;		/* Total size including colocated arrays. */
        uint8_t sizeuv;	/* Number of upvalues. */
        uint8_t flags;	/* Miscellaneous flags (see below). */
        uint16_t trace;	/* Anchor for chain of root traces. */
        /* ------ The following fields are for debugging/tracebacks only ------ */
        GCRef chunkname;	/* Name of the chunk this function was defined in. */
        BCLine firstline;	/* First line of the function definition. */
        BCLine numline;	/* Number of lines for the function definition. */
        MRef lineinfo;	/* Compressed map from bytecode ins. to source line. */
        MRef uvinfo;		/* Upvalue names. */
        MRef varinfo;		/* Names and compressed extents of local variables. */
    } GCproto;

    typedef struct GCupval {
        GCHeader;
        uint8_t closed;	/* Set if closed (i.e. uv->v == &uv->u.value). */
        uint8_t immutable;	/* Immutable value. */
        union {
            TValue tv;		/* If closed: the value itself. */
            struct {		/* If open: double linked list, anchored at thread. */
                GCRef prev;
                GCRef next;
            };
        };
        MRef v;		/* Points to stack slot (open) or above (closed). */
        uint32_t dhash;	/* Disambiguation hash: dh1 != dh2 => cannot alias. */
    } GCupval;

    typedef struct GCtab {
        GCHeader;
        uint8_t nomm;		/* Negative cache for fast metamethods. */
        int8_t colo;		/* Array colocation. */
        MRef array;		/* Array part. */
        GCRef gclist;
        GCRef metatable;	/* Must be at same offset in GCudata. */
        MRef node;		/* Hash part. */
        uint32_t asize;	/* Size of array part (keys [0, asize-1]). */
        uint32_t hmask;	/* Hash part mask (size of hash part - 1). */
        MRef freetop;		/* Top of free elements. */
    } GCtab;

    typedef union GCobj {
        GChead gch;
        GCstr str;
        GCupval uv;
        lua_State th;
        GCproto pt;
        GCfunc fn;
        GCcdata cd;
        GCtab tab;
        GCudata ud;
    } GCobj;
}

#define LJ_TNIL			(~0u)
#define LJ_TFALSE		(~1u)
#define LJ_TTRUE		(~2u)
#define LJ_TLIGHTUD		(~3u)
#define LJ_TSTR			(~4u)
#define LJ_TUPVAL		(~5u)
#define LJ_TTHREAD		(~6u)
#define LJ_TPROTO		(~7u)
#define LJ_TFUNC		(~8u)
#define LJ_TTRACE		(~9u)
#define LJ_TCDATA		(~10u)
#define LJ_TTAB			(~11u)
#define LJ_TUDATA		(~12u)
/* This is just the canonical number type used in some places. */
#define LJ_TNUMX		(~13u)

#define mref(r, t)	((t *)(void *)(r).ptr64)
#define mrefu(r)	((r).ptr64)

#define setmref(r, p)	((r).ptr64 = (uint64_t)(void *)(p))
#define setmrefu(r, u)	((r).ptr64 = (uint64_t)(u))
#define setmrefr(r, v)	((r).ptr64 = (v).ptr64)

#define tvref(r)	(mref(r, LJ::TValue))

using LJStrNewFn = __int64(__fastcall*)(LJ::lua_State* L, const char* str, size_t lenx);
LJStrNewFn lj_str_new_o = nullptr;

// 40 56 57 41 55
// 
// How this works:
// In any obfuscation routine we need to deserialize and decrypt strings into their actual constants
// Or else obfuscation fails...
// We can break this point-of-failure by detouring lj_str_new
static bool is_running = false; // This prevents cascading iterations
__int64 __fastcall hkLJStrNew(LJ::lua_State* L, const char* str, size_t lenx) {
    if (!g_bVerbosing || lenx <= 2 || !str) { // Yea typically strings this small can be ignored...
        return lj_str_new_o(L, str, lenx);
    }

    // In this if-statement, check if its a client-state!
    if (g_rClient && L == (LJ::lua_State*)g_rClient->GetState()) {
        is_running = true;
        LJ::TValue* frame = L->base;

        // This can be buggy since we aren't always in the state machine - WholeCream
        /*Debug::lua_Debug ar;
        if (Debug::lua_getstack(L, 0, &ar)) {
            uint32_t offset = (uint32_t)ar.i_ci & 0xffff;
            uint32_t size = (uint32_t)ar.i_ci >> 16;
            if (offset) {
                frame = tvref(L->stack) + offset; //L->base;
            }
        }*/

        if (!frame) {
            // Invalid Offset
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        uint64_t masked_ptr = ((frame - 1)->gcr.gcptr64) & (((uint64_t)1 << 47) - 1);
        if (!masked_ptr) {
            // Invalid Offset
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        LJ::GCobj* obj = (LJ::GCobj*)masked_ptr;
        if (!obj) {
            // Invalid Offset
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        LJ::GCfunc* fn = &(obj->fn);
        if (!fn || fn == nullptr || IsBadReadPtr(&fn->l)) {
            // Invalid Offset
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        if (fn->l.gct != ~LJ_TPROTO && fn->l.gct != ~LJ_TFUNC && fn->l.gct != ~LJ_TTHREAD) {
            // Not a function
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        if ((fn->l.gct == ~LJ_TPROTO || fn->l.gct == ~LJ_TFUNC) && fn->l.ffid != 0) {
            // Not a lua function
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        LJ::GCproto* proto = (LJ::GCproto*)(mref((fn)->l.pc, char) - sizeof(LJ::GCproto));
        if (!proto) {
            // Not a lua function
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        LJ::GCstr* proto_name = ((&((LJ::GCobj*)(((proto)->chunkname)).gcptr64)->str));
        if (!proto_name) {
            // Not a lua function
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        const char* source = ((const char*)((proto_name)+1));

        if (IsBadReadPtr(proto_name) || IsBadReadPtr((void*)source))
        {
            is_running = false;
            return lj_str_new_o(L, str, lenx);
        }

        if (strstr(source, g_strVerboseSrc) != nullptr) {
            printf("%.*s\n", (int)lenx, str);



            /*
            Callbacks.Call("Verbose", [&str](ILuaInterface* LUA) {
                LUA->PushString(str);
                return 2;
            }, EMPTY_CALLBACK_RETURN);
            */
            // Now we know the source here, we can determine if the string is coming from the targeted file.
            // Also note, you can filter out non-readable characters, if you like...
            // Ex: ^[%w%s\\!\\\"()%[%]%{%}%<%>%/|:;%_%='`~?,@#%$%%%^&*%-%+%.]+$ (this is a string.match regex, not actual regex...)

            // so a recap here is to print out if the source matches what you want
            // and then use variable str & lenx to print it out.
        }
        is_running = false;
    }

    return lj_str_new_o(L, str, lenx);
}


void LJStrNew::Create() {
    MH_CreateHook((void*)Memory::FindSignature("lua_shared.dll", "40 56 57 41 55"), &hkLJStrNew, reinterpret_cast<void**>(&lj_str_new_o));
    Log(LT_SCS, "Hooked lj_str_new");
}

void LJStrNew::Destroy() {}