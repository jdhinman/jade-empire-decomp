// Function: je_ai_00567a00
// Address:  0x00567a00 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T15:55:08.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00567a00
/*
 * Notes:
 * Panel-close gate in AI_Pathing_WalkMesh (sub_00567a00, 39 bytes, __stdcall two stack args, ret 8). The second argument is a small selection token: the compiled guard sequence is cmp -1/jl, cmp 1/jg, test/jle, i.e. three explicit early-return rejections (v < -1, v > 1, v <= 0) exactly as reconstructed. In the shipped code path the third test is statically dead after the first two branches (only v == 1 can fall through) and survives as an emitted-but-never-taken pair; keeping all three source conditions is load-bearing for byte match because dropping the third removes test/jle and shifting phrasing to v < 0 emits jl instead of jle (91.67%). On the accepted path the routine reloads the HUD globals singleton from a static global pointer, reads the panel-manager interface at offset +0xb4, and tail-invokes the closePanel idiom je_crt_005613a0 with constant panel id 100 (0x64) as thiscall — the same interface documented for the HudRoot family in je_ai_00567700 where je_crt_005613a0 closes panel 0x5d. The first argument is never read. Codegen notes (MSVC .NET 2003 /O2): signed compares fold literally (v < -1 keeps jl; v > 1 keeps cmp/jg); an unsigned spelling (unsigned)v > 0x7ffffffe emits cmp-imm/ja and breaks the middle pair; the manager must be reached as g_pGlobals->pRoot (mov eax,ds:g then mov ecx,[eax+0xb4]) — a pointer-to-pointer chain adds a deref layer and a direct ds load loses the two-step form.
 */

struct HudRoot
{
    uint8_t pad[0xb4];
    int closePanel(uint32_t id);
};
struct HudGlobals
{
    uint8_t pad[0xb4];
    HudRoot* pRoot;
};
extern HudGlobals* g_pGlobals;
void __stdcall sub_00567a00(int a0, int a1)
{
    if (a1 < -1)
        return;
    if (a1 > 1)
        return;
    if (a1 <= 0)
        return;
    g_pGlobals->pRoot->closePanel(100);
}
