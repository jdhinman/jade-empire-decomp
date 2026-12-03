// Function: je_res_00651030
// Address:  0x00651030 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:27:29.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651030
/*
 * Notes:
 * Resource_Scripting guarded script value lookup (je_res_00651030, 93 bytes, frameless thiscall, one pointer arg, ret 4). Behavior: validates KeyArg pointer, resolves via LookupFirst(key, key+4), checks ResStage1 kind equals 15 (0xF script tag), resolves via LookupSecond(stage, &count) where count reuses dead incoming stack slot at ESP+8, requires unsigned count at least 4, returns ResStage2 value dword; on any failure loads logger from script global +0x08 and calls Report(1517, message, 0) then returns 0. Inputs: ECX=this table, stack KeyArg pointer. Outputs: script data dword or 0 with log. Invariants: kind must be 15, count unsigned >=4, fail always logs line 1517. Edge cases: null key, null stages, wrong tag, short count all share one fail block. Engine role: safe NWScript resource fetch feeding AI and game-logic callers (six known call sites); tag filters script entries, count guards buffer length, logger aids missing-resource diagnosis. MSVC2003 codegen: push esi/mov esi,ecx prologue, test/je null checks, cmp/jne tag, lea out-param to reused slot, test/je plus cmp/jb count check, mov eax,[eax] success load, global double-load plus push 0/msg/1517 Report, xor-zero fail return, pop esi/ret 4 epilogue.
 */

#include "je_common.h"
struct KeyArg {
  int type0;
  int field04;
};
struct ResStage1 {
  int kind;
};
struct ResStage2 {
  int value;
};
struct ScriptLogger {
  void Report(int line, const char* msg, int code);
};
struct ScriptGlobal {
  int head0;
  int head4;
  ScriptLogger* logger;
};
extern ScriptGlobal* g_script_global;
struct ScriptTable {
  ResStage1* LookupFirst(KeyArg* key, int sub);
  ResStage2* LookupSecond(ResStage1* stage, unsigned int* outCount);
  int GetValue(KeyArg* key);
};
int ScriptTable::GetValue(KeyArg* key) {
  ResStage1* stage1;
  ResStage2* stage2;
  unsigned int count;
  if (key != 0
      && (stage1 = LookupFirst(key, key->field04)) != 0
      && stage1->kind == 0xf
      && (stage2 = LookupSecond(stage1, &count)) != 0
      && count >= 4u)
    return stage2->value;
  g_script_global->logger->Report(0x5ed, "script_lookup_failed", 0);
  return 0;
}
