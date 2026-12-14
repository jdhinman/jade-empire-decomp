// Function: je_render_0059ceb0
// Address:  0x0059ceb0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:51:22.362Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ceb0
/*
 * Notes:
 * Subsystem & Role:
 * CAuroraSurfaceState::operator=() is the copy-assignment operator for a D3D9 renderer surface/material state object in Aurora_Renderer_D3D9.cpp. Rather than rebinding the underlying material-block pointer, it performs an in-place deep copy of the 72-byte material parameter block and copies two trailing 32-bit state fields.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 1 stack argument const CAuroraSurfaceState& rOther at [esp+0x4], callee cleans 4 bytes via ret 0x4, returns *this in EAX).
 * - CAuroraSurfaceState layout:
 *   - +0x00: CAuroraMaterialBlock* m_pMaterialBlock (non-null pointer to a 72-byte / 18-dword POD parameter block).
 *   - +0x18: int m_nBlendFlags.
 *   - +0x1c: int m_nRenderPass.
 * 
 * Algorithm & Side Effects:
 * 1. Copies all 72 bytes (18 dwords) from *rOther.m_pMaterialBlock into *this->m_pMaterialBlock.
 * 2. Copies rOther.m_nBlendFlags (+0x18) and rOther.m_nRenderPass (+0x1c) onto this.
 * 3. Returns *this in EAX. Assumes both this->m_pMaterialBlock and rOther.m_pMaterialBlock are valid non-null pointers.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) lowers the 72-byte struct assignment into an inline rep movsd with ecx = 0x12 (saving ESI and EDI), moves this into EAX before overwriting ECX, and interleaves pop edi before the final store to [eax+0x1c].
 */

struct CAuroraMaterialBlock {
    int m_aData[18];
};

class CAuroraSurfaceState {
public:
    CAuroraSurfaceState& operator=(const CAuroraSurfaceState& rOther);

    CAuroraMaterialBlock* m_pMaterialBlock;
    unsigned char m_pad04[0x14];
    int m_nBlendFlags;
    int m_nRenderPass;
};

CAuroraSurfaceState& CAuroraSurfaceState::operator=(const CAuroraSurfaceState& rOther) {
    *m_pMaterialBlock = *rOther.m_pMaterialBlock;
    m_nBlendFlags = rOther.m_nBlendFlags;
    m_nRenderPass = rOther.m_nRenderPass;
    return *this;
}
