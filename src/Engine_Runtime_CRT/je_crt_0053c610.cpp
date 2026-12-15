// Function: je_crt_0053c610
// Address:  0x0053c610 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:17:01.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c610
/*
 * Notes:
 * CGuiPanel::OnControlEvent is a GUI panel callback in Engine_Runtime_CRT.cpp that reacts to an event originating from a specific embedded child control by clearing state flags and resetting the alpha/scale float on two sibling controls.
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CGuiPanel*) in ECX and two 4-byte stack arguments (`CGuiControl* pControl` at [esp+0x4], `int nEvent` at [esp+0x8], cleaned via `ret 0x8`). The panel embeds `m_TriggerControl` at offset +0x754 and two consecutive 0x1F0-byte `CGuiControl` members: `m_PrimaryControl` at +0x1898 and `m_SecondaryControl` at +0x1A88. Each `CGuiControl` has a float field (`m_fAlpha`) at offset +0x0C (resulting in panel offsets +0x18A4 and +0x1A94) and a 32-bit bitfield at +0x1C modified by `CGuiControl::SetControlFlags` (0x526C50).
 * 
 * Algorithm and invariants: Compares `pControl` against `&m_TriggerControl` (`this + 0x754`). If they do not match, the handler returns immediately with no side effects; `nEvent` is unused. When matched, it calls `SetControlFlags(0, 0, 0)` on `m_PrimaryControl` (clearing bits 2–4 of its flags at +0x1C), sets `m_PrimaryControl.m_fAlpha = 1.0f` (`0x3F800000`), and repeats the exact sequence for `m_SecondaryControl`.
 * 
 * Codegen details: Under MSVC 7.1 /O2, `this` is preserved in ESI across both `__thiscall` invocations. The compiler schedules the first immediate float store `mov DWORD PTR [esi+0x18a4], 0x3f800000` after pushing the three zero arguments and loading `lea ecx, [esi+0x1a88]` for the second call, right before `call SetControlFlags`.
 */

class CGuiControl {
public:
    unsigned char m_pad000[0x0c];
    float m_fAlpha;
    unsigned char m_pad010[0x1e0];

    void SetControlFlags(int bFlag1, int bFlag2, int bFlag3);
};

class CGuiPanel {
public:
    unsigned char m_pad000[0x754];
    CGuiControl m_TriggerControl;
    unsigned char m_pad944[0x1898 - 0x754 - 0x1f0];
    CGuiControl m_PrimaryControl;
    CGuiControl m_SecondaryControl;

    void OnControlEvent(CGuiControl* pControl, int nEvent);
};

void CGuiPanel::OnControlEvent(CGuiControl* pControl, int nEvent) {
    if (pControl == &m_TriggerControl) {
        m_PrimaryControl.SetControlFlags(0, 0, 0);
        m_PrimaryControl.m_fAlpha = 1.0f;
        m_SecondaryControl.SetControlFlags(0, 0, 0);
        m_SecondaryControl.m_fAlpha = 1.0f;
    }
}
