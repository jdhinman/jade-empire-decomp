// Function: je_game_0048eac0
// Address:  0x0048eac0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:12:52.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048eac0
/*
 * Notes:
 * Purpose: BioWare GameLogic object resolver with two-tier error codes. Allocates 12-byte uninitialized stack array t[3] (sub esp,0xc, no EBP) and keeps SubSys pointer in EDI (from global+0x9c) plus boolean flag in ESI (xor-zeroed) across calls. Calls SubSys::InitA(&t[0]); nonzero required else return -100 via shared fail block. Calls SubSys::InitB(&t[2]); zero result jumps back to same -100 block. Copies t[1]=t[0], loads Link from global+0xa0, calls Builder::Build(&t[1]) with Link as this; null result skips virtual chain and falls into Finish with flag still 0. On success invokes virtual slot 30 (offset 0x78) as tgt->DoIt(t[2],0) reusing the slot InitB filled, feeds its Mid* result into Mid::Go(), booleanizes (q!=0) via neg/sbb/neg into ESI, then calls SubSys::Finish(flag). Finish nonzero yields return 0 else -99 via neg/sbb/and-0x63/add--99 idiom. Calling convention is thiscall method with 2 ignored stack args (ret 8). No CRT TU, ESP-relative locals, ESI/EDI saved. Matches original BioWare fallback-chain codegen including P4 mov+push patterns and shared -100 epilogue.
 */

#include "je_common.h"
struct Mid {
  int Go();
};
struct ITarget {
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29();
  virtual Mid* DoIt(int a, int b);
};
struct Sub {
  int InitA(int* p);
  int InitB(int* p);
  int Finish(int f);
};
struct Link {
  int m_pad;
};
struct GAll {
  int m_pad[39];
  Sub* m_sub;
  Link* m_link;
};
extern GAll* g_all;
struct Builder {
  ITarget* Build(int* p);
};
struct MyCls {
  int Method(int a, int b);
};
int MyCls::Method(int a, int b) {
  int t[3];
  int flag = 0;
  Sub* s = g_all->m_sub;
  if (!s->InitA(t))
    return -100;
  if (!s->InitB(&t[2]))
    return -100;
  t[1] = t[0];
  Link* m = g_all->m_link;
  ITarget* tgt = ((Builder*)m)->Build(&t[1]);
  if (tgt) {
    Mid* mm = tgt->DoIt(t[2], 0);
    int q = mm->Go();
    flag = (q != 0);
  }
  if (s->Finish(flag))
    return 0;
  return -99;
}
