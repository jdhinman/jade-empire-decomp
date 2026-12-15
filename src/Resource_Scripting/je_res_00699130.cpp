// Function: je_res_00699130
// Address:  0x00699130 (426 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:28:47.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00699130
/*
 * Notes:
 * CVirtualMachineDebuggerInstance::CalcSizeOfVariables(int nFunctionIndex, int nIP) computes the total stack byte size of in-scope NWScript debug variables for a given function and instruction pointer (Resource_Scripting subsystem, __thiscall with this in ECX, nFunctionIndex at [esp+4], nIP at [esp+8], ret 0x8).
 * 
 * Key struct layout:
 * - +0x34: int m_nTotalFunctions
 * - +0x38: CExoString* m_pFunctionNames (12-byte stride)
 * - +0x3C: int* m_pFunctionIPStart
 * - +0x40: int* m_pFunctionIPEnd
 * - +0x48: CExoString* m_pFunctionReturnTypes (12-byte stride)
 * - +0x50: int m_nTotalVariables
 * - +0x54: int* m_pVariableIPStart
 * - +0x58: int* m_pVariableIPEnd
 * - +0x60: CExoString* m_pVariableTypes (12-byte stride)
 * 
 * Algorithm:
 * 1. Iterates over all m_nTotalVariables debug entries. If m_pVariableIPEnd[i] != -1, includes the variable when m_pVariableIPStart[i] <= nIP <= m_pVariableIPEnd[i]; otherwise includes it when m_pVariableIPStart[i] falls within [m_pFunctionIPStart[nFunctionIndex], m_pFunctionIPEnd[nFunctionIndex]). Each active variable adds GetVariableTypeSize(m_pVariableTypes[i]) to nTotalSize.
 * 2. If m_pFunctionNames[nFunctionIndex] == "#globals", scans m_pFunctionNames/m_pFunctionReturnTypes for a "main" function returning "v" (void), breaking on match, and returns nTotalSize + 4; otherwise returns nTotalSize.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) uses dec/neg/sbb/inc for the explicit == 1 check on CExoString::operator==, shares the GetVariableTypeSize call tail across both variable-scope branches, and reuses the [esp+0x14] temporary slot for "#globals" and "main" while placing "v" at [esp+0x20].
 */

class CExoString {
public:
    CExoString(const char* szText);
    ~CExoString();
    int operator==(const CExoString& other) const;

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class CVirtualMachineDebuggerInstance {
public:
    unsigned char m_pad00[0x34];
    int m_nTotalFunctions;
    CExoString* m_pFunctionNames;
    int* m_pFunctionIPStart;
    int* m_pFunctionIPEnd;
    unsigned char m_pad44[0x4];
    CExoString* m_pFunctionReturnTypes;
    unsigned char m_pad4c[0x4];
    int m_nTotalVariables;
    int* m_pVariableIPStart;
    int* m_pVariableIPEnd;
    unsigned char m_pad5c[0x4];
    CExoString* m_pVariableTypes;

    int GetVariableTypeSize(const CExoString& sType);
    int CalcSizeOfVariables(int nFunctionIndex, int nIP);
};

int CVirtualMachineDebuggerInstance::CalcSizeOfVariables(int nFunctionIndex, int nIP) {
    int nTotalSize = 0;

    for (int i = 0; i < m_nTotalVariables; ++i) {
        if (m_pVariableIPEnd[i] != -1) {
            if (nIP >= m_pVariableIPStart[i] && nIP <= m_pVariableIPEnd[i]) {
                nTotalSize += GetVariableTypeSize(m_pVariableTypes[i]);
            }
        } else {
            if (m_pVariableIPStart[i] >= m_pFunctionIPStart[nFunctionIndex] &&
                m_pVariableIPStart[i] < m_pFunctionIPEnd[nFunctionIndex]) {
                nTotalSize += GetVariableTypeSize(m_pVariableTypes[i]);
            }
        }
    }

    if ((m_pFunctionNames[nFunctionIndex] == "#globals") == 1) {
        for (int j = 0; j < m_nTotalFunctions; ++j) {
            if ((m_pFunctionNames[j] == "main") == 1) {
                if ((m_pFunctionReturnTypes[j] == "v") == 1) {
                    break;
                }
            }
        }
        return nTotalSize + 4;
    }

    return nTotalSize;
}
