// Function: je_crt_004f5de0
// Address:  0x004f5de0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:04:41.769Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f5de0
/*
 * Notes:
 * CGuiModalHost::ForwardIfActive (0x004f5de0, 16 B) checks whether the active target pointer at offset +0x40 is non-null; if active, it tail-calls DispatchModalAction (0x004f5740) with the same argument, otherwise it returns 0.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiModalHost instance storing void* m_pActiveTarget at offset +0x40.
 * - nAction (int, [esp+0x04]): single 32-bit action argument forwarded to DispatchModalAction (0x004f5740).
 * 
 * Behavior & Invariants:
 * 1. Compares this->m_pActiveTarget (+0x40) against 0.
 * 2. If non-null, tail-jumps to DispatchModalAction (0x004f5740), returning its integer result and letting it clean the 4-byte stack argument.
 * 3. If null, clears eax to 0 via xor eax, eax and returns with ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 5-instruction tail-call guard (cmp dword ptr [ecx+0x40],0; je; jmp; xor eax,eax; ret 4) in 16 bytes with zero stack frame.
 */

struct CGuiModalHost {
    unsigned char m_pad00[0x40];
    void* m_pActiveTarget;

    int DispatchModalAction(int nAction);
    int ForwardIfActive(int nAction);
};

int CGuiModalHost::ForwardIfActive(int nAction) {
    if (m_pActiveTarget != 0) {
        return DispatchModalAction(nAction);
    }
    return 0;
}
