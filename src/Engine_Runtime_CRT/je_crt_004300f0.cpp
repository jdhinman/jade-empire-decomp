// Function: je_crt_004300f0
// Address:  0x004300f0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:49.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004300f0
/*
 * Notes:
 * CScriptHandler::ResetFlag clears the handler's active state field and returns 1 (success), conforming to a 2-argument virtual/callback handler signature.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CScriptHandler instance.
 * - nArg1 ([esp+0x04]), nArg2 ([esp+0x08]): unused 32-bit callback parameters popped on return (ret 0x8).
 * - this+0x68 (m_nState): 32-bit state/flag field cleared to 0.
 * 
 * Algorithm and side effects:
 * Writes 0 to [ecx+0x68], loads 1 into eax as the boolean success result, and returns while cleaning up 8 bytes of stack arguments.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to three instructions (mov DWORD PTR [ecx+0x68],0; mov eax,1; ret 8), totaling 15 bytes with zero stack frame.
 */

struct CScriptHandler {
    unsigned char m_pad00[0x68];
    int m_nState;

    int ResetFlag(int nArg1, int nArg2);
};

int CScriptHandler::ResetFlag(int nArg1, int nArg2) {
    m_nState = 0;
    return 1;
}
