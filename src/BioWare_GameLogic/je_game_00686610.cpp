// Function: je_game_00686610
// Address:  0x00686610 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:26:29.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686610
/*
 * Notes:
 * Jade Empire BioWare_GameLogic 0x00686610 validates handle != -1 (returns 0 otherwise), chains HelperA using fields +0x50/+0xD0 with args a2/a3, feeds result with a1 into global HelperB, then branches on a2: 0 and 1 both spawn same visual effect via Fx interface at +0x10 slot 0x18 (name pointer, 1.0f,1,0,-1.0f,0), default skips spawn, returns HelperB result preserved in EDI across Spawn calls. MSVC2003 /Oy no EBP, 3 stack args ret 0xC, sub eax,0/sub eax,1 switch lowering, shared epilogues. Modders: hook HelperA/HelperB to change spawn gating, or Spawn args to retune effect scale.
 */

#include "je_common.h"
struct FxIface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Spawn(void* a, float b, int c, int d, float e, int f);
};
struct Owner {
    char _pad0[16];
    FxIface* pFx;
    char _pad14[60];
    int f50;
    char _pad54[124];
    int fD0;
    int HelperA(int a1, int a2, int a3, int a4);
    int DoWork(int a1, int a2, int a3);
};
struct Glob {
    int HelperB(int a1, int a2);
};
extern Glob* g_pGlob;
extern char g_name[];
int Owner::DoWork(int a1, int a2, int a3) {
    int r2 = 0;
    if (a1 != -1) {
        int r1 = HelperA(a2, a3, f50, fD0);
        r2 = g_pGlob->HelperB(a1, r1);
        switch (a2) {
        case 0:
            pFx->Spawn((void*)g_name, 1.0f, 1, 0, -1.0f, 0);
            break;
        case 1:
            pFx->Spawn((void*)g_name, 1.0f, 1, 0, -1.0f, 0);
            break;
        default:
            break;
        }
    }
    return r2;
}
