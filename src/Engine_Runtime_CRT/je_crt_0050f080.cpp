// Function: je_crt_0050f080
// Address:  0x0050f080 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:35:26.634Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f080
/*
 * Notes:
 * Role & Subsystem:
 * Runtime detail/quality predicate IsRenderDetailEnabled in Engine_Runtime_CRT.cpp. Determines whether a rendering/gameplay detail feature is enabled based on the active game world's override counter and a scaled, clamped global quality/threshold level.
 * 
 * Parameters & Struct Layout:
 * - Takes no arguments (__cdecl) and returns int (1 = enabled, 0 = disabled).
 * - Global g_pAppManager (0x76c924): CAppManager* with CGameWorld* m_pGameWorld at offset +0xA0.
 * - CGameWorld: unsigned int m_nOverrideCount at offset +0x1EC.
 * - Global g_nRenderQualityLevel (0x76cadc): 32-bit signed integer scaled by 0.1f into a normalized [0.0f, 1.0f] float factor.
 * 
 * Algorithm & Side Effects:
 * 1. Reads `pWorld = g_pAppManager->m_pGameWorld`. If `pWorld == NULL` or `pWorld->m_nOverrideCount > 0` (unsigned comparison), returns 1 immediately.
 * 2. Converts `g_nRenderQualityLevel` to float via `fild` and multiplies by `0.1f`.
 * 3. Clamps `fScale` at an upper bound of `1.0f` (`if (1.0f < fScale) fScale = 1.0f;`).
 * 4. Returns 1 if `fScale <= 0.5f`, or 0 otherwise.
 * 
 * Edge Cases & Codegen Details:
 * - Pure read-only query with no side effects; assumes g_pAppManager is non-NULL while safely checking `m_pGameWorld != NULL`.
 * - Compiled with MSVC 7.1 (/O2): emits `ja` for the unsigned `m_nOverrideCount > 0` check, loads `1.0f` for `fcomp st(1); test ah, 0x5; jnp` on `1.0f < fScale`, and constant-folds the clamped `fScale = 1.0f` path (`1.0f <= 0.5f` is statically false) directly to `fstp st(0); xor eax, eax; ret`. The remaining `fScale <= 0.5f` check uses `fcomp [0.5f]; test ah, 0x41; jp` so NaN or > 0.5f returns 0.
 */

#include "je_common.h"

struct CGameWorld {
    unsigned char m_pad00[0x1ec];
    unsigned int m_nOverrideCount;
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;
extern int g_nRenderQualityLevel;

int IsRenderDetailEnabled() {
    CGameWorld* pWorld = g_pAppManager->m_pGameWorld;
    if (pWorld == 0 || pWorld->m_nOverrideCount > 0) {
        return 1;
    }
    float fScale = (float)g_nRenderQualityLevel * 0.1f;
    if (1.0f < fScale) {
        fScale = 1.0f;
    }
    if (fScale <= 0.5f) {
        return 1;
    }
    return 0;
}
