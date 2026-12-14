// Function: je_crt_0053c870
// Address:  0x0053c870 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:56:12.330Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c870
/*
 * Notes:
 * CAurSceneNode::OnStateChange (Engine_Runtime_CRT.cpp) is a __thiscall wrapper method that forwards a two-argument state transition to its base/internal handler and conditionally triggers a 1.0-second subsystem update on the client application when a global sync flag is active.
 * 
 * Globals and struct layout:
 * - g_bFadeSyncEnabled: global 32-bit flag/pointer tested against 0 before invoking the secondary update.
 * - g_pClientExoApp: global pointer to the client application singleton (CClientExoAppInternal).
 * - CClientExoAppInternal +0xD0: CAurFadeController* m_pFadeController — subsystem controller receiving the float parameter.
 * 
 * Parameters and behavior:
 * - Takes two 32-bit stack arguments (nStateType at [esp+0x4], nStateValue at [esp+0x8], callee-cleaned via ret 0x8) with this in ECX.
 * - Immediately forwards this and both arguments to CAurSceneNodeBase::ApplyStateChange.
 * - After the base call returns, checks g_bFadeSyncEnabled != 0; if true, loads g_pClientExoApp->m_pFadeController into ECX and calls SetFadeDuration(1.0f).
 * - Returns void; if g_bFadeSyncEnabled is zero, g_pClientExoApp is never dereferenced.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Leaves ECX untouched across the argument loads (mov eax,[esp+8]; mov edx,[esp+4]; push eax; push edx) so the incoming this pointer passes straight into the first __thiscall.
 * - Encodes the float literal 1.0f directly as push 0x3f800000 without touching the x87 FPU stack.
 */

#include "je_common.h"

class CAurFadeController {
public:
    void SetFadeDuration(float fDuration);
};

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0xD0];
    CAurFadeController* m_pFadeController;
};

extern int g_bFadeSyncEnabled;
extern CClientExoAppInternal* g_pClientExoApp;

class CAurSceneNodeBase {
public:
    void ApplyStateChange(int nStateType, int nStateValue);
};

class CAurSceneNode : public CAurSceneNodeBase {
public:
    void OnStateChange(int nStateType, int nStateValue);
};

void CAurSceneNode::OnStateChange(int nStateType, int nStateValue)
{
    ApplyStateChange(nStateType, nStateValue);
    if (g_bFadeSyncEnabled) {
        g_pClientExoApp->m_pFadeController->SetFadeDuration(1.0f);
    }
}
