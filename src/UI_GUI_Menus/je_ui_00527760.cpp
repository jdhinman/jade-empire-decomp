// Function: je_ui_00527760
// Address:  0x00527760 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:24:45.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527760
/*
 * Notes:
 * UI_GUI_Menus void forwarder at 0x00527760, 93 bytes, __thiscall with one int stack arg (ret 0x4). Prologue mov EAX,[ESP+4]/push ESI/push EAX/push ESI/lea ECX,[ESI+0x14] forwards parent this plus int arg into embedded helper at +0x14 via Setup(this, arg), e.g. Init/Attach pattern. NULL-gates object pointer at +0x58; null pops ESI and returns. Flag byte at +0x8C bit 0x40 selects float payload: clear uses float at +0x88, set loads shared zero global via mov EDX,ds:zero (extern float, value 0.0f) into stack temp at [ESP+8]. Both paths flow into x87 gate fld [ESP+8]/fcomp ds:0.0f/fnstsw/test AH 0x41/jne requiring selected float strictly greater than 0.0f (NaN and <=0 return). On pass, tail-calls virtual method at vtable+0x80 (33rd slot, index 32) on +0x58 object with float bits in EDX/[ESP+4] via mov ECX,[ESI+0x58]/mov EAX,[ECX]/mov EDX,[ESP+8]/pop ESI/mov [ESP+4],EDX/jmp [EAX+0x80]. MSVC 2003 /Oy frameless, single ESI save, callee cleans 4-byte arg. The zero-global (not literal) is the key codegen tell. Modders: +0x58 null is the kill switch; +0x8C bit 0x40 mutes by forcing zero through the gate; +0x88 is the live value forwarded to vtable+0x80 when enabled and positive; intercept that vtable slot to trace or clamp UI float flow.
 */

#include "je_common.h"
extern float g_fUIZero;

class CInner14 {
public:
  void Setup(void* pParent, int v);
};

class CVirt58 {
public:
  virtual void v00() {}
  virtual void v01() {}
  virtual void v02() {}
  virtual void v03() {}
  virtual void v04() {}
  virtual void v05() {}
  virtual void v06() {}
  virtual void v07() {}
  virtual void v08() {}
  virtual void v09() {}
  virtual void v10() {}
  virtual void v11() {}
  virtual void v12() {}
  virtual void v13() {}
  virtual void v14() {}
  virtual void v15() {}
  virtual void v16() {}
  virtual void v17() {}
  virtual void v18() {}
  virtual void v19() {}
  virtual void v20() {}
  virtual void v21() {}
  virtual void v22() {}
  virtual void v23() {}
  virtual void v24() {}
  virtual void v25() {}
  virtual void v26() {}
  virtual void v27() {}
  virtual void v28() {}
  virtual void v29() {}
  virtual void v30() {}
  virtual void v31() {}
  virtual void SetFloat(float f) {}
};

class CUIParentB {
public:
  char _p0[0x14];
  CInner14 m_inner;
  char _p1[0x58 - 0x14 - 1];
  CVirt58* m_pVirt;
  char _p2[0x88 - 0x58 - 4];
  float m_f88;
  unsigned char m_flags8c;
  void Target(int nArg);
};

void CUIParentB::Target(int nArg) {
  m_inner.Setup(this, nArg);
  if (m_pVirt == 0)
    return;
  float f = m_f88;
  if (m_flags8c & 0x40)
    f = g_fUIZero;
  if (!(f > 0.0f))
    return;
  m_pVirt->SetFloat(f);
}
