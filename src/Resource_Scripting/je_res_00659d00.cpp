// Function: je_res_00659d00
// Address:  0x00659d00 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:25:31.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659d00
/*
 * Notes:
 * Resource_Scripting script-state initializer (je_res_00659d00, 88 bytes, frameless thiscall, ret 4 with ignored int param, returns this in EAX). Behavior: sets pointer at +0x00 to global marker (vtable-like), calls embedded sub-object method at +0x3C (this=esi+0x3C, no args), clears +0x0C flag byte then +0x04/+0x08/+0x10/+0x14/+0x18/+0x1C dwords to zero, runs a 2-iteration loop zeroing int[2] at +0x24 plus short[2] at +0x2C and short[2] at +0x30, then writes -1 to +0x34/+0x38 as invalid-handle sentinels; +0x20 slot deliberately preserved. Inputs: ECX=this, one ignored stack int. Outputs: zeroed state window, -1 sentinels, EAX=this. Invariants: +0x34/+0x38 always -1 after init; loop always exactly 2 iterations. Edge cases: none (no branches except loop). Engine role: prepares NWScript/Aurora script execution context before VM dispatch; zeroed ints are counters/flags, shorts are packed state pairs, -1 marks no current resource. MSVC2003 codegen: xor edx shared zero, dl byte store first, lea ecx/lea eax address setup, edi down-counter with sub/jne, or eax,-1 materialization for chained -1 stores, push esi/push edi prologue with pop edi/mov eax,esi/pop esi epilogue.
 */

#include "je_common.h"
struct ScriptSubObj {
  void Reset();
};
static int g_script_vtable_marker;
struct ScriptState {
  void* vtable_like;
  int field04;
  int field08;
  unsigned char flag0c;
  int field10;
  int field14;
  int field18;
  int field1c;
  int field20_keep;
  int arrInt[2];
  short arrShortA[2];
  short arrShortB[2];
  int field34;
  int field38;
  ScriptSubObj sub3c;
  ScriptState* Init(int unusedParam);
};
ScriptState* ScriptState::Init(int unusedParam) {
  (void)unusedParam;
  vtable_like = (void*)&g_script_vtable_marker;
  sub3c.Reset();
  flag0c = 0;
  field04 = 0;
  field08 = 0;
  field10 = 0;
  field14 = 0;
  field18 = 0;
  field1c = 0;
  for (int i = 0; i < 2; i++) {
    arrInt[i] = 0;
    arrShortA[i] = 0;
    arrShortB[i] = 0;
  }
  field34 = -1;
  field38 = -1;
  return this;
}
