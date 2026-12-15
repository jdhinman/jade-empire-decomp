// Function: je_crt_00540be0
// Address:  0x00540be0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:29:19.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540be0
/*
 * Notes:
 * CGuiDialogScreen::Update updates a derived Aurora GUI screen each frame, forwarding the frame delta to its base panel class and performing a deferred layout rebuild once any active screen transition has completed.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (this pointer in ECX, single 32-bit float argument cleaned via ret 0x4).
 * - fDeltaTime (float): Elapsed frame time in seconds forwarded directly to CGuiPanel::Update.
 * - CGuiPanel::m_pOwner (CGuiScreenOwner*) resides at offset 0x28; vtable slot 0 (+0x00) returns the CGuiTransitionState* controller.
 * - CGuiDialogScreen::m_bNeedsRebuild (int) resides at offset 0x456C.
 * 
 * Algorithm and side effects:
 * - Invokes CGuiPanel::Update(fDeltaTime) to tick base panel timers.
 * - Checks m_bNeedsRebuild (+0x456C); if non-zero, calls m_pOwner->GetTransitionState()->IsIdle().
 * - When the transition state reports idle (non-zero return), invokes RebuildLayout() on this screen and clears m_bNeedsRebuild back to 0.
 * 
 * Edge cases and invariants:
 * - Short-circuit evaluation avoids dereferencing m_pOwner unless m_bNeedsRebuild is non-zero; when m_bNeedsRebuild is set, both m_pOwner and the returned transition-state object are assumed non-null.
 * 
 * Compiler codegen details:
 * - Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy), forwarding fDeltaTime directly to the base call avoids x87 FPU instructions by transferring the 32-bit float via `mov eax, DWORD PTR [esp+0x4]; push eax`, and preserves `this` across calls in ESI.
 */

#include "je_common.h"

class CGuiTransitionState {
public:
    int IsIdle();
};

class CGuiScreenOwner {
public:
    virtual CGuiTransitionState* GetTransitionState() = 0;
};

class CGuiPanel {
public:
    unsigned char m_pad000[0x28];
    CGuiScreenOwner* m_pOwner;

    void Update(float fDeltaTime);
};

class CGuiDialogScreen : public CGuiPanel {
public:
    unsigned char m_pad02C[0x4540];
    int m_bNeedsRebuild;

    void RebuildLayout();
    void Update(float fDeltaTime);
};

void CGuiDialogScreen::Update(float fDeltaTime) {
    CGuiPanel::Update(fDeltaTime);
    if (m_bNeedsRebuild && m_pOwner->GetTransitionState()->IsIdle()) {
        RebuildLayout();
        m_bNeedsRebuild = 0;
    }
}
