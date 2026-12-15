// Function: je_render_0059f2d0
// Address:  0x0059f2d0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:30:30.206Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f2d0
/*
 * Notes:
 * Function Role & Subsystem:
 * Material/render-effect state mutator in Aurora_Renderer_D3D9.cpp (CAuroraMaterialState::SetEffectParameters) that toggles a render-state bitflag via virtual dispatch and writes three 32-bit effect parameters into the object.
 * 
 * Parameters & Data Structures:
 * - this (CAuroraMaterialState*, ecx): Polymorphic renderer state object:
 *   - vtable+0x58 (index 22): ClearRenderFlag(unsigned int nFlag)
 *   - vtable+0x5C (index 23): SetRenderFlag(unsigned int nFlag)
 *   - +0x1FC: float m_fParam1FC
 *   - +0x200: float m_fParam200
 *   - +0x204: float m_fParam204
 * - bEnable (bool, [esp+0x04]): Controls whether flag 0x02000000 is set or cleared.
 * - fParam200 (float, [esp+0x08]): Stored into m_fParam200 (+0x200).
 * - fParam1FC (float, [esp+0x0C]): Stored into m_fParam1FC (+0x1FC).
 * - fParam204 (float, [esp+0x10]): Stored into m_fParam204 (+0x204).
 * 
 * Algorithm & Side Effects:
 * If bEnable is non-zero, calls SetRenderFlag(0x02000000); otherwise calls ClearRenderFlag(0x02000000). Unconditionally updates m_fParam200, m_fParam1FC, and m_fParam204 in that order regardless of bEnable.
 * 
 * Edge Cases & Codegen Notes:
 * Compiled as __thiscall (ret 0x10) with /Oy; MSVC 7.1 hoists the shared `push 0x2000000` argument above the conditional branch, preserves `this` in esi across the virtual call, and copies the three float parameters via integer registers (eax/ecx/edx) without touching the x87 FPU.
 */

class CAuroraMaterialState {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void ClearRenderFlag(unsigned int nFlag);
    virtual void SetRenderFlag(unsigned int nFlag);

    unsigned char m_pad004[0x1F8];
    float m_fParam1FC;
    float m_fParam200;
    float m_fParam204;

    void SetEffectParameters(bool bEnable, float fParam200, float fParam1FC, float fParam204);
};

void CAuroraMaterialState::SetEffectParameters(bool bEnable, float fParam200, float fParam1FC, float fParam204) {
    if (bEnable) {
        SetRenderFlag(0x2000000);
    } else {
        ClearRenderFlag(0x2000000);
    }
    m_fParam200 = fParam200;
    m_fParam1FC = fParam1FC;
    m_fParam204 = fParam204;
}
