// Function: je_crt_0058c820
// Address:  0x0058c820 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:50:47.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c820
/*
 * Notes:
 * Finds the index of the closest GUI/map overlay entry (`CGuiPinOverlay::FindClosestEntry`) to the current pointer position `(m_nPointerX, m_nPointerY)` within a squared pixel threshold of 700 (`0x2bc`).
 * 
 * Subsystem & Key Offsets:
 * - `__thiscall` method on a GUI overlay class (`Engine_Runtime_CRT.cpp`), called by `0x0058dc20`.
 * - `+0x8a4`: `CExoArrayList<SGuiListEntry> m_aEntries` (`m_nNumElements` at `+0x8a4`, `m_nArraySize` at `+0x8a8`, `m_pElements` at `+0x8ac`), where each element is `0x1f0` (496) bytes and holds an `SGuiRect { x, y, width, height }` at offset `+0x4`.
 * - `+0x2498`, `+0x249c`: `int m_nPointerX`, `int m_nPointerY`.
 * - Uses `CExoArrayList::operator[]` bounds check reporting to `g_pExoBase->m_pDebug->WriteToErrorFile(1835, "../commoninclude\\exobase.h", 0)` (`0x006531f0`).
 * 
 * Algorithm & Edge Cases:
 * 1. Reads `nCount = m_aEntries.m_nNumElements`; if `nCount <= 0`, immediately returns `-1`.
 * 2. Scans `i` from `0` to `nCount - 1`, copying each entry's `SGuiRect`, computing center offsets `dx = m_nPointerX - (rect.width >> 1) - rect.x` and `dy = m_nPointerY - (rect.height >> 1) - rect.y`, and evaluating `nDistSq = dy * dy + dx * dx`.
 * 3. Tracks the index and minimum squared distance (`nBestDistSq` initialized to `0x7fffffff`).
 * 4. Returns `-1` if `nBestDistSq > 700` (`0x2bc`), otherwise returns `nBestIndex`.
 * 
 * Compiler Codegen Notes:
 * - Placing the `if (nCount <= 0) return -1;` guard before initializing `nBestIndex` and `nBestDistSq` matches MSVC 7.1's shrink-wrapped `push ebx` / `push edi` placement ahead of the three local stack stores.
 * - Arithmetic right shift (`>> 1`) emits `sar eax, 1` without signed-division fixup (`cdq; sub`).
 */

#include "je_common.h"

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    uint8_t m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SGuiRect {
    int x;
    int y;
    int width;
    int height;
};

struct SGuiListEntry {
    uint32_t m_nId;
    SGuiRect m_rect;
    uint8_t m_pad14[0x1dc];
};

struct CExoArrayListEntry {
    int m_nNumElements;
    int m_nArraySize;
    SGuiListEntry* m_pElements;

    SGuiListEntry& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->WriteToErrorFile(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiPinOverlay {
    uint8_t m_pad0000[0x8a4];
    CExoArrayListEntry m_aEntries;
    uint8_t m_pad08b0[0x1be8];
    int m_nPointerX;
    int m_nPointerY;

    int FindClosestEntry();
};

int CGuiPinOverlay::FindClosestEntry() {
    int nCount = m_aEntries.m_nNumElements;
    if (nCount <= 0) {
        return -1;
    }

    int nBestIndex = 0;
    int nBestDistSq = 0x7fffffff;

    for (int i = 0; i < nCount; ++i) {
        SGuiRect rect = m_aEntries[i].m_rect;
        int dx = m_nPointerX - (rect.width >> 1) - rect.x;
        int dy = m_nPointerY - (rect.height >> 1) - rect.y;
        int nDistSq = dy * dy + dx * dx;
        if (nDistSq < nBestDistSq) {
            nBestIndex = i;
            nBestDistSq = nDistSq;
        }
    }

    if (nBestDistSq > 700) {
        return -1;
    }
    return nBestIndex;
}
