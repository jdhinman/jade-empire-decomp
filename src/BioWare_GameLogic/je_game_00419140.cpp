// Function: je_game_00419140
// Address:  0x00419140 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:23:03.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419140
/*
 * Notes:
 * GameLogic float helper at 0x00419140 in BioWare_GameLogic.cpp: __thiscall taking one byte mode, returning float in ST0. Loads provider pointer at this+0x38 and virtual-calls slot 0x58 (23rd vtable entry) to get a base float value. Mode 2 scales the value by 0.25 times degrees-to-radians (pi/180), mode 1 scales by 0.16666667 (1/6) times degrees-to-radians, then returns the secant 1/cos of the scaled angle via x87 fmul/fmul/fcos/fdivr; mode 0 and any other value return 1.0. Dispatch is a frameless MSVC 2003 /O2 /Oy byte switch lowered to a sub eax,0 / je / sub eax,1 / je / sub eax,1 / jne chain with the mode-2 block falling through first. Caller is a nearby GameLogic routine. Engine role reads as an angular tolerance or projection-compensation factor with two tuning presets (1/4 and 1/6) selected by mode and 1.0 as the neutral passthrough; the provider object behind +0x38 supplies the raw angle or distance metric. Modding hooks: replacing the provider getter changes both presets at once, adjusting the two scale literals retunes each mode independently, and forcing the mode byte selects a preset deterministically.
 */

#include "je_common.h"
#include <math.h>
float g_deg419140 = 0.017453292f;
struct IProv419140 {
  virtual void d00() = 0; virtual void d01() = 0; virtual void d02() = 0; virtual void d03() = 0;
  virtual void d04() = 0; virtual void d05() = 0; virtual void d06() = 0; virtual void d07() = 0;
  virtual void d08() = 0; virtual void d09() = 0; virtual void d10() = 0; virtual void d11() = 0;
  virtual void d12() = 0; virtual void d13() = 0; virtual void d14() = 0; virtual void d15() = 0;
  virtual void d16() = 0; virtual void d17() = 0; virtual void d18() = 0; virtual void d19() = 0;
  virtual void d20() = 0; virtual void d21() = 0;
  virtual float Get() = 0;
};
struct Outer419140 {
  int pad[14];
  IProv419140* prov;
  float Mode(unsigned char m);
};
float Outer419140::Mode(unsigned char m) {
  switch (m) {
  case 0: return 1.0f;
  case 2: { float v = prov->Get(); return 1.0f / (float)cos(v * 0.25f * g_deg419140); }
  case 1: { float v = prov->Get(); return 1.0f / (float)cos(v * 0.16666667f * g_deg419140); }
  default: return 1.0f;
  }
}
