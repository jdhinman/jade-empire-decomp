// Function: je_crt_0045bf20
// Address:  0x0045bf20 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:45:20.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bf20
/*
 * Notes:
 * CModelNode::MarkDirty sets the dirty/update-required flag on an Aurora model/animation node so its cached transform or state will be recomputed on the next frame.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CModelNode instance.
 * - nFlags ([esp+0x04]): unused 32-bit parameter kept for virtual/callback interface compatibility and cleaned up by callee (ret 0x4).
 * - this+0x8c (m_bDirty): 32-bit boolean dirty flag set to 1.
 * 
 * Algorithm and side effects:
 * Writes the immediate 32-bit integer 1 directly to [ecx+0x8c] and returns, popping the single 4-byte stack argument. No validation or cascading propagation is performed here.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to two instructions (mov DWORD PTR [ecx+0x8c],1; ret 4), totaling 13 bytes with zero local frame.
 */

struct CModelNode {
    unsigned char m_pad00[0x8c];
    int m_bDirty;

    void MarkDirty(int nFlags);
};

void CModelNode::MarkDirty(int nFlags) {
    m_bDirty = 1;
}
