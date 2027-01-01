// Function: je_ui_00535480
// Address:  0x00535480 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:38.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00535480
/*
 * Notes:
 * Compiler-generated destructor for a menu control whose base occupies 0x2c8 bytes and whose extra member sits at +0x2c8. Reverse-order teardown runs the member destructor at EH state 0 and the base destructor at state -1, with the standard MSVC /EHsc fs:0 frame. No vtable rewrite is present, so the destructor is non-virtual. this is spilled to [esp+4] for unwind funclets. The 0x2c8 size matches a common GUI control layout; changing it would break constructors and this destructor together. ABI is thiscall with this in ECX, no stack arguments, and a plain ret. Extra members with destructors would add EH states.
 */

class Base_Cls_00535480 {
public:
    ~Base_Cls_00535480();
    unsigned char pad[712];
};
class Member_Cls_00535480 {
public:
    ~Member_Cls_00535480();
};
class Cls_00535480 : public Base_Cls_00535480 {
public:
    Member_Cls_00535480 m;
    ~Cls_00535480();
};
Cls_00535480::~Cls_00535480() {}
