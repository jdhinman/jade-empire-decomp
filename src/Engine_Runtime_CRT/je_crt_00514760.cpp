// Function: je_crt_00514760
// Address:  0x00514760 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:29.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00514760
/*
 * Notes:
 * Compiler-generated destructor for a GUI or game object whose base class is 0x1f0 bytes and whose trailing member begins at +0x1f0. Teardown is reverse construction order: the +0x1f0 member destructor runs first under EH state 0, then the base destructor at state -1. No vtable store appears, so this is a non-virtual destructor. The fs:0 SEH frame and the this spill at [esp+4] exist so unwind can finish destruction if the member destructor throws. Modders resizing the 0x1f0-byte base must update this offset everywhere the member is constructed or destroyed. ABI is thiscall, this in ECX, zero stack arguments, plain ret. Adding another member with a destructor would insert extra EH states and calls.
 */

class Base_Cls_00514760 {
public:
    ~Base_Cls_00514760();
    unsigned char pad[496];
};
class Member_Cls_00514760 {
public:
    ~Member_Cls_00514760();
};
class Cls_00514760 : public Base_Cls_00514760 {
public:
    Member_Cls_00514760 m;
    ~Cls_00514760();
};
Cls_00514760::~Cls_00514760() {}
