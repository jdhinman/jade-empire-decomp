// Function: je_game_00481bc0
// Address:  0x00481bc0 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:37:20.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481bc0
/*
 * Notes:
 * State-flag dispatcher in BioWare_GameLogic.cpp (144 bytes, VA 0x00481bc0, __stdcall with two stack args, ret 0x8; the stack args are not read by the body). It loads the logic manager global, takes its sub-object pointer at offset +0x9c into ECX as the __thiscall this pointer, then selects an action id by testing four global state flags in priority order: flag3 selects 4, otherwise flag2 selects 3, otherwise flag1 selects 2, otherwise flag0 selects 1, and the default id is 0. It invokes the sub-object method with the selected id and maps a nonzero result to 0 and a zero result to -99, which is the neg/sbb eax,eax/and eax,0x63/add eax,-99 idiom (zero stays zero through neg, nonzero sets CF so sbb yields -1, masked to 99, then -99 gives 0). Codegen notes: the action variable is initialized to 0 before the chain, so xor eax,eax appears right after the this load and the first flag compare reuses that zero register (cmp [flag],eax) while later compares use immediate 0. MSVC 7.1 duplicates the call-and-return tail into each arm of the if/else chain, which is why each block ends with its own ret 0x8 and why act assignments emit mov eax,imm; push eax instead of push imm. In the last arm the je jumps directly onto push eax with eax still holding the initialized 0, which is the key tell that the source is a single assignment chain with one call site rather than four separate return statements.
 */

// BioWare_GameLogic: picks an action id from state flags and runs it on the logic manager's sub-object.

struct CSub {
    int DoThing(int x);
};

struct CLogicMgr {
    char pad000[0x9c];
    CSub* m_pSub;
};

extern CLogicMgr* g_pLogicMgr;

extern int g_flag3;
extern int g_flag2;
extern int g_flag1;
extern int g_flag0;

int __stdcall Sub00481BC0(int a, int b)
{
    CSub* p = g_pLogicMgr->m_pSub;
    int act = 0;
    if (g_flag3 != 0)
        act = 4;
    else if (g_flag2 != 0)
        act = 3;
    else if (g_flag1 != 0)
        act = 2;
    else if (g_flag0 != 0)
        act = 1;
    return p->DoThing(act) ? 0 : -99;
}
