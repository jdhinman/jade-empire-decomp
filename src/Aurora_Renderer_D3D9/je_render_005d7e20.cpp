// Function: je_render_005d7e20
// Address:  0x005d7e20 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:21:34.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7e20
/*
 * Notes:
 * Subsystem: Direct3D 9 Renderer Initialization / Hook Table Setup (`CDx9Renderer`).
 * 
 * Role: `CDx9Renderer::CDx9Renderer()` (`__thiscall` constructor, 0 stack parameters, returns `this`) registers 13 DirectX 9 rendering callback function pointers into their global dispatch slots, initializes the base render stage with `(0, 0)`, and initializes the render memory pool using `g_nRenderPoolSize`.
 * 
 * Parameters & Key Global Slots:
 * - `this` (`ecx`, preserved in `esi`, returned in `eax`): Newly constructed `CDx9Renderer` object.
 * - Global hook table slots initialized in order: `0x75ed3c..0x75ed50` (6 slots), `0x79e85c..0x79e860` (2 slots), `0x75d070`, `0x76ec60`, and `0x75d074..0x75d07c` (3 slots), each bound to a distinct `0x5d6xxx`/`0x5d7xxx` implementation function.
 * - `g_nRenderPoolSize` (`0x75eccc`, default `0x4000000` = 64 MB).
 * 
 * Algorithm & Side Effects:
 * 1. Assigns all 13 global render callback function pointers sequentially.
 * 2. Calls `InitRenderStage(0, 0)` (`0x5a07e0`, `__cdecl`) and `InitRenderPool(g_nRenderPoolSize)` (`0x59bd40`, `__cdecl`).
 * 3. Returns `this` in `eax`.
 * 
 * Compiler Codegen Notes:
 * Branchless straight-line codegen: MSVC 7.1 `/O2` hoists the constant `push 0; push 0` arguments for `InitRenderStage(0, 0)` above the 13 global pointer stores and merges stack cleanup for both `__cdecl` calls into a single `add esp, 0xc`.
 */

typedef void (*RenderHookFn)();

extern RenderHookFn g_pfnRenderHook0;
extern RenderHookFn g_pfnRenderHook1;
extern RenderHookFn g_pfnRenderHook2;
extern RenderHookFn g_pfnRenderHook3;
extern RenderHookFn g_pfnRenderHook4;
extern RenderHookFn g_pfnRenderHook5;
extern RenderHookFn g_pfnRenderHook6;
extern RenderHookFn g_pfnRenderHook7;
extern RenderHookFn g_pfnRenderHook8;
extern RenderHookFn g_pfnRenderHook9;
extern RenderHookFn g_pfnRenderHook10;
extern RenderHookFn g_pfnRenderHook11;
extern RenderHookFn g_pfnRenderHook12;

extern void RenderHookImpl0();
extern void RenderHookImpl1();
extern void RenderHookImpl2();
extern void RenderHookImpl3();
extern void RenderHookImpl4();
extern void RenderHookImpl5();
extern void RenderHookImpl6();
extern void RenderHookImpl7();
extern void RenderHookImpl8();
extern void RenderHookImpl9();
extern void RenderHookImpl10();
extern void RenderHookImpl11();
extern void RenderHookImpl12();

extern int g_nRenderPoolSize;
extern void InitRenderStage(int nParam0, int nParam1);
extern void InitRenderPool(int nPoolSize);

class CDx9Renderer {
public:
    CDx9Renderer();
};

CDx9Renderer::CDx9Renderer() {
    g_pfnRenderHook0 = RenderHookImpl0;
    g_pfnRenderHook1 = RenderHookImpl1;
    g_pfnRenderHook2 = RenderHookImpl2;
    g_pfnRenderHook3 = RenderHookImpl3;
    g_pfnRenderHook4 = RenderHookImpl4;
    g_pfnRenderHook5 = RenderHookImpl5;
    g_pfnRenderHook6 = RenderHookImpl6;
    g_pfnRenderHook7 = RenderHookImpl7;
    g_pfnRenderHook8 = RenderHookImpl8;
    g_pfnRenderHook9 = RenderHookImpl9;
    g_pfnRenderHook10 = RenderHookImpl10;
    g_pfnRenderHook11 = RenderHookImpl11;
    g_pfnRenderHook12 = RenderHookImpl12;

    InitRenderStage(0, 0);
    InitRenderPool(g_nRenderPoolSize);
}
