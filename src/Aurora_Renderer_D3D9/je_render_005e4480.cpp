// Function: je_render_005e4480
// Address:  0x005e4480 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:24:31.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4480
/*
 * Notes:
 * Purpose: creates the global Aurora render manager. Called from je_render_0059cb10 and je_render_005e4680 (renderer startup paths). Steps: mark renderer as starting (global byte = 1), allocate and construct a 0x30c-byte RenderManager in mode 1, publish it in a global, register a default resource by name through the manager's embedded registry (virtual slot 10 at vtbl+0x28, object at manager+0x29c), keep the returned handle in a global, then mark the renderer ready (global dword = 1). Edge case: there is no null check between allocation and the registry call, so an allocation failure dereferences a bad pointer (0x29c); mods that replace the allocator must never return null here. Ordering: the singleton is published before RegisterByName runs, so code reached through that virtual call can already see g_renderManager, but g_rendererReady is still 0. Names RegisterByName and the global names are inferred from the call shape (string in, handle out) and should be confirmed against callers.
 */

#include "je_common.h"

struct RenderResourceRegistry {
    virtual void Destroy();
    virtual void Reserved04();
    virtual void Reserved08();
    virtual void Reserved0c();
    virtual void Reserved10();
    virtual void Reserved14();
    virtual void Reserved18();
    virtual void Reserved1c();
    virtual void Reserved20();
    virtual void Reserved24();
    virtual uint32_t RegisterByName(const char* name);
};

struct RenderManager {
    uint32_t m_fields000[0xa7];
    RenderResourceRegistry m_registry;
    uint32_t m_fields2a0[0x1b];

    RenderManager(int32_t mode);
};

extern uint8_t g_rendererStarting;
extern RenderManager* g_renderManager;
extern uint32_t g_defaultResourceHandle;
extern uint32_t g_rendererReady;
extern char g_defaultResourceName[];

void __cdecl sub_005e4480()
{
    g_rendererStarting = 1;
    RenderManager* manager = new RenderManager(1);
    g_renderManager = manager;
    g_defaultResourceHandle = manager->m_registry.RegisterByName(g_defaultResourceName);
    g_rendererReady = 1;
}
