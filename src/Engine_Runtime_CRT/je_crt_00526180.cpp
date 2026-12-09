// Function: je_crt_00526180
// Address:  0x00526180 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:27:25.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526180
/*
 * Notes:
 * Handles stepping backward through a GUI panel's paired string history lists (with wrap-around) when a trigger action equals `1`, updating the active text display from the selected history entry.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI console/input history panel (`CGuiConsoleHistoryPanel::HandleHistoryStepBack`). Cycles `m_nHistoryIndex` backward through two parallel `CExoArrayList<CExoString>` buffers and applies the selected pair of strings.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiConsoleHistoryPanel*` containing:
 *   - `+0xa14`: `int m_nHistoryIndex` (`-1` when uninitialized/at sentinel)
 *   - `+0xa18`: `CExoArrayList<CExoString> m_aPrimaryHistory` (`+0xa18` count, `+0xa1c` capacity, `+0xa20` data)
 *   - `+0xa24`: `CExoArrayList<CExoString> m_aSecondaryHistory`
 * - `nUnused` (`int`): unused event parameter (`[esp+0x4]`).
 * - `nAction` (`int`): trigger code (`[esp+0x8]`); returns immediately unless `nAction == 1`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nAction != 1`.
 * 2. Normalizes `m_nHistoryIndex`: if `-1`, sets it to `m_aPrimaryHistory.m_nCount`; else if equal to `m_aPrimaryHistory.m_nCount`, sets it to `1`.
 * 3. Decrements `m_nHistoryIndex`. If it becomes `-1`, wraps to `m_aPrimaryHistory.m_nCount - 1`.
 * 4. If the resulting index is in `[0, m_aPrimaryHistory.m_nCount)`, retrieves `CStr()` (`0x653f10`) from both `m_aSecondaryHistory[idx]` and `m_aPrimaryHistory[idx]` via `GetAt` (`0x478740`) and passes them to `ApplyHistoryStrings` (`0x525e90`).
 * 
 * Edge Cases & Invariants:
 * - Empty history (`m_nCount == 0`) wraps `m_nHistoryIndex` to `-1` and fails the `>= 0` guard safely without dereferencing.
 * 
 * Compiler Codegen:
 * MSVC 7.1 evaluates `ApplyHistoryStrings` arguments right-to-left directly onto the stack without spilling to `ebx`, and merges the shared tail (`m_aPrimaryHistory.GetAt(...).CStr()` + `ApplyHistoryStrings`) across both branches via `jmp`.
 */

struct CExoStringStub {
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr();
};

struct CExoStringArrayStub {
    int m_nCount;
    int m_nCapacity;
    CExoStringStub* m_pData;

    CExoStringStub& GetAt(int nIndex);
};

class CGuiConsoleHistoryPanel {
public:
    unsigned char m_pad00[0xa14];
    int m_nHistoryIndex;
    CExoStringArrayStub m_aPrimaryHistory;
    CExoStringArrayStub m_aSecondaryHistory;

    void ApplyHistoryStrings(const char* szPrimary, const char* szSecondary);
    void HandleHistoryStepBack(int nUnused, int nAction);
};

void CGuiConsoleHistoryPanel::HandleHistoryStepBack(int nUnused, int nAction) {
    if (nAction != 1) {
        return;
    }

    if (m_nHistoryIndex == -1) {
        m_nHistoryIndex = m_aPrimaryHistory.m_nCount;
    } else if (m_nHistoryIndex == m_aPrimaryHistory.m_nCount) {
        m_nHistoryIndex = 1;
    }

    m_nHistoryIndex--;
    if (m_nHistoryIndex == -1) {
        m_nHistoryIndex = m_aPrimaryHistory.m_nCount - 1;
        if (m_nHistoryIndex >= 0 && m_nHistoryIndex < m_aPrimaryHistory.m_nCount) {
            ApplyHistoryStrings(
                m_aPrimaryHistory.GetAt(m_nHistoryIndex).CStr(),
                m_aSecondaryHistory.GetAt(m_nHistoryIndex).CStr());
        }
    } else {
        if (m_nHistoryIndex >= 0 && m_nHistoryIndex < m_aPrimaryHistory.m_nCount) {
            ApplyHistoryStrings(
                m_aPrimaryHistory.GetAt(m_nHistoryIndex).CStr(),
                m_aSecondaryHistory.GetAt(m_nHistoryIndex).CStr());
        }
    }
}
