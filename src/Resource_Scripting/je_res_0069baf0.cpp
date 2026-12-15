// Function: je_res_0069baf0
// Address:  0x0069baf0 (437 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:42:34.218Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069baf0
/*
 * Notes:
 * Selects an NWScript VM call-stack frame in the script debugger (`CVirtualMachineDebuggerInstance::SelectDebugCallStackFrame`, `__thiscall`, args `int nFrameLevel`, `int nMode`, returns `1` on success or `0` if invalid/filtered).
 * 
 * Algorithm & struct offsets:
 * - Frame IP resolution: if `nFrameLevel == 0`, reads `*m_pnCurrentInstructionPtr` (`this+0x04`); otherwise validates `1 <= nFrameLevel <= m_pVM->m_nCallStackSize - 1` (`m_pVM` at `this+0x00`, `m_nCallStackSize` at `m_pVM+0x1a8`) and loads `m_pVM->m_anCallStackIPs[m_nCallStackSize - nFrameLevel]` (`m_pVM+0x1ac`).
 * - Mode-1 internal-function filter: when `nMode == 1`, rejects `-1` IPs, resolves `nFuncIndex = FindFunctionByIP(*m_pnCurrentInstructionPtr)` (`0x698ce0`), and returns `0` if `m_pFunctionNames[nFuncIndex]` (`this+0x38`, 12-byte `CExoString` stride) starts with `"#"` (`ComparePrefix("#", 1) == 1` via `0x6547c0`).
 * - Source position & stack sync: looks up line entry via `FindLineByIP(nInstructionPtr, 0)` (`0x698d10`), clamps `m_pnLineFileIndices[nLineEntry]` (`this+0x6c`) against `m_nNumSourceFiles` (`this+0x18`), copies `m_pSourceFileNames[nFileIdx]` (`this+0x1c`), and calls `SendCurrentSourcePosition(sFileName, m_pnLineNumbers[nLineEntry])` (`0x69b7f0`, by-value `CExoString`) and `SendCallStackUpdate()` (`0x699750`).
 * - When `nMode == 0`, marks all `m_nNumWatchEntries` (`this+0x7c`) flags in `m_pbWatchEntryDirty` (`this+0x80`) to `1`. Finally updates local variables (`0x69a740`), stores `m_nCurrentStackFrame` (`this+0xe8`), and returns `1`.
 * 
 * Codegen notes:
 * - Inline `CVirtualMachine::GetCallStackIP` with local `nIdx` reproduces `dec eax` followed by reloading `m_nCallStackSize` into `eax`, matching all 134 instructions and SEH states `0`/`1`/`-1`.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* pszText);
    CExoString(const CExoString& sOther);
    ~CExoString();

    int ComparePrefix(const CExoString& sOther, int nLength) const;
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x1a8];
    int m_nCallStackSize;
    int m_anCallStackIPs[1];

    int GetCallStackIP(int nLevel) {
        int nIdx = m_nCallStackSize;
        nIdx -= nLevel;
        return m_anCallStackIPs[nIdx];
    }
};

class CVirtualMachineDebuggerInstance {
public:
    CVirtualMachine* m_pVM;                 // +0x00
    int* m_pnCurrentInstructionPtr;         // +0x04
    unsigned char m_pad08[0x10];            // +0x08
    int m_nNumSourceFiles;                  // +0x18
    CExoString* m_pSourceFileNames;         // +0x1c
    unsigned char m_pad20[0x18];            // +0x20
    CExoString* m_pFunctionNames;           // +0x38
    unsigned char m_pad3c[0x30];            // +0x3c
    int* m_pnLineFileIndices;               // +0x6c
    int* m_pnLineNumbers;                   // +0x70
    unsigned char m_pad74[0x08];            // +0x74
    int m_nNumWatchEntries;                 // +0x7c
    int* m_pbWatchEntryDirty;               // +0x80
    unsigned char m_pad84[0x64];            // +0x84
    int m_nCurrentStackFrame;               // +0xe8

    int FindFunctionByIP(int nIP);
    int FindLineByIP(int nIP, int bExact);
    void SendCurrentSourcePosition(CExoString sFileName, int nLineNumber);
    void SendCallStackUpdate();
    void UpdateLocalVariablesForFrame(int nFrameLevel);

    int SelectDebugCallStackFrame(int nFrameLevel, int nMode);
};

int CVirtualMachineDebuggerInstance::SelectDebugCallStackFrame(int nFrameLevel, int nMode) {
    int nInstructionPtr;
    if (nFrameLevel == 0) {
        nInstructionPtr = *m_pnCurrentInstructionPtr;
    } else {
        if (nFrameLevel >= 1) {
            int nMaxLevel = m_pVM->m_nCallStackSize - 1;
            if (nFrameLevel <= nMaxLevel) {
                nInstructionPtr = m_pVM->GetCallStackIP(nFrameLevel);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }

    if (nMode == 1) {
        int nCurIP = *m_pnCurrentInstructionPtr;
        if (nCurIP == -1 || nInstructionPtr == -1) {
            return 0;
        }
        int nFuncIndex = FindFunctionByIP(nCurIP);
        if (nFuncIndex == -1) {
            return 0;
        }
        if (m_pFunctionNames[nFuncIndex].ComparePrefix("#", 1) == 1) {
            return 0;
        }
    }

    int nLineEntry = FindLineByIP(nInstructionPtr, 0);
    int nFileIdx = m_pnLineFileIndices[nLineEntry];
    if (nFileIdx < 0 || nFileIdx >= m_nNumSourceFiles) {
        nFileIdx = 0;
    }
    CExoString sFileName(m_pSourceFileNames[nFileIdx]);
    int nLineNum = m_pnLineNumbers[nLineEntry];
    SendCurrentSourcePosition(sFileName, nLineNum);
    SendCallStackUpdate();

    if (nMode == 0) {
        for (int i = 0; i < m_nNumWatchEntries; ++i) {
            m_pbWatchEntryDirty[i] = 1;
        }
    }

    UpdateLocalVariablesForFrame(nFrameLevel);
    m_nCurrentStackFrame = nFrameLevel;
    return 1;
}
