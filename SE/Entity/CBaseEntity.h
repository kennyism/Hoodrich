#pragma once
#include "../../Util/Util.h"

#include "NVar/NVar.h"
#include "../Classes/Const.h"
#include "../Classes/DataMap.h"

class Vector; 

// NOTE: All of these are commented out; NotifyShouldTransmit actually
// has all these in them. Left it as an enum in case we want to go back though
enum DataUpdateType_t {
	DATA_UPDATE_CREATED = 0,	// indicates it was created +and+ entered the pvs
	DATA_UPDATE_DATATABLE_CHANGED,
};

class IHandleEntity {
public:
	virtual ~IHandleEntity() {}
	virtual void SetRefEHandle(const uint32_t& handle) = 0;
	virtual const uint32_t& GetRefEHandle() const = 0;
};

class IClientNetworkable : public IHandleEntity  {
public:
	// Gets at the containing class...
	virtual void* GetIClientUnknown() = 0;

	// Called by the engine when the server deletes the entity.
	virtual void Release() = 0;

	// Supplied automatically by the IMPLEMENT_CLIENTCLASS macros.
	virtual void* GetClientClass() = 0;

	// This tells the entity what the server says for ShouldTransmit on this entity.
	// Note: This used to be EntityEnteredPVS/EntityRemainedInPVS/EntityLeftPVS.
	virtual void			NotifyShouldTransmit(void) = 0;



	//
	// NOTE FOR ENTITY WRITERS: 
	//
	// In 90% of the cases, you should hook OnPreDataChanged/OnDataChanged instead of 
	// PreDataUpdate/PostDataUpdate.
	//
	// The DataChanged events are only called once per frame whereas Pre/PostDataUpdate
	// are called once per packet (and sometimes multiple times per frame).
	//
	// OnDataChanged is called during simulation where entity origins are correct and 
	// attachments can be used. whereas PostDataUpdate is called while parsing packets
	// so attachments and other entity origins may not be valid yet.
	//

	virtual void			OnPreDataChanged(DataUpdateType_t updateType) = 0;
	virtual void			OnDataChanged(DataUpdateType_t updateType) = 0;

	// Called when data is being updated across the network.
	// Only low-level entities should need to know about these.
	virtual void			PreDataUpdate(DataUpdateType_t updateType) = 0;
	virtual void			PostDataUpdate(DataUpdateType_t updateType) = 0;


	// Objects become dormant on the client if they leave the PVS on the server.
	virtual bool			IsDormant(void) = 0;

	// Ent Index is the server handle used to reference this entity.
	// If the index is < 0, that indicates the entity is not known to the server
	virtual int				EntIndex(void) const = 0;

	// Server to client entity message received
	virtual void			ReceiveMessage(int classID, void*) = 0;

	// Get the base pointer to the networked data that GetClientClass->m_pRecvTable starts at.
	// (This is usually just the "this" pointer).
	virtual void* GetDataTableBasePtr() = 0;

	// Tells the entity that it's about to be destroyed due to the client receiving
	// an uncompressed update that's caused it to destroy all entities & recreate them.
	virtual void			SetDestroyedOnRecreateEntities(void) = 0;

	virtual void			OnDataUnchangedInPVS() = 0;
};


class CBaseEntity : public IClientNetworkable {
	public:
		NVar(Vector, GetAbsOrigin, "DT_BaseEntity->m_vecOrigin")
		NVar(float, GetSimulationTime, "DT_BaseEntity->m_flSimulationTime")
		NVar(Vector, GetOrigin, "DT_BaseEntity->m_vecOrigin")
		NVar(Vector, GetVelocity, "DT_BaseEntity->m_vecVelocity[0]")
		//OFFSETVAR(VarMapping_t, GetVarMapping, 40);

		OFFSETVAR(int, m_iEFlags, 0x0F0)

};

