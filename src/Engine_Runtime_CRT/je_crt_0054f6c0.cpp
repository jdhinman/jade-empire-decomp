// Function: je_crt_0054f6c0
// Address:  0x0054f6c0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:42.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f6c0
/*
 * Notes:
 * The destructor at 0x0054F6C0 is the sibling panel teardown for the class whose scalar deleting destructor is 0x0054F6A0. Layout matches the neighboring panel: 0xD4-byte base, widget at +0xD4, widget at +0x2C4. Reverse destruction calls the 0x1F0-byte widget destructor twice and then the base destructor. The empty derived body is sufficient and produces the SEH unwind states. Modders should treat this as a distinct class with the same member offsets, not as an alias of 0x0054F480, because the vtables and surrounding methods differ. Thiscall, plain ret.
 */

#include "je_common.h"

struct Widget {
    char data[0x1f0];
    ~Widget();
};
struct PanelBase {
    char data[0xd4];
    ~PanelBase();
};
struct Panel4f6c0 : PanelBase {
    Widget a;
    Widget b;
    ~Panel4f6c0();
};
Panel4f6c0::~Panel4f6c0() {}
