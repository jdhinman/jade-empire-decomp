// Function: je_game_006819d0
// Address:  0x006819d0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:59:45.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006819d0
/*
 * Notes:
 * CMiniGame::SetClippingPlanes validates and stores the near and far camera clipping plane distances for the minigame subsystem, propagating them to the active CAurCamera if present.
 * 
 * Subsystem & Parameters:
 * - Part of the minigame subsystem (CMiniGame, originally in cminigame.cpp, __thiscall, cleans 8 bytes via ret 0x8).
 * - Takes float fNear and float fFar.
 * 
 * Key Struct Layout & Offsets:
 * - CMiniGame::m_pCamera (CAurCamera*) at +0x3FC.
 * - CMiniGame::m_fNearClip at +0x400 and CMiniGame::m_fFarClip at +0x404.
 * - CAurCamera vtable slot +0x50 accepts (float fNear, float fFar).
 * - Global g_pErrorSystem (+0x08 -> CErrorReporter*) logs diagnostic warnings with source line numbers 0x500 (1280) and 0x50B (1291).
 * 
 * Algorithm & Edge Cases:
 * - If fNear > fFar, logs a warning ("The near clipping plane should be < far clipping plane") and swaps the values when storing m_fNearClip = fFar and m_fFarClip = fNear.
 * - Else if fNear < fFar, stores m_fNearClip = fNear and m_fFarClip = fFar directly.
 * - Otherwise (fNear == fFar or unordered), logs a warning ("The near and far clipping plane cannot be equal") and stores m_fNearClip = fNear and m_fFarClip = fFar.
 * - Finally, if m_pCamera is non-null, calls m_pCamera->SetClippingPlanes(m_fNearClip, m_fFarClip).
 * 
 * Compiler Codegen Notes:
 * - Writing the three-way if (fNear > fFar) / else if (fNear < fFar) / else chain causes MSVC 7.1 (/O2) to emit test ah, 0x41; jne for the first branch and test ah, 0x5; jnp for the second, tail-merging only the else-if and else stores while keeping the swapped stores separate, matching all 44 instructions identically.
 */

class CErrorReporter {
public:
    void Report(int nLine, const char* szFile, const char* szMessage);
};

struct CErrorSystem {
    unsigned char m_pad00[0x8];
    CErrorReporter* m_pReporter;
};

extern CErrorSystem* g_pErrorSystem;

class CAurCamera {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void SetClippingPlanes(float fNear, float fFar);
};

class CMiniGame {
public:
    unsigned char m_pad00[0x3FC];
    CAurCamera* m_pCamera;
    float m_fNearClip;
    float m_fFarClip;

    void SetClippingPlanes(float fNear, float fFar);
};

void CMiniGame::SetClippingPlanes(float fNear, float fFar)
{
    if (fNear > fFar)
    {
        g_pErrorSystem->m_pReporter->Report(0x500, ".\\cminigame.cpp", "The near clipping plane should be < far clipping plane");
        m_fNearClip = fFar;
        m_fFarClip = fNear;
    }
    else if (fNear < fFar)
    {
        m_fNearClip = fNear;
        m_fFarClip = fFar;
    }
    else
    {
        g_pErrorSystem->m_pReporter->Report(0x50B, ".\\cminigame.cpp", "The near and far clipping plane cannot be equal");
        m_fNearClip = fNear;
        m_fFarClip = fFar;
    }

    if (m_pCamera != 0)
    {
        m_pCamera->SetClippingPlanes(m_fNearClip, m_fFarClip);
    }
}
