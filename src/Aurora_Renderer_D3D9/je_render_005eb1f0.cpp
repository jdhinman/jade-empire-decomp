// Function: je_render_005eb1f0
// Address:  0x005eb1f0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:24:39.031Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb1f0
/*
 * Notes:
 * Purpose: fetch a 12-byte Vector3 associated with the current Aurora scene and hand it back to the caller; when no scene exists, return a sentinel (-1.0f, -1.0f, -1.0f). Engine role: shared scene accessor called from several subsystems (callers live in AI_Pathing_WalkMesh, Animation_Skeleton, BioWare_GameLogic and Aurora_Renderer_D3D9 TUs), so it belongs to the renderer TU but serves the whole engine. Signature: cdecl, single out pointer at [esp+4], plain ret (caller cleans), returns the out pointer in EAX. Global dword_79E124 is the scene/renderer singleton; it is never written here, only read and lazily resolved through the scene registry (array at dword_79E184, count at dword_79E188, name compared with _stricmp against record+0x3C1). On success the code loads the pointer member at scene+0x444 and copies the three floats at +0x18 of that object. On failure it stores 0xBF800000 three times. Invariants: out is only written, never read first; the copy stages source dwords through ESI one at a time, so it stays correct if out aliases the source. Compiler quirks: MSVC 7.1 lowers a 12-byte POD copy to three dword moves and duplicates the destination pointer into EDX so EAX retains the return value; aggregate initialization with parentheses is rejected, hence the out-parameter form.
 */

#include "je_common.h"

struct SceneInner {
    char m_pad[0x18];
    Vector3 m_v;
};

struct Scene {
    char m_pad[0x444];
    SceneInner* m_pInner;
};

extern Scene* g_pScene;
Scene* FindScene(const char* name);

Vector3* GetSceneVector(Vector3* out)
{
    Scene* s = g_pScene;
    if (!s)
        s = FindScene("mainscene");
    if (!s)
        s = FindScene("scene");
    if (s) {
        *out = s->m_pInner->m_v;
        return out;
    }
    out->x = -1.0f;
    out->y = -1.0f;
    out->z = -1.0f;
    return out;
}
