// Function: je_game_00453b50
// Address:  0x00453b50 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:20:15.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453b50
/*
 * Notes:
 * BioWare GameLogic nullable-handle installer at 0x00453b50 (BioWare_GameLogic.cpp, 90 bytes, __thiscall, one stack arg). Purpose: attach an external pointer to this object. Inputs: this in ECX, void* handle on stack; output 1 on success, 0 on empty input or allocation failure. Layout: object needs >=0x2C bytes with void* cell pointer at +0x14, int enable flag at +0x18, int status at +0x28. Behavior: if handle is nonzero, allocates 4 bytes via operator new, publishes pointer at +0x14, sets +0x18=1, stores handle at cell[0], clears +0x28, returns 1; if handle is null or allocation returns null, routes through a global-context logger object (instance pointer at [global+8]) with code 126 and two message globals, clears +0x28, returns 0. ABI: frameless MSVC 2003 /Oy, saves esi/edi, EAX carries new result and boolean return, logger call is callee-cleans thiscall with this in ECX. Callers are two CRT-adjacent thunks. Modding use: safe to hook for tracing handle installs; replacing the logger target or pre-validating handles changes only the null path, while the success path owns a 4-byte heap cell per object that must be freed symmetrically.
 */

#include "je_common.h"
struct Logger { void Report(int code, const char* a, const char* b); };
struct Ctx { int x[2]; Logger* logger; };
extern Ctx* g_ctx_453b50;
struct Holder453b50 {
  int pad0[5];
  void* ptr14;
  int flag18;
  int pad1[3];
  int field28;
  int Set(void* v);
};
int Holder453b50::Set(void* v) {
  if (v) {
    void* p = operator new(4);
    ptr14 = p;
    if (!p) {
      field28 = 0;
      return 0;
    }
    flag18 = 1;
    *(void**)p = v;
    field28 = 0;
    return 1;
  }
  g_ctx_453b50->logger->Report(126, "err1", "err2");
  field28 = 0;
  return 0;
}
