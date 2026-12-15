// Function: je_render_005eb320
// Address:  0x005eb320 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:00:44.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb320
/*
 * Notes:
 * Role & Subsystem:
 * AuroraSetActiveSceneRenderOption updates a 32-bit render configuration field on the active Aurora scene's render-data object (Aurora_Renderer_D3D9.cpp). It is invoked from game-layer setup code to configure scene-level rendering state without requiring callers to hold a direct scene pointer.
 * 
 * Parameters & Data Structures:
 * - nOption (int, [esp+0x4]): 32-bit option/value written to the scene's render data structure.
 * - g_pCurrentScene (CAuroraScene*, VA 0x0079e124): Cached global pointer to the active Aurora scene.
 * - CAuroraScene::m_pRenderData (+0x444): Pointer to CAuroraSceneRenderData owning the scene's D3D9 rendering parameters.
 * - CAuroraSceneRenderData::m_nRenderOption (+0x85c): Target 32-bit render option field updated by this routine.
 * - Return value (bool, AL): Returns true (1) if a valid scene was located and updated, or false (0) if no scene was found.
 * 
 * Algorithm & Side Effects:
 * Loads g_pCurrentScene; if NULL, queries AuroraFindSceneByName("mainscene") (VA 0x005e8050), and if still NULL, falls back to AuroraFindSceneByName("scene"). When a non-null scene is resolved, it dereferences m_pRenderData (+0x444), writes nOption to +0x85c, and returns true. Otherwise, it returns false without side effects.
 * 
 * Edge Cases & Codegen:
 * Assumes pScene->m_pRenderData is non-null whenever a scene exists, and does not cache fallback lookups back into g_pCurrentScene. Compiled under MSVC 2003 (/O2) as a __cdecl function with sequential fallback jumps into the shared store block and a tail xor al, al; ret for the failure path.
 */

struct CAuroraSceneRenderData {
    unsigned char m_pad000[0x85c];
    int m_nRenderOption;
};

struct CAuroraScene {
    unsigned char m_pad000[0x444];
    CAuroraSceneRenderData* m_pRenderData;
};

extern CAuroraScene* g_pCurrentScene;
extern "C" CAuroraScene* AuroraFindSceneByName(const char* pSceneName);

bool AuroraSetActiveSceneRenderOption(int nOption) {
    CAuroraScene* pScene = g_pCurrentScene;
    if (pScene == 0) {
        pScene = AuroraFindSceneByName("mainscene");
    }
    if (pScene == 0) {
        pScene = AuroraFindSceneByName("scene");
    }
    if (pScene != 0) {
        pScene->m_pRenderData->m_nRenderOption = nOption;
        return true;
    }
    return false;
}
