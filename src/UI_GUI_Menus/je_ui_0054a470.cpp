// Function: je_ui_0054a470
// Address:  0x0054a470 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:39:32.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a470
/*
 * Notes:
 * GuiList::Advance steps a menu list by delta: sums scrollPos at +0x41C8 with the step, bails when the sum goes negative without storing, commits the sum, then when scrolled in (sum above zero) it only reacts when the zoom pair at +0x2250 reads exactly 1.0f and halves both it and its mirror at +0x23FC to 0.5f, while at the parked zero position it snaps a sub-1.0f zoom back to 1.0f on both slots. Reusing the delta for both the check and the store is load-bearing for the mov-edx codegen, the integer compare against 0x3F800000 covers exact equality, the x87 fcomp plus fnstsw/test/jp covers the ordered-less case with NaN safely returning, and the large member gaps explain the frameless ecx-relative shape.
 */

#include "je_common.h"

class GuiList {
public:
  void Advance(int delta);
  unsigned char pad0[0x2250];
  float zoomLevel;
  unsigned char pad2254[0x23FC - 0x2254];
  float mirrorZoom;
  unsigned char pad2400[0x41C8 - 0x2400];
  int scrollPos;
};

void GuiList::Advance(int delta)
{
  int basePos = scrollPos;
  int nextValue = basePos + delta;
  if (nextValue < 0) return;
  scrollPos = basePos + delta;
  if (nextValue > 0) {
    if (zoomLevel != 1.0f) return;
    zoomLevel = 0.5f; mirrorZoom = 0.5f;
  } else if (zoomLevel < 1.0f) { zoomLevel = 1.0f; mirrorZoom = 1.0f; }
}
