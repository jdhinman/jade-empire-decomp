// Function: je_ui_00520480
// Address:  0x00520480 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:38:20.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520480
/*
 * Notes:
 * GuiMenu::Init bootstraps a menu object: forwards the incoming style/index value into the trailing helper at +0x1B8, asks the middle helper at +0x15C for a cached metric with mode -1 (all bits set, typical reset/select-all sentinel) kept at +0x10, clears the anchor dword at +0x4 and flag at +0x8, notifies the layout vtable slot (second entry) with a pointer to the anchor so the view can wire itself, then queries the divisor provider pointed at +0x1B4 through its 20th vtable slot, keeps the raw divisor at +0x20C with a reserved dword at +0x210 and stores cached/divisor unsigned quotient at +0x214 for paging or column math. Unsigned division is load-bearing (xor edx,edx plus div), virtual slots are load-bearing (own +4, provider +0x4C), and the -1 sentinel plus helper offsets explain the frameless push/lea shape.
 */

#include "je_common.h"

struct DivisorProvider {
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual unsigned int CurrentDivisor();
};

struct MenuHelperB {
  unsigned int Setup(int mode);
  char storage[0x58];
};

struct MenuHelperA {
  void Init(unsigned int value);
  char storage[0x54];
};

class GuiMenu {
public:
  virtual void Dummy00();
  virtual void SyncLayout(unsigned int* stateField);
  void Init(unsigned int value);
  unsigned int anchorState;
  unsigned int layoutFlag;
  unsigned char pad0C[4];
  unsigned int cachedValue;
  unsigned char pad14[0x148];
  MenuHelperB helperB;
  DivisorProvider* divisorSource;
  MenuHelperA helperA;
  unsigned int divisorKept;
  unsigned int reserved210;
  unsigned int quotientKept;
};

void GuiMenu::Init(unsigned int value)
{
  helperA.Init(value);
  cachedValue = helperB.Setup(-1);
  layoutFlag = 0;
  anchorState = 0;
  SyncLayout(&anchorState);
  unsigned int denom = divisorSource->CurrentDivisor();
  divisorKept = denom;
  quotientKept = cachedValue / denom;
}
