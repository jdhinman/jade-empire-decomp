// Function: je_anim_004a7000
// Address:  0x004a7000 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:23:48.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7000
/*
 * Notes:
 * sub_004a7000 lazily populates a conversion table mapping six animation action names to integer handle slots in the owning object (fields 0x00A0..0x00B4). It is a __thiscall member (this in ECX, one unused stack argument, ret 0x4). Two locals are reused across all calls: an 'int status' slot initialized to -1 that sub_651120 fills in, and an 'int cookie' slot initialized to 0 that sub_651BF0 uses as an out-parameter. Guard 1 checks field 0x94 for a null/disabled subsystem and bails with 0; guard 2 calls sub_651120(&status) and bails with 0 on failure. Then six identical calls to sub_651BF0(&status, name, &cookie, 0) store the returned handle into 0x00A0 (Appearance), 0x00A4 (ActionNone), 0x00A8 (ActionTalk), 0x00AC (ActionScratch), 0x00B0 (ActionBrowse) and 0x00B4 (ActionWalk). Returns 1 on success. Compiler quirk: MSVC 7.1 merges the two guards' return-0 blocks into one cold block and emits 'jne success' only when the guards are written as two separate if-return statements; a single short-circuit '||' expression places the block after the body and flips the branch direction (93.24% vs 100%).
 */

#include "je_common.h"

struct AnimCtx
{
    char pad0[0x94];
    int  f94;
    char pad1[0x8];
    int  fA0;
    int  fA4;
    int  fA8;
    int  fAC;
    int  fB0;
    int  fB4;

    int sub_651120(int* out);
    int sub_651BF0(int* a1, const char* a2, int* a3, int a4);

    int InitConvTable(int unused);
};

int AnimCtx::InitConvTable(int unused)
{
    int v6 = 0;
    int v5 = -1;

    if (f94 == 0)
        return 0;
    if (sub_651120(&v5) == 0)
        return 0;

    fA0 = sub_651BF0(&v5, "Appearance", &v6, 0);
    fA4 = sub_651BF0(&v5, "ActionNone", &v6, 0);
    fA8 = sub_651BF0(&v5, "ActionTalk", &v6, 0);
    fAC = sub_651BF0(&v5, "ActionScratch", &v6, 0);
    fB0 = sub_651BF0(&v5, "ActionBrowse", &v6, 0);
    fB4 = sub_651BF0(&v5, "ActionWalk", &v6, 0);

    return 1;
}
