// Function: je_render_005ff270
// Address:  0x005ff270 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:54:20.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff270
/*
 * Notes:
 * ValidateDisplayMode(unsigned int& nWidth, unsigned int& nHeight, unsigned char& nBpp, unsigned int& nRefreshRate, bool bUpdateIfFound) enumerates Win32 display modes via EnumDisplaySettingsA to find the highest supported mode not exceeding the requested width, height, color depth, and refresh rate, and verifies it with ChangeDisplaySettingsA(CDS_TEST). It allocates two 0x9c-byte SDevModeA (DEVMODEA) structs on an 8-byte-aligned /GS-protected stack frame (0x14c bytes), zeroing both via memset and setting dmSize = 0x9c (+0x24). Looping iMode from 0 while EnumDisplaySettingsA(NULL, iMode, &dmCur) succeeds, it selects any mode satisfying dmPelsWidth <= nWidth, dmPelsHeight <= nHeight, dmBitsPerPel <= nBpp, dmDisplayFrequency <= nRefreshRate and >= dmBest's width/height/bpp, copying dmCur into dmBest. If no mode matches or ChangeDisplaySettingsA(&dmBest, 2) fails, it returns false. When bUpdateIfFound is true, it writes dmBest's parameters back to the reference arguments and returns true; otherwise it returns whether dmBest matches all four requested parameters exactly.
 */

#include <string.h>

struct SDevModeA {
    unsigned char m_pad00[0x24];
    unsigned short dmSize;
    unsigned char m_pad26[0x42];
    unsigned int dmBitsPerPel;
    unsigned int dmPelsWidth;
    unsigned int dmPelsHeight;
    unsigned int dmDisplayFlags;
    unsigned int dmDisplayFrequency;
    unsigned char m_pad7c[0x20];
};

extern "C" {
    __declspec(dllimport) int __stdcall EnumDisplaySettingsA(const char* lpszDeviceName, unsigned long iModeNum, SDevModeA* lpDevMode);
    __declspec(dllimport) long __stdcall ChangeDisplaySettingsA(SDevModeA* lpDevMode, unsigned long dwFlags);
}

bool __stdcall ValidateDisplayMode(unsigned int& nWidth, unsigned int& nHeight, unsigned char& nBpp, unsigned int& nRefreshRate, bool bUpdateIfFound) {
    SDevModeA dmCur;
    SDevModeA dmBest;
    memset(&dmCur, 0, sizeof(dmCur));
    memset(&dmBest, 0, sizeof(dmBest));
    dmCur.dmSize = sizeof(SDevModeA);
    dmBest.dmSize = sizeof(SDevModeA);

    unsigned int iMode = 0;
    bool bFound = false;
    while (EnumDisplaySettingsA(0, iMode, &dmCur)) {
        if (dmCur.dmPelsWidth <= nWidth &&
            dmCur.dmPelsHeight <= nHeight &&
            dmCur.dmBitsPerPel <= nBpp &&
            dmCur.dmDisplayFrequency <= nRefreshRate &&
            dmCur.dmPelsWidth >= dmBest.dmPelsWidth &&
            dmCur.dmPelsHeight >= dmBest.dmPelsHeight &&
            dmCur.dmBitsPerPel >= dmBest.dmBitsPerPel) {
            dmBest = dmCur;
            bFound = true;
        }
        memset(&dmCur, 0, sizeof(dmCur));
        dmCur.dmSize = sizeof(SDevModeA);
        ++iMode;
    }

    if (!bFound) {
        return false;
    }

    if (ChangeDisplaySettingsA(&dmBest, 2) != 0) {
        return false;
    }

    if (bUpdateIfFound) {
        nWidth = dmBest.dmPelsWidth;
        nHeight = dmBest.dmPelsHeight;
        nBpp = (unsigned char)dmBest.dmBitsPerPel;
        nRefreshRate = dmBest.dmDisplayFrequency;
        return true;
    }

    return (dmBest.dmPelsWidth == nWidth &&
            dmBest.dmPelsHeight == nHeight &&
            dmBest.dmBitsPerPel == nBpp &&
            dmBest.dmDisplayFrequency == nRefreshRate);
}
