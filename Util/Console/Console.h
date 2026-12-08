#pragma once

enum {
    LT_ERR = -1, // Error
    LT_WRN,      // Warn
    LT_SCS,      // Success
};

extern void Log(int Type, const char* fmt, ...);
extern void x88Log( const char* fmt);