// Function: je_crt_0054f480
// Address:  0x0054f480 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:41.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f480
/*
 * Notes:
 * The destructor at 0x0054F480 tears down a GUI panel derived from the 0xD4-byte panel base. It owns two 0x1F0-byte widget controls at +0xD4 and +0x2C4. Reverse destruction calls the widget destructor on +0x2C4, then +0xD4, then the base destructor at 0x0051E490. The empty body plus non-trivial members produces the SEH frame and states 1, 0, -1. The scalar deleting destructor at 0x0054F460 calls this teardown. Modders moving the widgets must keep those offsets. The destructor is thiscall with a plain ret.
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
struct Panel4f480 : PanelBase {
    Widget a;
    Widget b;
    ~Panel4f480();
};
Panel4f480::~Panel4f480() {}
