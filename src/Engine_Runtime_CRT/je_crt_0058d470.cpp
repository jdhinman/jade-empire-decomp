// Function: je_crt_0058d470
// Address:  0x0058d470 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:19:42.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058d470
/*
 * Notes:
 * Subsystem: GUI Carousel Screen Selection Geometry (`CGuiCarouselScreen::GetSelectedCenter`, Engine_Runtime_CRT.cpp).
 * Role: Computes the screen-space center coordinates `(x + w/2, y + h/2)` of the currently selected item in a GUI carousel screen and writes the X and/or Y components into caller-supplied output pointers.
 * 
 * Parameters & Key Struct Offsets (`CGuiCarouselScreen*` in `ecx`, `ret 0xc`):
 * - `+0x898..+0x8a0`: `CGuiItemArray m_aItems` (`+0x898` = `m_nNum`, `+0x8a0` = `m_pElements`, bounds-checked via `../commoninclude\exobase.h` line `0x72b`).
 * - `+0x2484`: `int m_nSelectedIndex` (index of the currently highlighted item).
 * - `CGuiItem`: `+0x2c4` = `CExoRect m_rect` (`x, y, w, h`).
 * - `nUnused` (`int`, `[esp+0x4]`): unused interface parameter.
 * - `pOutX` (`int*`, `[esp+0x8]`): optional output pointer for horizontal center.
 * - `pOutY` (`int*`, `[esp+0xc]`): optional output pointer for vertical center.
 * 
 * Algorithm & Codegen Details:
 * Returns immediately if both `pOutX` and `pOutY` are null. Otherwise indexes `m_aItems[m_nSelectedIndex]` (with inline `operator[]` bounds check), loads the 16-byte `CExoRect` into registers, and computes `rect.x + (rect.w >> 1)` (`sar eax, 1; add eax, edx`) and `rect.y + (rect.h >> 1)` (`sar ecx, 1; add ecx, esi`) for whichever output pointers are non-null.
 */

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, int nFlag);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;

struct CExoRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGuiItem {
    unsigned char m_pad00[0x2c4];
    CExoRect m_rect;                  // +0x2c4
};

class CGuiItemArray {
public:
    int m_nNum;                       // +0x00
    int m_nAlloc;                     // +0x04
    CGuiItem** m_pElements;           // +0x08

    __forceinline CGuiItem*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pApp->m_pAssert->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiCarouselScreen {
public:
    unsigned char m_pad00[0x898];
    CGuiItemArray m_aItems;           // +0x898..+0x8a0
    unsigned char m_pad8a4[0x1be0];
    int m_nSelectedIndex;             // +0x2484

    void GetSelectedCenter(int nUnused, int* pOutX, int* pOutY);
};

void CGuiCarouselScreen::GetSelectedCenter(int nUnused, int* pOutX, int* pOutY) {
    if (pOutX == 0 && pOutY == 0) {
        return;
    }
    CExoRect rect = m_aItems[m_nSelectedIndex]->m_rect;
    if (pOutX != 0) {
        *pOutX = rect.x + (rect.w >> 1);
    }
    if (pOutY != 0) {
        *pOutY = rect.y + (rect.h >> 1);
    }
}
