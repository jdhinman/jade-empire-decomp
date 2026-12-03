// Function: je_ui_00437710
// Address:  0x00437710 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:23:12.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437710
/*
 * Notes:
 * UI_GUI_Menus visibility/enable gate at 0x00437710, 91 bytes, frameless __thiscall with no stack args returning int 0/1 in EAX. Takes this in ECX/ESI. Step 1: calls helper object at +0x0C with arg 0x11 (17, likely UI visibility/state enum via je_game_004b81f0); false bails. Step 2: x87 gate requiring float at +0x30 strictly greater than 0.0f (fld/fcomp/fnstsw/test AH 0x41/jne; NaN and <=0 fail), consistent with alpha/scale/fade-in progress that must be positive. Step 3: requires DWORD at +0xC4 nonzero (enabled/active flag) via cmp mem,EDI with EDI-held zero. Step 4: reads int at +0x16C into stack temp, converts via fild, scales by 0.01f (percent-to-fraction, e.g. slider 0-100 or fixed-point hundredths), passes as float stack arg to second same-object thiscall je_ui_00437620 via push-ECX-then-fstp-[ESP] idiom (callee cleans 4 bytes). Normalizes callee EAX via test/mov 1/jne to strict 0/1. Single-exit source shape (int nResult=0; nested ifs; return nResult) explains EDI-zero liveness across both calls and the 91-byte MSVC 2003 /Oy /O2 prologue push ECX/ESI/EDI. Modders: force +0xC4 nonzero and +0x30 positive to enable; +0x16C controls scaled parameter into follow-up handler; patching helper Check(0x11) to always true bypasses first gate.
 */

#include "je_common.h"

class CHelperA {
public:
  int CheckValue(int v);
};

class CUIMenuA {
public:
  char _p0[0x0c];
  CHelperA* m_pHelper;
  char _p1[0x30 - 0x0c - 4];
  float m_fVal;
  char _p2[0xc4 - 0x30 - 4];
  int m_nFlag;
  char _p3[0x16c - 0xc4 - 4];
  int m_nCount;
  int SecondCheck(float f);
  int TargetCheck();
};

int CUIMenuA::TargetCheck() {
  int nResult = 0;
  if (m_pHelper->CheckValue(0x11)) {
    if (m_fVal > 0.0f) {
      if (m_nFlag != 0) {
        int nTmp = m_nCount;
        if (SecondCheck((float)nTmp * 0.01f))
          nResult = 1;
      }
    }
  }
  return nResult;
}
