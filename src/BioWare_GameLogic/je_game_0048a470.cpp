// Function: je_game_0048a470
// Address:  0x0048a470 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:34.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a470
/*
 * Notes:
 * Purpose: Transition/state callback handler (je_game_0048a470, BioWare_GameLogic.cpp) that snapshots the active actor's current position and orientation into its saved-transform fields, flags the snapshot as valid, and queues a world/AI transition with mode 3 and a static string identifier before returning 0.
 * 
 * Struct Offsets & Callees:
 * - Global GameApp pointer (g_gameApp): offset +0xa0 holds GameWorld* m_world (accessed via inline GameApp::GetWorld()).
 * - GameWorld::GetActiveActor (je_game_00424700, __thiscall, 0 stack args) returns GameActor*.
 * - GameActor layout: +0x44 Vector3 m_position (12 B), +0x50 Vector3 m_orientation (12 B), +0x11c4 int32_t m_hasSavedTransform (set to 1), +0x11c8 Vector3 m_savedPosition (12 B), +0x11d4 Vector3 m_savedOrientation (12 B).
 * - SavedPathString (12-byte local RAII object at [esp+0x4]): constructed via je_crt_006534b0(__thiscall, const char*), passed by const reference to GameWorld::QueueTransition (je_ai_00427720, __thiscall, 2 stack args: const SavedPathString&, int32_t mode=3), and destroyed via je_render_005a1a50(__thiscall, 0 stack args).
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope):
 * - Non-static member function (__thiscall) taking two unused 32-bit stack arguments (ret 0x8) and returning int32_t 0 (xor eax, eax).
 * - Because SavedPathString is 12 bytes with an external non-trivial destructor and QueueTransition may throw under /EHsc, MSVC emits a 12-byte local frame (sub esp, 0xc) with fs:0 SEH unwinding (state 0 active across QueueTransition, reset to -1 before ~SavedPathString).
 * - Placing m_hasSavedTransform = 1 between the two 12-byte Vector3 struct copies allows MSVC to fold the destination address via add eax, 0x11d4 once the actor base pointer is no longer needed.
 * - Accessing m_world through the inline GameApp::GetWorld() helper keeps the second global reload in eax and allocates edx for the stack address of label rather than coalescing g_gameApp into ecx.
 * 
 * Edge Cases & Modding Notes:
 * - Neither g_gameApp, m_world, nor the returned GameActor* is null-checked; invoking this handler without an initialized world or active actor will dereference null.
 * - The this pointer and both stack arguments are ignored; hooks replacing this handler should preserve callee stack cleanup (ret 0x8) and return 0.
 */

#include "je_common.h"

struct SavedPathString {
    const char* m_data;
    uint32_t m_length;
    uint32_t m_capacity;

    SavedPathString(const char* text);
    ~SavedPathString();
};

struct GameActor {
    uint8_t m_pad0[0x44];
    Vector3 m_position;
    Vector3 m_orientation;
    uint8_t m_pad1[0x11c4 - 0x5c];
    int32_t m_hasSavedTransform;
    Vector3 m_savedPosition;
    Vector3 m_savedOrientation;
};

struct GameWorld {
    GameActor* GetActiveActor();
    int32_t QueueTransition(const SavedPathString& label, int32_t mode);
};

struct GameApp {
    uint8_t m_pad0[0xa0];
    GameWorld* m_world;
    GameWorld* GetWorld() { return m_world; }
};

extern GameApp* g_gameApp;

struct TransitionHandler {
    int32_t sub_0048a470(int32_t arg0, int32_t arg1);
};

int32_t TransitionHandler::sub_0048a470(int32_t arg0, int32_t arg1) {
    GameActor* actor = g_gameApp->GetWorld()->GetActiveActor();
    actor->m_savedPosition = actor->m_position;
    actor->m_hasSavedTransform = 1;
    actor->m_savedOrientation = actor->m_orientation;
    SavedPathString label("default");
    g_gameApp->GetWorld()->QueueTransition(label, 3);
    return 0;
}
