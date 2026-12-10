// Function: je_crt_0058c700
// Address:  0x0058c700 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:05:41.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c700
/*
 * Notes:
 * CGuiWorldMapPanel::FindNearestMapLocation (0x0058C700, 285 bytes, Engine_Runtime_CRT.cpp) searches the world map panel's array of map location markers to find the index of the unlocked location closest to the current map pointer position within a 30-pixel radius.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiWorldMapPanel*, ecx -> esi): world map UI panel instance.
 *   - +0x0898 m_aLocations (CMapLocationArray): +0x00 m_nLength, +0x04 m_nCapacity, +0x08 m_pElements (CMapLocationEntry**), with debug-asserting operator[] calling CExoDebug::Assert(0x72B, "../commoninclude\\exobase.h", 0) at 0x006531F0.
 *   - +0x2498 m_nPointerX, +0x249C m_nPointerY (int32_t): current map selection coordinates.
 * - CMapLocationEntry: +0x2C4 m_rcBounds (SMapRect: x, y, width, height), +0x2F8 m_sLocationTag passed by pointer to CServerExoApp::GetAreaStatus (0x00429720, returning int16_t where 3 denotes an excluded/unavailable location).
 * - g_pExoBase (0x0076C588, +0x08 CExoDebug*), g_pAppManager (0x0076C924, +0xA0 CServerExoApp*).
 * 
 * Algorithm & Side Effects:
 * 1. Reads nCount = m_aLocations.m_nLength; returns -1 immediately if nCount <= 0.
 * 2. Initializes nBestIndex = 0 and nBestDistSq = 0x7FFFFFFF, then loops i from 0 to nCount - 1.
 * 3. Skips any location whose GetAreaStatus returns 3.
 * 4. Copies the 16-byte m_rcBounds rectangle, computes centered offsets dx = m_nPointerX - (w >> 1) - x and dy = m_nPointerY - (h >> 1) - y, and evaluates nDistSq = dy*dy + dx*dx. Updates nBestIndex and nBestDistSq whenever nDistSq < nBestDistSq.
 * 5. After the loop, resets nBestIndex to -1 if nBestDistSq exceeds 900 (0x384, i.e. 30^2 pixels), and returns nBestIndex.
 * 
 * Codegen Details:
 * - MSVC 7.1 spills nCount, nBestIndex, and nBestDistSq into a 12-byte stack frame, shrink-wraps ebx/ebp inside the loop body, and emits sar 1 for the half-width and half-height shifts.
 */

typedef signed short int16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, int32_t nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SMapRect {
    int32_t m_nX;
    int32_t m_nY;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CMapLocationEntry {
public:
    unsigned char m_pad00[0x2C4];
    SMapRect m_rcBounds;
    unsigned char m_pad2D4[0x24];
    int32_t m_sLocationTag;
};

class CMapLocationArray {
public:
    int32_t m_nLength;
    int32_t m_nCapacity;
    CMapLocationEntry** m_pElements;

    CMapLocationEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CServerExoApp {
public:
    int16_t GetAreaStatus(void* pLocationTag);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CGuiWorldMapPanel {
public:
    unsigned char m_pad00[0x898];
    CMapLocationArray m_aLocations;
    unsigned char m_pad8A4[0x1BF4];
    int32_t m_nPointerX;
    int32_t m_nPointerY;

    int32_t FindNearestMapLocation();
};

int32_t CGuiWorldMapPanel::FindNearestMapLocation() {
    int32_t nCount = m_aLocations.m_nLength;
    if (nCount <= 0) {
        return -1;
    }

    int32_t nBestIndex = 0;
    int32_t nBestDistSq = 0x7FFFFFFF;

    for (int32_t i = 0; i < nCount; i++) {
        if (g_pAppManager->GetServerExoApp()->GetAreaStatus(&m_aLocations[i]->m_sLocationTag) == 3) {
            continue;
        }

        SMapRect rc = m_aLocations[i]->m_rcBounds;
        int32_t dx = m_nPointerX - (rc.m_nWidth >> 1) - rc.m_nX;
        int32_t dy = m_nPointerY - (rc.m_nHeight >> 1) - rc.m_nY;
        int32_t nDistSq = dy * dy + dx * dx;
        if (nDistSq < nBestDistSq) {
            nBestIndex = i;
            nBestDistSq = nDistSq;
        }
    }

    if (nBestDistSq > 900) {
        nBestIndex = -1;
    }

    return nBestIndex;
}
