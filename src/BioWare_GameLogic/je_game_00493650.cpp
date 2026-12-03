// Function: je_game_00493650
// Address:  0x00493650 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:04:51.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493650
/*
 * Notes:
 * BioWare_GameLogic sub_00493650 is a game-object property setter in Jade Empire. It reads a key and a 16-bit value through a global manager helper (+0x9C: GetFirst key, GetSecond value), returns -100 if either helper reports failure, then resolves the live object through the lookup service at global +0xA0 using the key. It validates the object with two virtual calls (slot +0x18 returning a data pointer, slot +0x28 status must be zero) and writes the value low word at object offset +0x4F2, returning 0 on every path after the helpers succeed including null and validation exits. The value is held in edi across the final GetData call (hence push edi), the frame is frameless 12 bytes with no EBP, and the two stack args are unused callback-signature padding. Modders can hook the +0xA0 lookup or the +0x4F2 field to trace or override this property; -100 is the only error signal and always means helper-stage failure.
 */

#include "je_common.h"
struct Helper { int GetFirst(int* out); int GetSecond(int* out); };
struct LookupSvc { void* Find(int* key); };
struct Result { virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4(); virtual int v5(); virtual void* GetData(); virtual int v7(); virtual int v8(); virtual int v9(); virtual int Check(); char pad[0x4F2 - 4]; uint16_t code; };
struct GlobalBlock { char pad[0x9C]; Helper* helper; LookupSvc* lookup; };
extern GlobalBlock* g_block;
struct Outer { int Func(int a, int b); };
int Outer::Func(int a, int b) {
  (void)a; (void)b;
  int val;
  int key;
  Helper* h = g_block->helper;
  val = 0;
  if (!h->GetFirst(&key)) return -100;
  if (!h->GetSecond(&val)) return -100;
  int keyCopy; keyCopy = key;
  int* pkey = &keyCopy;
  LookupSvc* lk = g_block->lookup;
  Result* r = (Result*)lk->Find(pkey);
  if (!r) return 0;
  void* d = r->GetData();
  if (!d) return 0;
  if (r->Check()) return 0;
  int v = val;
  void* d2 = r->GetData();
  ((Result*)d2)->code = v;
  return 0;
}
