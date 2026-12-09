// Function: je_crt_0058a270
// Address:  0x0058a270 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:11:49.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a270
/*
 * Notes:
 * Subsystem: GUI Journal / Categorized List Filtering (`CGuiJournalScreen`, `CGuiListBox`, `CExoArrayList`).
 * 
 * Role: `CGuiJournalScreen::ClearCategoryRows(int nCategory)` (`__thiscall`, 1 stack parameter) scans every row in the journal list box (`m_EntryList`) and removes each row whose backing `CJournalRecord` matches `nCategory`, always returning `1`.
 * 
 * Parameters & Key Struct Offsets (`CGuiJournalScreen`):
 * - `this` (`ecx`, spilled to `[esp+0x4]` after `sub esp, 0x8; push ebx`): Journal screen instance.
 *   - `+0x2c4`: `CGuiListBox m_EntryList` (`m_nRowCount` at `+0x7b4` = `+0x2c4 + 0x4f0`, `GetRow(int)` at `0x521bd0`, virtual `RemoveRow(CGuiListRow*, int)` at vtable `+0x8`).
 *   - `+0x1a58`: `CExoArrayList<CJournalRecord*> m_aRecords` (`m_nNum` at `+0x1a58`, `m_pElements` at `+0x1a60`).
 * - `CGuiListRow`: `int m_nRecordIndex` at `+0x4c`.
 * - `CJournalRecord`: `int m_nCategory` at `+0x18`.
 * - `nCategory` (`[esp+0x1c]` inside the loop): Category ID to remove.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `int nCount = m_EntryList.m_nRowCount` into `[esp+0x8]` (`[esp+0x14]` inside the loop). If `nCount <= 0`, skips the loop and returns `1`.
 * 2. Loops `i` (`ebx`) from `0` to `nCount - 1`:
 *    - Fetches `pRow = m_EntryList.GetRow(i)` (`esi`).
 *    - If non-null, looks up `m_aRecords[pRow->m_nRecordIndex]` (with inlined `CExoArrayList::operator[]` bounds assertion at `../commoninclude\exobase.h` line `0x72b`) and compares `->m_nCategory == nCategory`.
 *    - On match, calls `m_EntryList.RemoveRow(pRow, 0)` via vtable `+0x8`.
 * 3. Returns `1`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates an `0x8`-byte stack frame to spill `this` and `nCount`, shrink-wraps `push ebp; push esi; push edi` inside `nCount > 0`, and caches `&m_EntryList` in `ebp` across `GetRow` and `RemoveRow`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiListRow {
    unsigned char m_pad00[0x4c];
    int m_nRecordIndex;
};

struct CJournalRecord {
    unsigned char m_pad00[0x18];
    int m_nCategory;
};

struct CGuiListBox {
    virtual void vfn00();
    virtual void vfn04();
    virtual void RemoveRow(CGuiListRow* pRow, int bFree);

    unsigned char m_pad04[0x4ec];
    int m_nRowCount;

    CGuiListRow* GetRow(int nIndex);
};

class CGuiJournalScreen {
public:
    unsigned char m_pad00[0x2c4];
    CGuiListBox m_EntryList;
    unsigned char m_pad7B8[0x12a0];
    CExoArrayList<CJournalRecord*> m_aRecords;

    int ClearCategoryRows(int nCategory);
};

int CGuiJournalScreen::ClearCategoryRows(int nCategory) {
    int nCount = m_EntryList.m_nRowCount;
    for (int i = 0; i < nCount; ++i) {
        CGuiListRow* pRow = m_EntryList.GetRow(i);
        if (pRow) {
            if (m_aRecords[pRow->m_nRecordIndex]->m_nCategory == nCategory) {
                m_EntryList.RemoveRow(pRow, 0);
            }
        }
    }
    return 1;
}
