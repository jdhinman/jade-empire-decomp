// Function: je_game_0047f230
// Address:  0x0047f230 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:51:43.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f230
/*
 * Notes:
 * SaveGame two-buffer validator (je_game_0047f230, 116B, stdcall ret 8, frameless plus push esi). Holds IO helper at global+0x9C in ESI; M1 fills buf1 and M2 fills buf2, either zero returns -100. Copies buf1 to temp and calls global+0xA0::M3(&temp); null result returns 0, else writes result+0x7AC = (buf2==0) using sete (empty-slot marker) and returns 0. Frame is 3 DWORDs (buf1/tmp/buf2) in 12 bytes plus saved ESI. MSVC2003 /O2 /Oy schedules base load before allocation to hide latency. Adjacent +0x9C/+0xA0 imply one global IO config. Modding: hook M1/M2 to force -100 for corrupt-save UI testing, hook M3 to redirect save root or dump temp descriptor, watch +0x7AC flag for empty vs occupied slot logic; reuse ESI-hold idiom for similar two-call SaveGame shims.
 */

#include "je_common.h"
struct Obj3 { char pad[0x7AC]; int flag; };
struct HelperB { Obj3* M3(void* p); };
struct HelperA { int M1(void* p); int M2(void* p); };
struct Globals { char pad0[0x9C]; HelperA* pA; HelperB* pB; };
extern Globals* g_glob;
int __stdcall Func(int a, int b) {
  HelperA* pa = g_glob->pA;
  unsigned int buf1; unsigned int buf2;
  if (pa->M1(&buf1) == 0) return -100;
  if (pa->M2(&buf2) == 0) return -100;
  HelperB* pb = g_glob->pB;
  unsigned int tmp = buf1;
  Obj3* o = pb->M3(&tmp);
  if (o == 0) return 0;
  o->flag = (buf2 == 0);
  return 0;
}
