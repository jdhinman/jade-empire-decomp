// Function: je_game_00409300
// Address:  0x00409300 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:07:51.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409300
/*
 * Notes:
 * CClientExoAppInternal::UpdateScreenTint (BioWare_GameLogic.cpp, 0x00409300, 293 bytes) evaluates prioritized full-screen color-tint / post-process overlay states (forced dark tint, conversation/focus dual tint, active area tint zone, and fallback area tint) and applies or disables the renderer screen tint.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CClientExoAppInternal* instance:
 *   - +0xA0: m_pModule (CClientModule*) active loaded module with area tint zone at +0x120 (m_pAreaTintZone).
 *   - +0xEB88: m_oidConversationTarget (uint32_t) active conversation target OID (compared against g_oidInvalid).
 *   - +0xEC30: m_bForceDarkTint (int32_t) non-zero when forced dark overlay (g_vDarkTintColor, g_fDarkTintAlpha = 0.18f) is active.
 *   - +0xED34: m_vAreaTintColor (CFloatVec3) fallback area tint RGB color.
 *   - +0xED40: m_fAreaTintAlpha (float) fallback area tint alpha (< 1.0f activates tint).
 * 
 * Algorithm & Priority Order:
 * 1. If m_bForceDarkTint != 0: enables tint and applies (&g_vDarkTintColor, g_fDarkTintAlpha).
 * 2. Else if m_oidConversationTarget != g_oidInvalid, OR player exists and has active effect 0x12: enables tint and applies dual tint (&g_vFocusTintColorA, 0.0f, &g_vFocusTintColorB, 0.4f).
 * 3. Else if module has an active m_pAreaTintZone: queries GetTintParams(&vColor, &fAlpha), enables tint, and applies (&vColor, fAlpha).
 * 4. Else if m_fAreaTintAlpha < 1.0f: enables tint and applies (&m_vAreaTintColor, m_fAreaTintAlpha).
 * 5. Else: calls DisableScreenTint().
 * 
 * Compiler Codegen Notes:
 * Expressing the priority ladder as a single if / else if / else chain without explicit early returns causes MSVC 7.1 (/O2) to tail-duplicate the epilogue on each branch while merging the two identical SetScreenDualTint blocks at the first occurrence (0x00409342).
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern void __cdecl EnableScreenTint();
extern void __cdecl DisableScreenTint();
extern void __cdecl SetScreenTintColor(const CFloatVec3* pColor, float fAlpha);
extern void __cdecl SetScreenDualTint(const CFloatVec3* pColorA, float fAlphaA, const CFloatVec3* pColorB, float fAlphaB);

extern uint32_t g_oidInvalid;
extern CFloatVec3 g_vDarkTintColor;
extern float g_fDarkTintAlpha;
extern CFloatVec3 g_vFocusTintColorA;
extern CFloatVec3 g_vFocusTintColorB;

class CPlayerObject {
public:
    int32_t HasActiveEffect(int32_t nEffectType);
};

class CAreaTintZone {
public:
    bool IsTintActive();
    void GetTintParams(CFloatVec3* pOutColor, float* pOutAlpha);
};

class CClientModule {
public:
    uint8_t m_pad00[0x120];
    CAreaTintZone* m_pAreaTintZone;

    CPlayerObject* GetPlayerObject();
};

class CClientExoAppInternal {
public:
    uint8_t m_pad00[0xA0];
    CClientModule* m_pModule;
    uint8_t m_padA4[0xEAE4];
    uint32_t m_oidConversationTarget;
    uint8_t m_padEB8C[0xA4];
    int32_t m_bForceDarkTint;
    uint8_t m_padEC34[0x100];
    CFloatVec3 m_vAreaTintColor;
    float m_fAreaTintAlpha;

    void UpdateScreenTint();
};

void CClientExoAppInternal::UpdateScreenTint() {
    CClientModule* pModule = m_pModule;
    if (m_bForceDarkTint) {
        EnableScreenTint();
        SetScreenTintColor(&g_vDarkTintColor, g_fDarkTintAlpha);
    } else if (m_oidConversationTarget != g_oidInvalid) {
        EnableScreenTint();
        SetScreenDualTint(&g_vFocusTintColorA, 0.0f, &g_vFocusTintColorB, 0.4f);
    } else if (pModule && pModule->GetPlayerObject() && pModule->GetPlayerObject()->HasActiveEffect(0x12)) {
        EnableScreenTint();
        SetScreenDualTint(&g_vFocusTintColorA, 0.0f, &g_vFocusTintColorB, 0.4f);
    } else if (pModule && pModule->m_pAreaTintZone && pModule->m_pAreaTintZone->IsTintActive()) {
        CFloatVec3 vColor(0.0f, 0.0f, 0.0f);
        float fAlpha;
        pModule->m_pAreaTintZone->GetTintParams(&vColor, &fAlpha);
        EnableScreenTint();
        SetScreenTintColor(&vColor, fAlpha);
    } else if (m_fAreaTintAlpha < 1.0f) {
        EnableScreenTint();
        SetScreenTintColor(&m_vAreaTintColor, m_fAreaTintAlpha);
    } else {
        DisableScreenTint();
    }
}