class CBaseAnimating : public CBaseEntity {
	public:
		bool ComputeHitboxSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
			using Fn = bool(*)(CBaseAnimating*, Vector*, Vector*);
			static Fn FnComputeHitboxSurroundingBox = (Fn)Memory::FindSignature("client.dll", "40 53 55 56 57 41 56 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 ? ? ? ? 80 B9 ? ? ? ? ? 4D 8B F0 48 8B F2 48 8B D9 0F 85 ? ? ? ? 48 8B B9 ? ? ? ? 48 85 FF 75 ? E8 ? ? ? ? 48 8B BB ? ? ? ? 48 85 FF 0F 84 ? ? ? ? 8B 93 ? ? ? ? 48 8B CF E8 ? ? ? ? 48 8B E8 48 85 C0 0F 84 ? ? ? ? 83 78 ? ? 0F 84 ? ? ? ? 48 8B D7 48 8B CB E8 ? ? ? ? 48 8B 0F 48 8D 54 24");
			if (!FnComputeHitboxSurroundingBox || !this)
				return false;

			return FnComputeHitboxSurroundingBox(this, pVecWorldMins, pVecWorldMaxs);
		}

		NVar(float, GetModelScale, "DT_BaseAnimating->m_flModelScale");
};


enum class EntityFlags {
	ONGROUND = (1 << 0),
	DUCKING = (1 << 1),
	WATERJUMP = (1 << 2),
	ONTRAIN = (1 << 3),
	INRAIN = (1 << 4),
	FROZEN = (1 << 5),
	ATCONTROLS = (1 << 6),
	CLIENT = (1 << 7),
	FAKECLIENT = (1 << 8),

	INWATER = (1 << 9),

	FLY = (1 << 10),
	SWIM = (1 << 11),
	CONVEYOR = (1 << 12),
	NPC = (1 << 13),
	GODMODE = (1 << 14),
	NOTARGET = (1 << 15),
	AIMTARGET = (1 << 16),
	PARTIALGROUND = (1 << 17),
	STATICPROP = (1 << 18),
	GRAPHED = (1 << 19),
	GRENADE = (1 << 20),
	STEPMOVEMENT = (1 << 21),
	DONTTOUCH = (1 << 22),
	BASEVELOCITY = (1 << 23),
	WORLDBRUSH = (1 << 24),
	OBJECT = (1 << 25),
	KILLME = (1 << 26),
	ONFIRE = (1 << 27),
	DISSOLVING = (1 << 28),
	TRANSRAGDOLL = (1 << 29),
	UNBLOCKABLE_BY_PLAYER = (1 << 30)
};

class CBasePlayer : public CBaseAnimating {
	public:

		NVar(int, GetTickBase, "DT_LocalPlayerExclusive->m_nTickBase")
		NVar(float, GetGravity, "DT_GMOD_Player->m_flGravity")
		NVar(float, GetSimulationTime, "DT_BaseEntity->m_flSimulationTime")

		CUserCmd*& GetCurrentCommand() const noexcept {
			return *reinterpret_cast<CUserCmd**>(reinterpret_cast<std::uintptr_t>(this) + 0x2C60);
		};

		NVar(char, GetWaterLevel, "DT_GMOD_Player->m_nWaterLevel")
		NVar(float, EyePitch, "DT_HL2MPNonLocalPlayerExclusive->m_angEyeAngles[0]")
		NVar(float, EyeYaw, "DT_HL2MPNonLocalPlayerExclusive->m_angEyeAngles[1]")
		NVar(Vector, GetBaseVelocity, "DT_LocalPlayerExclusive->m_vecBaseVelocity")
		NVar(Vector, GetViewOffset, "DT_LocalPlayerExclusive->m_vecViewOffset[0]")
		NVar(int, GetFlags, "DT_BasePlayer->m_fFlags")
		NVar(int, GetActiveWeaponHandle, "DT_BaseCombatCharacter->m_hActiveWeapon")
		NVar(bool, IsDucked, "DT_Local->m_bDucked")
		NVar(float, GetDuckTime, "DT_Local->m_flDucktime")
		NVar(float, GetDuckJumpTime, "DT_Local->m_flDuckJumpTime")
		NVar(bool, IsDucking, "DT_Local->m_bDucking")
		NVar(bool, IsInDuckJump, "DT_Local->m_bInDuckJump")
		NVar(CBaseEntity*, GetGroundEntity, "DT_LocalPlayerExclusive->m_hGroundEntity")

		// IDA strings
		OFFSETVAR(float, GetFallVelocity, 90)
			//bool HasFlag(EntityFlags flag) { return GetFlags() & static_cast<int>(flag); }
};
