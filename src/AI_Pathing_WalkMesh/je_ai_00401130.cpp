// Function: je_ai_00401130
// Address:  0x00401130 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:00.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401130
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp __thiscall method (VA 0x00401130, 82 bytes, ret 0x4) taking `this` in ECX (preserved in ESI) and one 4-byte stack argument (`pos`). It allocates an 8-byte stack frame (`sub esp, 0x8`) for two 32-bit local variables (`w` at `[esp+0x8]` and `h` at `[esp+0x4]`), loads the subsystem pointer at `[g_pApp+0xd0]`, and invokes `je_render_004a5b40(&w, &h)`. It then reloads `[g_pApp+0xd0]` and calls `je_render_004a58f0(0, pos, w, h, &this->field_64, &this->field_68)` to populate two 32-bit fields at struct offsets `+0x64` and `+0x68`. Codegen note: declaring `w` before `h` yields `[esp+0x8]` and `[esp+0x4]`, matching both the push order and the `add esi, 0x64` dead-register optimization on `this`. Edge cases: `g_pApp` and `[g_pApp+0xd0]` are dereferenced without null checks, and `w`/`h` rely on `je_render_004a5b40` initializing both out-parameters.
 */

#include "je_common.h"

struct RenderDevice {
    void GetViewportSize(int32_t *outW, int32_t *outH);
    void ProjectPoint(int32_t flags, void *pos, int32_t w, int32_t h, float *outX, float *outY);
};

struct AppGlobal {
    uint8_t pad[0xd0];
    RenderDevice *m_pRender;
};

extern AppGlobal *g_pApp;

struct WalkMesh {
    uint8_t pad[0x64];
    float m_fScreenX;
    float m_fScreenY;

    void sub_00401130(void *pos);
};

void WalkMesh::sub_00401130(void *pos) {
    int32_t w;
    int32_t h;
    g_pApp->m_pRender->GetViewportSize(&w, &h);
    g_pApp->m_pRender->ProjectPoint(0, pos, w, h, &m_fScreenX, &m_fScreenY);
}
