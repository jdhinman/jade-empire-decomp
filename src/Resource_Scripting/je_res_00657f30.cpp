// Function: je_res_00657f30
// Address:  0x00657f30 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:26:33.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657f30
/*
 * Notes:
 * Resource_Scripting bank initializer (je_res_00657f30, 94 bytes, frameless void Init, this in ECX, plain ret). Behavior: zeroes +0x2C/+0x30, calls sub-object Set at +0x20 with literal, zeroes middle window in exact order +0x34/+0x48/+0x38/+0x44/+0x3C/+0x40, calls Set at +0x64 and +0x70 with literals, zeroes tail +0x50/+0x54/+0x58/+0x5C/+0x60, writes -1 to +0x7C; preserves +0x00-0x1F header and +0x4C slot. Inputs: ECX=this. Outputs: three named sub-resources initialized, 13 ints zeroed, sentinel -1. Invariants: +0x7C always -1, +0x4C untouched. Edge cases: none straight-line. Engine role: builds NWScript resource name bank for Aurora VM; literals are resource keys, zeroed ints are usage counters/flags, -1 is empty marker. MSVC2003 codegen: push esi/mov esi,ecx/push edi/xor edi prologue, push-literal hoisting before lea ECX, shared edi zero for all dword stores, source-order preservation for scrambled middles, pop edi/mov -1/pop esi/ret epilogue.
 */

#include "je_common.h"
struct ScriptSubObj {
  int data0;
  int data1;
  int data2;
  void Set(const char* s);
};
struct ScriptBank {
  int pad00[8];
  ScriptSubObj sub20;
  int f2c;
  int f30;
  int f34;
  int f38;
  int f3c;
  int f40;
  int f44;
  int f48;
  int keep4c;
  int f50;
  int f54;
  int f58;
  int f5c;
  int f60;
  ScriptSubObj sub64;
  ScriptSubObj sub70;
  int final7c;
  void Init();
};
void ScriptBank::Init() {
  f2c = 0;
  f30 = 0;
  sub20.Set("script_a");
  f34 = 0;
  f48 = 0;
  f38 = 0;
  f44 = 0;
  f3c = 0;
  f40 = 0;
  sub64.Set("script_b");
  sub70.Set("script_c");
  f50 = 0;
  f54 = 0;
  f58 = 0;
  f5c = 0;
  f60 = 0;
  final7c = -1;
}
