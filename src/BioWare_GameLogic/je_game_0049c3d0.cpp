// Function: je_game_0049c3d0
// Address:  0x0049c3d0 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:50:30.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c3d0
/*
 * Notes:
 * SaveGame slot 30 get-or-create routine (je_game_0049c3d0, 119B, frameless push ecx/pop ecx, ret 8, two ignored legacy args). Allocates 4-byte DWORD descriptor, zeroes, passes address to global+0x9C::Fill; zero maps to -100. Calls global+0xB4::Get(30); null triggers Create(30,null) to materialise slot, then re-Gets and calls FinalObj::Do(descriptor), returning 0. Constant 30 (0x1E) is save-slot index/page. MSVC2003 /O2 /Oy schedules base load before lea/zero to hide latency. Adjacent +0x9C/+0xB4 imply one global IO config. Modding: hook Fill to force -100 for corrupt-save UI, hook Get/Create to redirect slot 30 or expand range by patching 0x1E, hook Do to dump DWORD descriptor for save-format RE; reuse split-base idiom to match similar SaveGame shims.
 */

#include "je_common.h"
struct FinalObj{int Do(unsigned int v);};
struct HelperB{FinalObj*Get(int n);void Create(int n,void*p);};
struct HelperA{int Fill(void*p);};
struct Globals{char pad0[0x9C];HelperA*pA;char pad1[0x14];HelperB*pB;};
extern Globals*g_glob;
class Mgr{public:int Func(int a,int b);};
int Mgr::Func(int a,int b){
 Globals*g=g_glob;
 unsigned int local=0;
 HelperA*pa=g->pA;
 if(pa->Fill(&local)==0)return -100;
 FinalObj*p1=g_glob->pB->Get(30);
 if(p1==0)g_glob->pB->Create(30,p1);
 FinalObj*p2=g_glob->pB->Get(30);
 p2->Do(local);
 return 0;
}
