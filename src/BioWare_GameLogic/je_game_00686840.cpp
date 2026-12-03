// Function: je_game_00686840
// Address:  0x00686840 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:22:37.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686840
/*
 * Notes:
 * je_game_00686840 (BioWare_GameLogic.cpp, 144B, __thiscall with 1 stack arg, returns bool) is a gatekeeper for an optional side-effect chain. It fetches per-object data through the vtable slot 43 GetData into a reused 12-byte stack buffer, then evaluates a noinline bool CheckArg on the caller's argument (result kept in BL). If that verdict is false it returns immediately; otherwise, when the +0xEC sub-object exists, it validates two string-keyed Check calls on the +0x38 sub-struct. Only when both succeed does it run Query(&buf,0) reusing the same stack buffer and feed the result into a global singleton dereferenced plus 0x448 (GSub::Consume). All failure paths skip the tail but still return the initial CheckArg verdict via the shared mov al,bl epilogue, which is why the binary has four je to a single pop esi/mov al,bl exit and no xor al,al. MSVC 2003 /O2 /Oy keeps this in ESI, bool in BL/EBX, temporaries in EAX, and the late global in EDI with push edi placed after the string checks. Reproduced with 44 virtuals for slot 0xAC, literal strings for push addr, and single-return nesting.
 */

#include "je_common.h"
struct Obj10 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void GetData(void* out); };
struct Sub38 { int Query(void* out, int z); int Check(const char* s); };
struct ObjEC { char pad[0x38]; Sub38 sub; };
struct GSub { int Consume(int v); };
extern int g_Ptr;
struct MyClass {
  void* _p[4];
  Obj10* p10;
  char _f1[0xD8];
  ObjEC* pEC;
  __declspec(noinline) bool CheckArg(int a);
  bool DoWork(int arg);
};
bool MyClass::CheckArg(int a) { volatile int x = a; x += 1; x -= 1; return x != 0; }
bool MyClass::DoWork(int arg) {
  int buf[3];
  p10->GetData(&buf[0]);
  bool ok = CheckArg(arg);
  if (ok) {
    if (pEC) {
      if (pEC->sub.Check("S1")) {
        if (pEC->sub.Check("S2_LONGER_STRING")) {
          GSub* gs = (GSub*)(*(int*)&g_Ptr + 0x448);
          int r = pEC->sub.Query(&buf[0], 0);
          gs->Consume(r);
        }
      }
    }
  }
  return ok;
}
