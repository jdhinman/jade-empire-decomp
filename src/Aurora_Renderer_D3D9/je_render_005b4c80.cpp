// Function: je_render_005b4c80
// Address:  0x005b4c80 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:20:23.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4c80
/*
 * Notes:
 * Function Role & Subsystem:
 * CAuroraRenderState::SetRenderParam (Aurora_Renderer_D3D9.cpp) updates a cached floating-point render parameter on the Direct3D 9 renderer state object and notifies the object's virtual dirty-tracking handler only when the value actually changes.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX and `float fValue` at `[esp+0x4]`, returning `void` and cleaning 4 bytes on return (`ret 0x4`).
 * Key object offsets:
 * - +0x00 (vtable pointer): virtual table containing `MarkStateDirty(int nDirtyFlags, int bImmediate)` at offset `+0x230` (slot 140).
 * - +0x278 (`float m_fRenderParam`): cached floating-point parameter value.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. Compares `fValue != m_fRenderParam` using x87 unordered floating-point comparison (`fucompp`).
 * 2. If equal, returns immediately without writing memory or invoking virtual callbacks.
 * 3. If different (or unordered/NaN), stores `fValue` into `m_fRenderParam` and invokes virtual `MarkStateDirty(4, 0)` to flag bitmask `0x4` as dirty.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) loads `m_fRenderParam` then `fValue` onto the x87 stack, emits `fucompp; fnstsw ax; test ah, 0x44; jnp` to skip the update when equal, and copies the new float via EAX interleaved with pushing `0` and `4` before the indirect virtual call `call DWORD PTR [edx+0x230]`.
 */

class CAuroraRenderState {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual void VSlot004(); virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007();
    virtual void VSlot008(); virtual void VSlot009(); virtual void VSlot010(); virtual void VSlot011();
    virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014(); virtual void VSlot015();
    virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020(); virtual void VSlot021(); virtual void VSlot022(); virtual void VSlot023();
    virtual void VSlot024(); virtual void VSlot025(); virtual void VSlot026(); virtual void VSlot027();
    virtual void VSlot028(); virtual void VSlot029(); virtual void VSlot030(); virtual void VSlot031();
    virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034(); virtual void VSlot035();
    virtual void VSlot036(); virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void VSlot040(); virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043();
    virtual void VSlot044(); virtual void VSlot045(); virtual void VSlot046(); virtual void VSlot047();
    virtual void VSlot048(); virtual void VSlot049(); virtual void VSlot050(); virtual void VSlot051();
    virtual void VSlot052(); virtual void VSlot053(); virtual void VSlot054(); virtual void VSlot055();
    virtual void VSlot056(); virtual void VSlot057(); virtual void VSlot058(); virtual void VSlot059();
    virtual void VSlot060(); virtual void VSlot061(); virtual void VSlot062(); virtual void VSlot063();
    virtual void VSlot064(); virtual void VSlot065(); virtual void VSlot066(); virtual void VSlot067();
    virtual void VSlot068(); virtual void VSlot069(); virtual void VSlot070(); virtual void VSlot071();
    virtual void VSlot072(); virtual void VSlot073(); virtual void VSlot074(); virtual void VSlot075();
    virtual void VSlot076(); virtual void VSlot077(); virtual void VSlot078(); virtual void VSlot079();
    virtual void VSlot080(); virtual void VSlot081(); virtual void VSlot082(); virtual void VSlot083();
    virtual void VSlot084(); virtual void VSlot085(); virtual void VSlot086(); virtual void VSlot087();
    virtual void VSlot088(); virtual void VSlot089(); virtual void VSlot090(); virtual void VSlot091();
    virtual void VSlot092(); virtual void VSlot093(); virtual void VSlot094(); virtual void VSlot095();
    virtual void VSlot096(); virtual void VSlot097(); virtual void VSlot098(); virtual void VSlot099();
    virtual void VSlot100(); virtual void VSlot101(); virtual void VSlot102(); virtual void VSlot103();
    virtual void VSlot104(); virtual void VSlot105(); virtual void VSlot106(); virtual void VSlot107();
    virtual void VSlot108(); virtual void VSlot109(); virtual void VSlot110(); virtual void VSlot111();
    virtual void VSlot112(); virtual void VSlot113(); virtual void VSlot114(); virtual void VSlot115();
    virtual void VSlot116(); virtual void VSlot117(); virtual void VSlot118(); virtual void VSlot119();
    virtual void VSlot120(); virtual void VSlot121(); virtual void VSlot122(); virtual void VSlot123();
    virtual void VSlot124(); virtual void VSlot125(); virtual void VSlot126(); virtual void VSlot127();
    virtual void VSlot128(); virtual void VSlot129(); virtual void VSlot130(); virtual void VSlot131();
    virtual void VSlot132(); virtual void VSlot133(); virtual void VSlot134(); virtual void VSlot135();
    virtual void VSlot136(); virtual void VSlot137(); virtual void VSlot138(); virtual void VSlot139();
    virtual void MarkStateDirty(int nDirtyFlags, int bImmediate);

    uint8_t m_pad04[0x274];
    float m_fRenderParam;

    void SetRenderParam(float fValue);
};

void CAuroraRenderState::SetRenderParam(float fValue) {
    if (fValue != m_fRenderParam) {
        m_fRenderParam = fValue;
        MarkStateDirty(4, 0);
    }
}
