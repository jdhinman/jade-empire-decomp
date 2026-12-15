// Function: je_render_005a1810
// Address:  0x005a1810 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:16:05.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1810
/*
 * Notes:
 * CRenderNode::IsMeshFlagSet is a __thiscall boolean-byte predicate (BioWare Aurora D3D9 renderer subsystem, VA 0x005a1810, 24 bytes, called by 0x006163e0) that safely checks bit 14 of the 16-bit flags word at offset +0x50 inside the optional mesh/geometry subobject pointed to by offset +0x44.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CRenderNode containing a nullable CRenderMeshData* pointer m_pMeshData at offset +0x44.
 * - CRenderMeshData+0x50: 16-bit bitfield word where bit 14 (mask 0x4000) is a 1-bit flag exposed via an inline unsigned char getter.
 * - Return (AL, unsigned char): 1 if m_pMeshData is non-null and bit 14 is set; 0 otherwise.
 * 
 * Algorithm & Side Effects:
 * Read-only query with no state mutations. Loads m_pMeshData from [this + 0x44]; if NULL, short-circuits to return 0. Otherwise extracts bit 14 from [m_pMeshData + 0x50] and returns 1 if non-zero or 0 if clear.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, returning an `unsigned char` (rather than `bool`) emits 8-bit epilogues (`mov al, 1; ret` / `xor al, al; ret`), and narrowing the 1-bit `unsigned short` bitfield to `unsigned char` inside an inline getter prevents `c2` from folding the test into `test byte ptr [eax+51h], 40h`, producing the exact `mov ax, [eax+50h]; shr eax, 0Eh; test al, 1` sequence (11/11 instructions, 24 bytes).
 */

struct CRenderMeshData {
    unsigned char m_pad00[0x50];
    unsigned short m_nLow : 14;
    unsigned short m_bBit14 : 1;
    unsigned short m_nHigh : 1;
    unsigned char GetBit14() const { return (unsigned char)m_bBit14; }
};
class CRenderNode { public: unsigned char m_pad00[0x44]; CRenderMeshData* m_pMeshData; unsigned char IsMeshFlagSet(); };
unsigned char CRenderNode::IsMeshFlagSet() {
    if (m_pMeshData && m_pMeshData->GetBit14()) return 1;
    return 0;
}
