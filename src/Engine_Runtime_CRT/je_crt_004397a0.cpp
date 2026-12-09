// Function: je_crt_004397a0
// Address:  0x004397a0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:45:42.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004397a0
/*
 * Notes:
 * Loads up to ten positive integer sequence entries from 2DA table index `0x3f` (63) for a given row index (`CSequenceController::LoadRowEntries`, `Engine_Runtime_CRT.cpp`, `__thiscall`, `ret 0x4`, called by `0x00492b80` and `0x004c7ac0`).
 * 
 * Parameters & key offsets:
 * - `this` (`ECX`): `CSequenceController` storing `int m_nRowIndex` (`+0x108`), `CExoArrayList<int> m_aEntries` (`+0x10c..+0x117`), `int m_nCurrentIndex` (`+0x118`), and `int m_nCurrentState` (`+0x11c`).
 * - `nRowIndex`: 1-based row index into 2DA table `0x3f` (`0` or out-of-range fails and resets `m_nRowIndex = 0`).
 * - `g_pRules` (`0x0076c928`): points to `C2DAManager*` (`+0x00`), which embeds `CExoArrayList<C2DA*> m_aTables` at `+0x04` (asserting `exobase.h` line `0x72b` on bounds failure). Each `C2DA` embeds `C2DATableCore m_table` at `+0x1c` with virtual `GetNumRows()` at slot 2 (`+0x08`) and `GetINTEntry(row, col, &out)` at `0x00658500`.
 * 
 * Algorithm & side effects:
 * 1. Initializes `bResult = 1`, `nCellValue = 0`, fetches `p2DA = g_pRules->m_p2DAManager->m_aTables[0x3f]`, and clears `m_aEntries.m_nNum = 0`.
 * 2. Checks `nRowIndex > 0 && nRowIndex < p2DA->m_table.GetNumRows()`.
 *    - When valid, records `m_nRowIndex = nRowIndex` and loops columns `nCol = 1..10`: calls `p2DA->GetINTEntry(m_nRowIndex, nCol, &nCellValue)`; if the read succeeds and `nCellValue <= 0`, breaks out of the loop; otherwise appends `nCellValue` to `m_aEntries` (`0x004064a0`).
 *    - When invalid, sets `m_nRowIndex = 0` and `bResult = 0`.
 * 3. Resets `m_nCurrentIndex = 0` and `m_nCurrentState = 0`, and returns `bResult`.
 * 
 * Compiler codegen notes:
 * - All four callee-saved registers (`EBX = p2DA`, `EBP = &m_aEntries`, `ESI = nCol`, `EDI = this`) are occupied across the loop, spilling `bResult` to `[esp+0x14]` and `nCellValue` to `[esp+0x10]` under `/O2 /G7`.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void Add(const T& rElem);
};

struct C2DATableCore {
    virtual void V0();
    virtual void V1();
    virtual int GetNumRows(); // +0x08
};

struct C2DA {
    uint8_t m_aPad00[0x1c];
    C2DATableCore m_table; // +0x1c

    int GetINTEntry(int nRow, int nCol, int* pOutVal);
};

struct C2DAManager {
    int m_nPad00;
    CExoArrayList<C2DA*> m_aTables; // +0x04
};

struct CRules {
    C2DAManager* m_p2DAManager; // +0x00
};

extern CRules* g_pRules;

struct CSequenceController {
    uint8_t m_aPad00[0x108];
    int m_nRowIndex;                // +0x108
    CExoArrayList<int> m_aEntries;  // +0x10c..+0x117
    int m_nCurrentIndex;            // +0x118
    int m_nCurrentState;            // +0x11c

    int LoadRowEntries(int nRowIndex);
};

int CSequenceController::LoadRowEntries(int nRowIndex)
{
    int bResult = 1;
    int nCellValue = 0;

    C2DA* p2DA = g_pRules->m_p2DAManager->m_aTables[0x3f];
    m_aEntries.m_nNum = 0;

    if (nRowIndex > 0 && nRowIndex < p2DA->m_table.GetNumRows()) {
        m_nRowIndex = nRowIndex;
        for (int nCol = 1; nCol < 11; nCol++) {
            if (p2DA->GetINTEntry(m_nRowIndex, nCol, &nCellValue)) {
                if (nCellValue <= 0) {
                    break;
                }
                m_aEntries.Add(nCellValue);
            }
        }
    } else {
        m_nRowIndex = 0;
        bResult = 0;
    }

    m_nCurrentIndex = 0;
    m_nCurrentState = 0;
    return bResult;
}
