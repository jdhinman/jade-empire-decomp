// Function: je_anim_00538600
// Address:  0x00538600 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:33:33.100Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00538600
/*
 * Notes:
 * Skeletal animation command dispatcher in Animation_Skeleton.cpp: routes an animation command code to an embedded channel object at +0x4224 via its seventh virtual slot at vtable+0x18. Codes -1 and -3 share the stop-like path invoking the channel with (0xd, 1), codes 1 and 3 share the start-like path invoking with (0x19, 1), and any other code returns without touching the channel. __thiscall with two int stack args where the second selects the path while both stack slots are rewritten for the tail call, and ECX is advanced by 0x4224 so the embedded channel becomes the new this. The tail jmp reuses the caller frame which is why no epilogue appears on taken paths. Modders mapping animation states can hook the channel vtable entry, remap the four codes, or gate the fallthrough return without altering the surrounding skeleton layout or the large +0x4224 embedding.
 */

#include "je_common.h"
struct AnimChannel {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Invoke(int code, int flag);
};
struct SkeletonController {
  char pad[0x4224];
  AnimChannel channel;
  void HandleAnimCommand(int dummy, int command);
};
void SkeletonController::HandleAnimCommand(int dummy, int command) {
  if (command == -1 || command == -3) {
    channel.Invoke(0xd, 1);
  } else if (command == 1 || command == 3) {
    channel.Invoke(0x19, 1);
  }
}
