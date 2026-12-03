// Function: je_render_005df230
// Address:  0x005df230 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:38:42.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df230
/*
 * Notes:
 * Aurora renderer state handler at 0x5df230 (152 bytes, BioWare_GameLogic? actually Aurora_Renderer_D3D9). Thiscall with 1 stack arg (mode 0/1/2), ret 4. Null-checks m_6c (offset 0x6C, Inner object with field 0x404 and virtual 0x24) and returns early. Mode 0 clears m_304 (byte at 0x304) and publishes this to global g_curA. Mode 1 calls virtual A8 (offset 0xA8, bool in AL); on false sets m_304=1 and accumulates mode into m_6c->f404. Falls through to L22: if m_304==0 publishes this to g_curB, calls Inner virt24(mode) (this=m_6c, virtual at 0x24), clears g_flag. Increments m_308 (offset 0x308). If mode!=2 returns (shared pop edi). If mode==2 and m_304==0 calls virtual AC (0xAC), then clears m_308. Uses push esi/mov esi,ecx prologue, push/pop edi inside null-check region (balanced, no shrink-wrap issue for esi since used before branch), plain ret 4 (1 stack arg). No EBP frame, no GS cookie, no direct imports (only virtuals and globals). Part of D3D9 renderer mode/state machine (0=reset, 1=init with feature test A8, 2=commit with AC), globals track current instance, m_308 counts commits. Edge cases: m_6c null returns immediately (no globals touched, no edi push); mode other than 0/1/2 goes to L22 then returns after m_308++ (since mode!=2); m_304 persistent across calls controls virt24/AC gating.
 */

#include "je_common.h"
struct Outer5df;
struct Inner5df;
static Outer5df* volatile g_curA_5df = 0;
static Outer5df* volatile g_curB_5df = 0;
static int volatile g_flag_5df = 0;
struct Inner5df {
  virtual void idum0() = 0;
  virtual void idum1() = 0;
  virtual void idum2() = 0;
  virtual void idum3() = 0;
  virtual void idum4() = 0;
  virtual void idum5() = 0;
  virtual void idum6() = 0;
  virtual void idum7() = 0;
  virtual void idum8() = 0;
  virtual void virt24(int mode) = 0;
  unsigned char _pad[0x400];
  int f404;
};
struct Outer5df {
  virtual void dum0() = 0;
  virtual void dum1() = 0;
  virtual void dum2() = 0;
  virtual void dum3() = 0;
  virtual void dum4() = 0;
  virtual void dum5() = 0;
  virtual void dum6() = 0;
  virtual void dum7() = 0;
  virtual void dum8() = 0;
  virtual void dum9() = 0;
  virtual void dum10() = 0;
  virtual void dum11() = 0;
  virtual void dum12() = 0;
  virtual void dum13() = 0;
  virtual void dum14() = 0;
  virtual void dum15() = 0;
  virtual void dum16() = 0;
  virtual void dum17() = 0;
  virtual void dum18() = 0;
  virtual void dum19() = 0;
  virtual void dum20() = 0;
  virtual void dum21() = 0;
  virtual void dum22() = 0;
  virtual void dum23() = 0;
  virtual void dum24() = 0;
  virtual void dum25() = 0;
  virtual void dum26() = 0;
  virtual void dum27() = 0;
  virtual void dum28() = 0;
  virtual void dum29() = 0;
  virtual void dum30() = 0;
  virtual void dum31() = 0;
  virtual void dum32() = 0;
  virtual void dum33() = 0;
  virtual void dum34() = 0;
  virtual void dum35() = 0;
  virtual void dum36() = 0;
  virtual void dum37() = 0;
  virtual void dum38() = 0;
  virtual void dum39() = 0;
  virtual void dum40() = 0;
  virtual void dum41() = 0;
  virtual bool virtA8() = 0;
  virtual void virtAC() = 0;
  unsigned char _p1[0x68];
  Inner5df* volatile m_6c;
  unsigned char _p2[0x294];
  unsigned char m_304;
  unsigned char _p3[3];
  int m_308;
  void sub_005df230(int mode);
};
void Outer5df::sub_005df230(int mode)
{
  if (m_6c == 0) return;
  if (mode == 0)
  {
    m_304 = 0;
    g_curA_5df = this;
  }
  else if (mode == 1)
  {
    if (!virtA8())
    {
      m_304 = 1;
      m_6c->f404 += mode;
    }
  }
  if (m_304 != 0) goto L30;
  g_curB_5df = this;
  m_6c->virt24(mode);
  g_flag_5df = 0;
L30:
  m_308++;
  if (mode != 2) return;
  if (m_304 != 0) goto L39;
  virtAC();
L39:
  m_308 = 0;
}
