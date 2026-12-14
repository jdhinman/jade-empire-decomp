// Function: je_render_00402d60
// Address:  0x00402d60 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:39:53.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402d60
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor for a render asset record (CRenderAssetRecord::CRenderAssetRecord) in the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Constructs its embedded 16-byte CResRef member at offset +0xc via CResRef::CResRef (0x654d20), then initializes the three leading 32-bit header fields to (0, 0, -1).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the 28-byte (0x1c) CRenderAssetRecord instance.
 *   - Offset +0x00 (m_nAssetFlags): 32-bit flags field, initialized to 0.
 *   - Offset +0x04 (m_nAssetState): 32-bit state/pointer field, initialized to 0.
 *   - Offset +0x08 (m_nAssetIndex): Signed 32-bit index/handle, initialized to -1 (0xffffffff).
 *   - Offset +0x0c (m_resRef): Embedded 16-byte CResRef resource name constructed via 0x654d20.
 * 
 * Algorithm & Side Effects:
 * Preserves this in ESI, invokes CResRef::CResRef() on (this + 0xc) to zero-fill the 16-byte resource reference, stores 0 into [this+0x0], 0 into [this+0x4], and -1 into [this+0x8], then returns this in EAX per the x86 MSVC __thiscall constructor ABI.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /EHsc) omits SEH fs:[0] overhead because CResRef::CResRef() is non-throwing, emits lea ecx,[esi+0xc] / call 0x654d20 prior to the constructor body assignments, and uses three immediate-to-memory mov DWORD PTR stores before mov eax,esi / pop esi / ret.
 */

class CGameResRef {
public:
    char m_resRef[16];

    CGameResRef() throw();
};

class CRenderAssetRecord {
public:
    unsigned int m_nAssetFlags;
    unsigned int m_nAssetState;
    int m_nAssetIndex;
    CGameResRef m_resRef;

    CRenderAssetRecord();
};

CRenderAssetRecord::CRenderAssetRecord() {
    m_nAssetFlags = 0;
    m_nAssetState = 0;
    m_nAssetIndex = -1;
}
