// Function: je_ui_0046c6f0
// Address:  0x0046c6f0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:16.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046c6f0
/*
 * Notes:
 * This is the destructor of a UI/GUI composite object in UI_GUI_Menus.cpp. The function is __thiscall with this in ECX and no stack arguments. After installing the fs:0 SEH frame it destroys four embedded members in reverse declaration order: the object at +0xa4, then +0x94, then +0x80, then +0x54. All four teardowns currently resolve to the same callee, which is consistent with COMDAT-folded string or resource-handle destructors. The leading 0x54 bytes are POD state belonging to the panel itself. Because the destructor body is empty, every observable side effect comes from member teardown, so mods that extend this panel must keep those four members alive until this destructor runs and must not reorder them without updating both construction and destruction. EH state starts at 2 because three of the four members are tracked as unwindable once the last member begins destruction; a mismatch in member count or offsets immediately shows up as a wrong state immediate rather than a wrong call target.
 */

class Mem54_0046c6f0 {
public:
    ~Mem54_0046c6f0();
    unsigned char pad[0x2c];
};
class Mem80_0046c6f0 {
public:
    ~Mem80_0046c6f0();
    unsigned char pad[0x14];
};
class Mem94_0046c6f0 {
public:
    ~Mem94_0046c6f0();
    unsigned char pad[0x10];
};
class MemA4_0046c6f0 {
public:
    ~MemA4_0046c6f0();
    unsigned char pad[0x0c];
};
class Cls_0046c6f0 {
public:
    unsigned char pad[0x54];
    Mem54_0046c6f0 m54;
    Mem80_0046c6f0 m80;
    Mem94_0046c6f0 m94;
    MemA4_0046c6f0 mA4;
    ~Cls_0046c6f0();
};
Cls_0046c6f0::~Cls_0046c6f0() {}
