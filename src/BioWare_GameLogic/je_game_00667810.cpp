// Function: je_game_00667810
// Address:  0x00667810 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:37:22.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667810
/*
 * Notes:
 * CAudioStreamController::UpdateStreamPair updates the primary and optional secondary audio stream layers and returns a pointer to a two-element global status array.
 * 
 * Parameters: None (implicit this in ECX). Returns int* pointing to g_aStreamStatus[2].
 * 
 * Key fields on CAudioStreamController: m_nSecondaryId (+0xD374, -1 when inactive), m_aPrimaryBuf (+0xE410), m_pSecondaryBuf (+0xE57C, pointer to secondary stream buffer), m_aStreamContext (+0xE580), and m_aStreamOutput (+0xE630).
 * 
 * Algorithm: Always calls ProcessStreamLayer(m_aPrimaryBuf, m_aStreamContext, m_aStreamOutput, 13, 0) and writes the result to g_aStreamStatus[0]. Then checks whether m_pSecondaryBuf is non-null and m_nSecondaryId != -1; if both hold, invokes ProcessStreamLayer(m_pSecondaryBuf, m_aStreamContext, m_aStreamOutput, 13, 1) and stores the result in g_aStreamStatus[1]; otherwise clears g_aStreamStatus[1] to 0. Returns g_aStreamStatus.
 * 
 * Compiler codegen details: MSVC 7.1 hoists the addresses of m_aStreamContext (ebx) and m_aStreamOutput (edi) into callee-saved registers across both calls and tail-duplicates the epilogue pop/return sequence in the if and else branches.
 */

extern int g_aStreamStatus[2];

class CAudioStreamController {
public:
    int m_nPad0[13533];
    int m_nSecondaryId;
    int m_nPadD378[1062];
    unsigned char m_aPrimaryBuf[364];
    void* m_pSecondaryBuf;
    unsigned char m_aStreamContext[176];
    unsigned char m_aStreamOutput[16];

    int ProcessStreamLayer(void* pBuf, void* pCtx, void* pOut, int nMode, int nLayer);
    int* UpdateStreamPair();
};

int* CAudioStreamController::UpdateStreamPair() {
    g_aStreamStatus[0] = ProcessStreamLayer(m_aPrimaryBuf, m_aStreamContext, m_aStreamOutput, 13, 0);
    if (m_pSecondaryBuf != 0 && m_nSecondaryId != -1) {
        g_aStreamStatus[1] = ProcessStreamLayer(m_pSecondaryBuf, m_aStreamContext, m_aStreamOutput, 13, 1);
    } else {
        g_aStreamStatus[1] = 0;
    }
    return g_aStreamStatus;
}
