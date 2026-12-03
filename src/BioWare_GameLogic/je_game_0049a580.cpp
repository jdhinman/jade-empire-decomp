// Function: je_game_0049a580
// Address:  0x0049a580 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:15:25.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a580
/*
 * Notes:
 * BioWare_GameLogic gate (sub_0049a580, 151B, __stdcall 2 unused stack args, ret 0x8). Purpose: validate two-stage object resolution then map getCode result to 0/-99, -100 on first-stage failure. Inputs: two ignored stack args (callback signature); uses globals via base pointer +0x9c (ObjA) and +0xa0 (ObjB) and int global for fallback arg. Flow: ObjA::getFirst(&low) must be non-zero else return -100; copy low->high; ObjB::getPtr(&high) gives VObj* else fallback to global; require VObj* and VObj::v15 (vtable +0x3c, 15th method) non-zero else fallback; call v15 again, add 0x47c to get q; if &high != q arg=*q else arg=high; call ObjA::getCode(arg); return (result?0:-99) via neg/sbb/and 0x63/add -99 branchless. Edge cases: first call zero -> -100 without second call; null VObj or zero v15 -> global arg path; q==&high selects stack value else dereferences q (must be readable). Engine role: typical Aurora/Odyssey validation thunk gating later logic on content pipeline objects; frameless (/Oy) with 8-byte locals, EDI holds ObjA, ESI holds VObj across virtual calls.
 */

#include "je_common.h"
struct VObj {
  virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3();
  virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7();
  virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11();
  virtual int v12(); virtual int v13(); virtual int v14(); virtual int v15();
};
struct ObjA {
  int getFirst(int* out);
  int getCode(int g);
};
struct ObjB {
  VObj* getPtr(int* out);
};
struct Glob {
  char pad[0x9c];
  ObjA* pA;
  ObjB* pB;
};
extern Glob* g_pG;
extern int g_val;
int __stdcall sub_0049a580(int a1, int a2) {
  int bufs[2];
  ObjA* pA = g_pG->pA;
  if (!pA->getFirst(&bufs[0]))
    return -100;
  bufs[1] = bufs[0];
  ObjB* pB = g_pG->pB;
  VObj* pV = pB->getPtr(&bufs[1]);
  int arg;
  if (pV && pV->v15()) {
    int* q = (int*)((char*)pV->v15() + 0x47c);
    if ((int*)&bufs[1] != q)
      arg = *q;
    else
      arg = bufs[1];
  } else {
    arg = g_val;
  }
  int r = pA->getCode(arg);
  return r ? 0 : -99;
}
