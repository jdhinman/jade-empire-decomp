// Function: je_crt_00552250
// Address:  0x00552250 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:43.373Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552250
/*
 * Notes:
 * The destructor at 0x00552250 tears down a panel derived from the 0xD4-byte base. It owns a 0x22C-byte container at +0xD4 and a 0x1F0-byte widget at +0x300. Reverse destruction calls the widget destructor, then the container destructor at 0x00522120, then the base destructor. The empty body plus non-trivial members yields the SEH frame. The scalar deleting destructor at 0x00552230 invokes this teardown. Modders rearranging the panel must keep +0xD4 and +0x300. Thiscall, plain ret. The container size 0x22C is the same layout destroyed by 0x00522120.
 */

#include "je_common.h"

struct Container {
    char data[0x22c];
    ~Container();
};
struct Widget {
    char data[0x1f0];
    ~Widget();
};
struct PanelBase {
    char data[0xd4];
    ~PanelBase();
};
struct Panel52250 : PanelBase {
    Container c;
    Widget w;
    ~Panel52250();
};
Panel52250::~Panel52250() {}
