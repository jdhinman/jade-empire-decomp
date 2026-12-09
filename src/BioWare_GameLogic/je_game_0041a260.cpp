// Function: je_game_0041a260
// Address:  0x0041a260 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:22:02.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041a260
/*
 * Notes:
 * Member function CEnvColorController::SetTargetColor(CColor4 color, float fDuration, int bClearFlag) in the area environment/lighting interpolation subsystem (0x0041a260, 205 bytes, __thiscall, 0x10-byte local frame, callee of 0x00499da0).
 * 
 * Role and Algorithm:
 * Configures a color transition (or immediate color assignment) on the controller's underlying CColorTarget (m_pTarget at offset 0x38).
 * 1. If bClearFlag != 0, clears transition bit 0x1000 via ClearTransitionFlags(0x1000) (0x00419990).
 * 2. If fDuration <= 0.0f, applies the target color immediately via virtual slot 9 (vtable offset 0x24) m_pTarget->SetColorImmediate(&color, color) and returns.
 * 3. Otherwise (fDuration > 0.0f), initiates an animated transition: stores fDuration into m_fDuration (offset 0x84), resets m_fElapsed (offset 0x88) to 0.0f, queries the current color via virtual slot 11 (vtable offset 0x2C) GetCurrentColor(&curColor) and stores it in m_StartColor (offset 0x58), stores color in m_TargetColor (offset 0x48), backs up m_nFlags (offset 0xD0) into m_nPrevFlags (offset 0xCC), and sets bit 0x1000 in m_nFlags.
 * 
 * Compiler Codegen Notes:
 * The 0x10-byte stack frame holds the temporary CColor4 curColor returned by GetCurrentColor. Setting bit 0x1000 on m_nFlags emits or ah, 0x10, and the <= 0.0f check emits fcomp 0.0f / fnstsw ax / test ah, 0x41 / jp.
 */

struct CColor4 {
    float r;
    float g;
    float b;
    float a;
};

class CColorTarget {
public:
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual void SetColorImmediate(CColor4* pOut, CColor4 color);
    virtual void V10();
    virtual CColor4* GetCurrentColor(CColor4* pOut);
};

class CEnvColorController {
public:
    unsigned char m_pad00[0x38];
    CColorTarget* m_pTarget;
    unsigned char m_pad3C[0xc];
    CColor4 m_TargetColor;
    CColor4 m_StartColor;
    unsigned char m_pad68[0x1c];
    float m_fDuration;
    float m_fElapsed;
    unsigned char m_pad8C[0x40];
    unsigned int m_nPrevFlags;
    unsigned int m_nFlags;

    void ClearTransitionFlags(unsigned int nMask);
    void SetTargetColor(CColor4 color, float fDuration, int bClearFlag);
};

void CEnvColorController::SetTargetColor(CColor4 color, float fDuration, int bClearFlag) {
    if (bClearFlag != 0) {
        ClearTransitionFlags(0x1000);
    }

    if (fDuration <= 0.0f) {
        m_pTarget->SetColorImmediate(&color, color);
        return;
    }

    m_fDuration = fDuration;
    m_fElapsed = 0.0f;
    CColor4 curColor;
    m_StartColor = *m_pTarget->GetCurrentColor(&curColor);
    m_TargetColor = color;
    m_nPrevFlags = m_nFlags;
    m_nFlags |= 0x1000;
}
