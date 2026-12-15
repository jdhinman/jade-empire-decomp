// Function: je_render_005eb370
// Address:  0x005eb370 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:00:48.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb370
/*
 * Notes:
 * Role & Subsystem:
 * `SetMainSceneEnvIntensity` (`Aurora_Renderer_D3D9.cpp`) resolves the active primary Aurora renderer scene and forwards a floating-point environment/post-processing intensity parameter to its environment subobject.
 * 
 * Parameters & Struct Layout:
 * - `fValue` (`[esp+0x4]`, `float`, `__cdecl` caller-cleaned `ret`): floating-point intensity/factor passed directly to `CAuroraSceneEnv::SetIntensity`, where it is clamped to `[0.0f, 1.0f]` and stored at `+0x864`.
 * - Global `g_pMainScene` (`CAuroraScene*`): cached pointer to the primary scene.
 * - `CAuroraScene`:
 *   - `+0x444`: `m_pEnvironment` (`CAuroraSceneEnv*`), scene environment/rendering controller subobject.
 * 
 * Algorithm & Side Effects:
 * Checks `g_pMainScene`; if `NULL`, attempts to look up `"mainscene"` via `FindAuroraScene`, falling back to `"scene"` if still `NULL`. When a valid scene is found, invokes `pScene->m_pEnvironment->SetIntensity(fValue)` and returns `true` (`al = 1`); otherwise returns `false` (`al = 0`) with no side effects.
 * 
 * Edge Cases & Codegen Notes:
 * Returns `false` safely when neither `g_pMainScene` nor either named scene exists, though it assumes `m_pEnvironment` is non-null once a scene is resolved. Structuring the final guard as `if (pScene) { ... return true; } return false;` places `xor al, al; ret` at the function tail and passes `fValue` via integer `mov ecx, [esp+0x4]; push ecx`, matching all 21 instructions verbatim.
 */

#include "je_common.h"

struct CAuroraSceneEnv {
    void SetIntensity(float fValue);
};

struct CAuroraScene {
    uint8_t m_pad00[0x444];
    CAuroraSceneEnv* m_pEnvironment;
};

extern CAuroraScene* g_pMainScene;
extern "C" CAuroraScene* FindAuroraScene(const char* sSceneName);

bool SetMainSceneEnvIntensity(float fValue) {
    CAuroraScene* pScene = g_pMainScene;
    if (!pScene) {
        pScene = FindAuroraScene("mainscene");
        if (!pScene) {
            pScene = FindAuroraScene("scene");
        }
    }
    if (pScene) {
        pScene->m_pEnvironment->SetIntensity(fValue);
        return true;
    }
    return false;
}
