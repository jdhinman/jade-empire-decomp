// Function: je_game_0048e3b0
// Address:  0x0048e3b0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:52:59.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e3b0
/*
 * Notes:
 * SaveGame dual-fill processor (je_game_0048e3b0, 105B, stdcall ret 8, sub esp,8 + push esi frame). Holds +0x9C helper in ESI; first Fill targets high DWORD slot then second Fill targets low slot (declaration order trick), either zero returns -100. Gets slot via +0xA0::Get(); null returns 0, else calls Fin(high,low) with two DWORD descriptors and returns 0. Frame is 2 DWORDs in 8 bytes plus saved ESI. MSVC2003 /O2 /Oy frameless. Adjacent +0x9C/+0xA0 imply one global IO config. Modding: hook Fills to force -100 corrupt paths, hook Get to force null-skip vs Fin path, hook Fin to dump both DWORDs for save-format RE; declaration-order swap is key to matching similar dual-buffer shims.
 */

#include "je_common.h"
struct ObjF { int Fin(unsigned int a, unsigned int b); };
struct HelperB { ObjF* Get(); };
struct HelperA { int Fill(void* p); };
struct Globals { char pad0[0x9C]; HelperA* pA; HelperB* pB; };
extern Globals* g_glob;
int __stdcall Func(int a, int b) {
  HelperA* pa = g_glob->pA;
  unsigned int buf2; unsigned int buf1;
  if (pa->Fill(&buf1) == 0) return -100;
  if (pa->Fill(&buf2) == 0) return -100;
  ObjF* o = g_glob->pB->Get();
  if (o == 0) return 0;
  o->Fin(buf1, buf2);
  return 0;
}
