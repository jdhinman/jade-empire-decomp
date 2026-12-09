// Function: je_crt_00695820
// Address:  0x00695820 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:58:54.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695820
/*
 * Notes:
 * Member function CScriptFrameStack::PushFrame(SScriptFrame* pFrame) in the script/virtual-machine runtime subsystem (0x00695820, 199 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Pushes or updates an execution frame in the fixed 8-entry stack m_aFrames[8] starting at offset 0x10 (each SScriptFrame is 0x28 = 40 bytes), indexed by m_nCurrentDepth at offset 0x0C.
 * Caches pFrame->m_nField24 (offset +0x24) in a local variable nSaved24.
 * - If pFrame->m_nField10 (offset +0x10) is 0: calls ValidateFrameName(&pFrame->m_sName) (0x00695600, CExoString at offset +0x18); returns the non-zero error code immediately on failure, or resets nSaved24 = 0 on success without incrementing m_nCurrentDepth.
 * - Otherwise (m_nField10 != 0): increments m_nCurrentDepth; if m_nCurrentDepth >= 8, rolls back m_nCurrentDepth-- and returns error code -94 (0xffffffa2).
 * After the branch, stores nSaved24 into m_aFrames[m_nCurrentDepth].m_nField24 (offset +0x34 from this + depth*40), assigns m_sName via CExoString::operator= (0x00653700), copies m_nField00..m_nField0C, conditionally copies m_nField10 and m_nField14 when pFrame->m_nField10 != 0, clears pFrame->m_nField00 and pFrame->m_nField10 to 0, and returns 0.
 * 
 * Compiler Codegen Notes:
 * Sinking the shared m_aFrames[m_nCurrentDepth].m_nField24 = nSaved24 store after the if/else causes MSVC 7.1 to place the else branch at the tail of the function jumping back to the shared store (jl 0x695847), using lea edx, [eax+eax*4] / [esi+edx*8+...] for 40-byte stride indexing.
 */

class CExoString {
public:
    char* m_pText;
    unsigned int m_nLength;

    CExoString& operator=(const CExoString& other);
};

struct SScriptFrame {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    CExoString m_sName;
    int m_nField20;
    int m_nField24;
};

class CScriptFrameStack {
public:
    unsigned char m_pad00[0xc];
    int m_nCurrentDepth;
    SScriptFrame m_aFrames[8];

    int ValidateFrameName(CExoString* pName);
    int PushFrame(SScriptFrame* pFrame);
};

int CScriptFrameStack::PushFrame(SScriptFrame* pFrame) {
    int nSaved24 = pFrame->m_nField24;
    if (pFrame->m_nField10 == 0) {
        int nErr = ValidateFrameName(&pFrame->m_sName);
        if (nErr != 0) {
            return nErr;
        }
        nSaved24 = 0;
    } else {
        m_nCurrentDepth++;
        if (m_nCurrentDepth >= 8) {
            m_nCurrentDepth--;
            return -94;
        }
    }

    m_aFrames[m_nCurrentDepth].m_nField24 = nSaved24;

    m_aFrames[m_nCurrentDepth].m_sName = pFrame->m_sName;
    m_aFrames[m_nCurrentDepth].m_nField00 = pFrame->m_nField00;
    m_aFrames[m_nCurrentDepth].m_nField04 = pFrame->m_nField04;
    m_aFrames[m_nCurrentDepth].m_nField08 = pFrame->m_nField08;
    m_aFrames[m_nCurrentDepth].m_nField0C = pFrame->m_nField0C;

    if (pFrame->m_nField10 != 0) {
        m_aFrames[m_nCurrentDepth].m_nField10 = pFrame->m_nField10;
        m_aFrames[m_nCurrentDepth].m_nField14 = pFrame->m_nField14;
    }

    pFrame->m_nField00 = 0;
    pFrame->m_nField10 = 0;
    return 0;
}
