// Function: je_game_004859c0
// Address:  0x004859c0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:29:18.826Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004859c0
/*
 * Notes:
 * BioWare_GameLogic sub_004859c0 is a game-object float setter in Jade Empire. It reads a key through global manager helper at plus-0x9C with GetFirst, returns minus-100 on failure, copies the key to a block-scope local and resolves the live object through lookup service at plus-0xA0. Null object returns zero path. It validates with two plus-0x18 virtual GetData calls, converts float field at plus-0x488 with inline x87 truncation sequence, holds zero default in edi, then calls helper Check with the int and returns zero on nonzero or minus-99 on zero via branchless neg-sbb-and-add. Function-scope key plus block-scope copy forces the observed mixed stack-slot reuse with fresh int temp. Frameless stdcall with 12-byte frame and no EBP. Modders can hook the plus-0xA0 lookup or plus-0x488 float field; minus-100 means helper-stage failure and minus-99 means final check failure.
 */

#include "je_common.h"
struct Helper { int GetFirst(int* out); int Check(int v); };
struct LookupSvc { void* Find(int* key); };
struct Data { char pad[0x488]; float f; };
struct Result { virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4(); virtual int v5(); virtual void* GetData(); };
struct GlobalBlock { char pad[0x9C]; Helper* helper; LookupSvc* lookup; };
extern GlobalBlock* g_block;
int __stdcall Func(int a, int b) {
  (void)a; (void)b;
  int v = 0;
  Helper* h = g_block->helper;
  int key;
  if (!h->GetFirst(&key)) return -100;
  Result* r;
  {
    int keyCopy; keyCopy = key;
    int* pkey = &keyCopy;
    LookupSvc* lk = g_block->lookup;
    r = (Result*)lk->Find(pkey);
  }
  if (r) {
    void* d = r->GetData();
    if (d) {
      void* d2 = r->GetData();
      v = (int)((Data*)d2)->f;
    } else {
      v = 0;
    }
  }
  int t = h->Check(v);
  return t ? 0 : -99;
}
