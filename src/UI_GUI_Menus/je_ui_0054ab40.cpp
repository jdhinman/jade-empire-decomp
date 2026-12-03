// Function: je_ui_0054ab40
// Address:  0x0054ab40 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:40:15.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ab40
/*
 * Notes:
 * BigMenu::Reset re-arms three menu slots spaced 0x22C apart at +0x31DC: each slot first takes Configure(2,0) selecting mode 2 with cleared flags, then Trigger(6) firing code 6, reusing the slot pointers cached in edi, ebx and ebp across both waves, and finally tail-calls Commit on the same object so the frame is torn down before the jump. The push pairs for two-arg versus one-arg calls plus the pop/jmp epilogue explain the push-heavy shape, and the uniform 2,0 then 6 pattern reads as mode-select followed by a shared activate code.
 */

#include "je_common.h"

struct MenuSlot {
  void Configure(int mode, int flags);
  void Trigger(int code);
  char storage[0x22C];
};

class BigMenu {
public:
  void Reset();
  void Commit();
  unsigned char pad0[0x31DC];
  MenuSlot slot0;
  MenuSlot slot1;
  MenuSlot slot2;
};

void BigMenu::Reset()
{
  slot0.Configure(2, 0);
  slot1.Configure(2, 0);
  slot2.Configure(2, 0);
  slot0.Trigger(6);
  slot1.Trigger(6);
  slot2.Trigger(6);
  Commit();
}
