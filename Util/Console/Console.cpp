#include "Console.h"
#include "Dye.hpp"

#define _INDEV

void CrazyNiggaLogo() {
    std::cout << dye::black_on_yellow("[Hoodrich]") << "- I walk niggaz down on catwalk.. Yall don even know..\n\nInitializing yo\n";
}

void Log(int iType, const char* fmt, ...) {
    #ifdef _INDEV 
        char chBuf[1024];
        va_list Args;
        va_start(Args, fmt);
        vsnprintf(chBuf, sizeof(chBuf), fmt, Args);
        va_end(Args);

        switch (iType) {
            case LT_ERR:
                std::cout << dye::black_on_red("[ERROR]") << ": " << chBuf << "\n";
                break;
            case LT_WRN:
                std::cout << dye::black_on_yellow("[WARN]") << ": " << chBuf << "\n";
                break;
            case LT_SCS:
                std::cout << dye::black_on_green("[SUCK]") << ": " << chBuf << "\n";
                break;
        }
    #endif
}

void x88Log(const char* fmt) {
    std::cout << dye::blue("[lua]") << " " << fmt << "\n";
}