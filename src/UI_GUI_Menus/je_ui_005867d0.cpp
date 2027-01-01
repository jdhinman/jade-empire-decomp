// Function: je_ui_005867d0
// Address:  0x005867d0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:39.519Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005867d0
/*
 * Notes:
 * Compiler-generated destructor for a UI object derived from a 0xd4-byte base with one extra member at +0xd4. MSVC destroys the member first and the base second under an /EHsc fs:0 SEH frame. The listing has no vtable rewrite, so this destructor is non-virtual. EH state 0 covers the member; state -1 covers the base destructor. this is saved at [esp+4] only for unwind funclets. Modders should keep the 0xd4 base size consistent with sibling panels. ABI: thiscall, this in ECX, zero stack arguments, plain ret. Adding more members with destructors would insert extra EH states and destructor calls.
 */

class Base_Cls_005867d0 {
public:
    ~Base_Cls_005867d0();
    unsigned char pad[212];
};
class Member_Cls_005867d0 {
public:
    ~Member_Cls_005867d0();
};
class Cls_005867d0 : public Base_Cls_005867d0 {
public:
    Member_Cls_005867d0 m;
    ~Cls_005867d0();
};
Cls_005867d0::~Cls_005867d0() {}
