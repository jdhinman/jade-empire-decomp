// Function: je_render_005df0f0
// Address:  0x005df0f0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:04:36.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df0f0
/*
 * Notes:
 * CAurCameraFov::StartFovTransition (0x005DF0F0, 112 bytes, Aurora_Renderer_D3D9.cpp) initiates a timed field-of-view interpolation on an Aurora camera object.
 * 
 * Parameters & Layout:
 * - this (CAurCameraFov*): camera controller instance containing m_fCurrentFov at offset +0x2A0 (float, vertical FOV in degrees) and m_pTransition at offset +0x2A4 (CFovTransition*).
 * - fTargetFov (float): destination field of view stored into CFovTransition::m_fTargetFov (+0x0C).
 * - fDuration (float): transition duration in seconds stored into CFovTransition::m_fDuration (+0x00).
 * - nMode (int): interpolation mode or curve identifier stored into CFovTransition::m_nMode (+0x10).
 * - CFovTransition (20 bytes / 0x14 bytes): { m_fDuration (+0x00), m_fElapsed (+0x04), m_fStartFov (+0x08), m_fTargetFov (+0x0C), m_nMode (+0x10) }.
 * 
 * Algorithm & Side Effects:
 * If an active CFovTransition is already attached at m_pTransition (+0x2A4), the method deletes it via operator delete and resets m_fCurrentFov (+0x2A0) back to the default 45.0f baseline (0x42340000). It then allocates a fresh 20-byte CFovTransition via operator new, initializes m_fDuration to fDuration, m_fElapsed to 0.0f, m_fTargetFov to fTargetFov, m_fStartFov to the current m_fCurrentFov value, and m_nMode to nMode.
 * 
 * Modding & Codegen Notes:
 * The hardcoded 45.0f reset when interrupting an active transition is a classic target for widescreen/FOV camera mods that want smooth chaining from the live FOV instead of snapping back to 45 degrees. Under MSVC 7.1 /O2, deleting the existing pointer resets m_fCurrentFov inline before the 0x14-byte allocation, and all scalar float copies lower directly to integer mov transfers rather than x87 loads/stores.
 */

#include "je_common.h"

struct CFovTransition {
    float m_fDuration;
    float m_fElapsed;
    float m_fStartFov;
    float m_fTargetFov;
    int m_nMode;
};

class CAurCameraFov {
public:
    unsigned char m_pad00[0x2A0];
    float m_fCurrentFov;
    CFovTransition* m_pTransition;

    void StartFovTransition(float fTargetFov, float fDuration, int nMode);
};

void CAurCameraFov::StartFovTransition(float fTargetFov, float fDuration, int nMode) {
    if (m_pTransition) {
        delete m_pTransition;
        m_fCurrentFov = 45.0f;
    }
    m_pTransition = new CFovTransition;
    m_pTransition->m_fDuration = fDuration;
    m_pTransition->m_fElapsed = 0.0f;
    m_pTransition->m_fTargetFov = fTargetFov;
    m_pTransition->m_fStartFov = m_fCurrentFov;
    m_pTransition->m_nMode = nMode;
}
