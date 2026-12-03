// Function: je_game_0048a770
// Address:  0x0048a770 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:48:26.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a770
/*
 * Notes:
 * SaveGame slot loader (je_game_0048a770, 101B, frameless ESP-only, ret 8 with two ignored legacy slot/page ids). Builds a 12-byte zeroed descriptor as float[3]={0,0,0} (likely save-slot position/colour or GUID-like key) on ESP, passes its pointer to IO helper at global+0x9C::Fill; zero return means missing/corrupt slot and maps to -100 (SAVE_E_IO). On success fetches container via global+0xA0::GetMid, reads +0x1C8 subordinate holding a vtable, and invokes virtual slot 4 (vtable+0x10) with the same descriptor, returning 0. MSVC2003 /O2 /Oy codegen: sub esp,0xC, no EBP, imm zero stores after push, thiscall helpers with ECX this. Adjacent +0x9C/+0xA0 fields imply one global IO config struct. Modding hooks: patch Fill to force -100 for corrupt-save UI testing; hook vtable+0x10 to dump/log the 12-byte descriptor for save-format reverse engineering; redirect second global to relocate save root; reuse float-triple layout to craft custom slot descriptors.
 */

#include "je_common.h"
struct VObj { virtual int f0(); virtual int f1(); virtual int f2(); virtual int f3(); virtual int f4(void* p); };
struct Mid { char pad[0x1C8]; VObj* pV; };
struct HelperB { Mid* GetMid(); };
struct HelperA { int Fill(void* p); };
struct Globals { char pad0[0x9C]; HelperA* pA; HelperB* pB; };
extern Globals* g_glob;
int __stdcall Func(int a, int b) {
  HelperA* pa = g_glob->pA;
  float data[3] = {0.0f, 0.0f, 0.0f};
  if (pa->Fill(data) == 0)
    return -100;
  Mid* m = g_glob->pB->GetMid();
  m->pV->f4(data);
  return 0;
}
