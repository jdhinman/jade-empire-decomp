// Function: je_ui_00437900
// Address:  0x00437900 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:25:33.524Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437900
/*
 * Notes:
 * UI_GUI_Menus orchestrator at 0x00437900, 94 bytes, void frameless __thiscall with zero stack args and single ESI save. Clears DWORD at [P+0x5B8] where P=[ESI+0x04] (reset flag on entry). Loads holder Q=[P+0x358] into locals and calls inner method at Q+0x14 with arg 2 (je_crt_00435cc0, int sentinel); on -1 retries same method with arg 13 (0x0D), returning early via pop/ret on double -1 (cmp EAX,-1 / jne success / je return shape). Success path calls Q.Bar(0,0) (two-zero method) then P.Baz(1) (single-one method) before pop/return. Local holder-pointer temporaries in source explain target MOV EAX,[REG+0x358] + LEA ECX,[EAX+0x14] inner-this computation (vs chained-access MOV+ADD). No floats, no EDI, pure -1-sentinel retry logic. Neighbor callers (six cross-refs) suggest shared UI reset/commit helper. Modders: +0x5B8 cleared each entry; args 2/13 select inner variants; forcing Foo nonzero/-1 controls fallback; Bar(0,0)+Baz(1) pair is the commit to trace for UI state changes; +0x358 null would fault (no gate here).
 */

#include "je_common.h"

class CQInner {
public:
  int Foo(int v);
};

class CQHolder {
public:
  char _p0[0x14];
  CQInner m_inner;
  void Bar(int a, int b);
};

class CPOuter {
public:
  char _p0[0x358];
  CQHolder* m_pQ;
  char _p1[0x5b8 - 0x358 - 4];
  int m_flag5b8;
  void Baz(int v);
};

class CUIThisC {
public:
  char _p0[0x4];
  CPOuter* m_p;
  void Target();
};

void CUIThisC::Target() {
  m_p->m_flag5b8 = 0;
  CQHolder* pQ = m_p->m_pQ;
  int r1 = pQ->m_inner.Foo(2);
  if (r1 == -1) {
    CQHolder* pQ2 = m_p->m_pQ;
    int r2 = pQ2->m_inner.Foo(13);
    if (r2 == -1)
      return;
  }
  CQHolder* pQ3 = m_p->m_pQ;
  pQ3->Bar(0, 0);
  m_p->Baz(1);
}
