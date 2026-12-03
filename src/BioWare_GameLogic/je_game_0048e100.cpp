// Function: je_game_0048e100
// Address:  0x0048e100 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:52:20.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e100
/*
 * Notes:
 * SaveGame slot processor with fallback -1 (je_game_0048e100, 103B, stdcall ret 8, push ecx/esi/edi frame). Holds IO helper at global+0x9C in EDI and int arg -1 in ESI (or esi,-1). Fill(&local) zero returns -100. Gets slot via global+0xA0::Get(); non-null calls Do(local) to overwrite arg, null preserves -1. Invokes +0x9C::Final(arg); result zero maps to -99, nonzero to 0 through neg/sbb/and 99/add -99 idiom (classic MSVC bool-to-error conversion). Returns -100 early, -99/0 late. MSVC2003 /O2 /Oy frameless. Adjacent +0x9C/+0xA0 imply one global IO config. Modding: hook Fill to force -100 corrupt path, hook Get to choose -1 fallback vs Do path, hook Final to flip -99/0 semantics, dump DWORD local for save-format RE; reuse EDI/ESI hold pattern for similar fallback shims.
 */

#include "je_common.h"
struct MidObj { int Do(unsigned int v); };
struct HelperB { MidObj* Get(); };
struct HelperA { int Fill(void* p); int Final(int v); };
struct Globals { char pad0[0x9C]; HelperA* pA; HelperB* pB; };
extern Globals* g_glob;
int __stdcall Func(int a, int b) {
  HelperA* pa = g_glob->pA;
  unsigned int local;
  int extra = -1;
  if (pa->Fill(&local) == 0) return -100;
  MidObj* o = g_glob->pB->Get();
  if (o != 0)
    extra = o->Do(local);
  int r = pa->Final(extra);
  if (r == 0) return -99;
  return 0;
}
