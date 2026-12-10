// Function: je_crt_0053e2c0
// Address:  0x0053e2c0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:27:39.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e2c0
/*
 * Notes:
 * Subsystem: GUI Menu Carousel Selection Lookup (Engine_Runtime_CRT.cpp / `../commoninclude\exobase.h` line 0x72b).
 * Role: Searches the menu carousel's item list for an entry matching `nTargetId` and selects its index via `SelectIndex`, skipping redundant re-selection when `bForce == 0` and the matching item is already active.
 * 
 * Parameters & Key Struct Offsets (`CMenuCarousel*` in `ecx`):
 * - `+0xd8`: `int m_nSelectedIndex` (currently active item index).
 * - `+0x40e4`: `CExoArrayList<CMenuCarouselItem*> m_aItems`:
 *   - `+0x40e4`: `int m_nNum` (item count).
 *   - `+0x40e8`: `int m_nAlloc`.
 *   - `+0x40ec`: `CMenuCarouselItem** m_pElements` (each item stores `int m_nItemId` at `+0x18`).
 * - `nTargetId` (`[esp+0x4]`): item identifier to locate.
 * - `bForce` (`[esp+0x8]`): when non-zero, invokes `SelectIndex(i)` even if `i == m_nSelectedIndex`.
 * 
 * Algorithm & Compiler Codegen Details:
 * Caches `nCount = m_aItems.m_nNum` in `ebx` and exits early if `nCount <= 0` (shrink-wrapping `push ebp`). Iterates `i = 0 .. nCount - 1`, accessing `m_aItems[i]` through bounds-checked `CExoArrayList::operator[]` (which asserts `0 <= i < m_nNum` at line `0x72b` of `../commoninclude\exobase.h`). On first item where `item->m_nItemId == nTargetId`, invokes `SelectIndex(i)` (`0x53e030`) unless `!bForce && i == m_nSelectedIndex`, and returns immediately. Modders programmatically focusing menu carousel items can call `SelectById(id, 1)` to force a refresh callback.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CMenuCarouselItem {
    unsigned char m_pad00[0x18];
    int m_nItemId;                    // +0x18
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;                       // +0x0
    int m_nAlloc;                     // +0x4
    T* m_pElements;                   // +0x8

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CMenuCarousel {
public:
    unsigned char m_pad00[0xd8];
    int m_nSelectedIndex;             // +0xd8
    unsigned char m_pad0dc[0x4008];
    CExoArrayList<CMenuCarouselItem*> m_aItems; // +0x40e4 (m_nNum +0x40e4, m_pElements +0x40ec)

    void SelectIndex(int nIndex);
    void SelectById(int nTargetId, int bForce);
};

void CMenuCarousel::SelectById(int nTargetId, int bForce) {
    int nCount = m_aItems.m_nNum;
    for (int i = 0; i < nCount; i++) {
        if (m_aItems[i]->m_nItemId == nTargetId) {
            if (bForce != 0 || i != m_nSelectedIndex) {
                SelectIndex(i);
            }
            return;
        }
    }
}
