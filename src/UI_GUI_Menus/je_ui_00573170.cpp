// Function: je_ui_00573170
// Address:  0x00573170 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:06:33.469Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573170
/*
 * Notes:
 * UI_GUI_Menus sub_00573170 is a menu state handler keyed on the second argument: minus-1 takes the normal path, minus-3 takes the validation-only path, anything else returns immediately. It validates the controller at plus-0x2C through virtual plus-0x10, clears bit-10 of the status word at plus-0x48 by masking byte plus-0x49 with 0xFB, then compares the sign-extended short at plus-0xD2E against int at plus-0xD00 minus one. Mismatch sets bit 0x400 back and returns. Match with arg minus-1 issues virtual plus-8 with the sub-object at plus-0x1D68. The fallback phase for failed validation with arg minus-1 skips when the controller already points at plus-0x1D68 or plus-0x202C, otherwise initializes the sub-object at plus-0x810 with Setup(0,1) and issues virtual plus-8 with it. The function is void with frameless push-esi-edi shape and no locals; the two stack args are the menu event code where only the second is read. Modders can hook virtual plus-8 or the plus-0x48 status word to trace menu transitions.
 */

#include "je_common.h"
struct Obj2C { virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int HasData(); char pad[1]; };
struct Sub810 { void Setup(int a, int b); };
struct Outer { virtual void v0(); virtual void v1(); virtual void V08(void* p, int z); char pad04[0x2C - 4]; Obj2C* o2c; char pad30[0x48 - 0x30]; union { int e48; unsigned char b48[4]; }; char pad4C[0x810 - 0x4C]; Sub810 sub810; char padX1[0xD00 - 0x810 - 1]; int d00; char padD04[0xD2E - 0xD04]; int16_t wD2E; char padD30[0x1D68 - 0xD30]; char sub1D68; char padX2[0x202C - 0x1D68 - 1]; char sub202C; void Func(int a, int b); };
void Outer::Func(int a, int b) {
  (void)a;
  if (b != -1) {
    if (b != -3) return;
  }
  Obj2C* o = o2c;
  if (o) {
    if (o->HasData()) {
      int c = wD2E;
      int d = d00;
      b48[1] &= (unsigned char)0xFB;
      int e = e48;
      if (c == d - 1) {
        if (b != -1) return;
        V08((void*)&sub1D68, 0);
        return;
      }
      e |= 0x400;
      e48 = e;
      return;
    }
  }
  if (b != -1) return;
  Obj2C* o2 = o2c;
  if (o2 == (Obj2C*)(void*)&sub1D68) return;
  if (o2 == (Obj2C*)(void*)&sub202C) return;
  sub810.Setup(0, 1);
  V08((void*)&sub810, 0);
}
