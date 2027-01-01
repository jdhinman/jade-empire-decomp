// Function: je_crt_00555c20
// Address:  0x00555c20 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:30.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555c20
/*
 * Notes:
 * Compiler-generated destructor for a panel or control class whose base is 0xd8 bytes and whose extra member lives at +0xd8. MSVC destroys the member first, then the base, inside an /EHsc fs:0 frame. The listing has no vtable rewrite, so the destructor is non-virtual. EH state 0 covers the member destructor; state -1 covers the base destructor. The this pointer is saved at [esp+4] for unwind funclets only. Modders changing control layout must keep the 0xd8 base size, otherwise the lea displacement and any sibling constructors drift. ABI: thiscall, this in ECX, no stack args, plain ret. Extra destructible members would lengthen the EH state machine.
 */

class Base_Cls_00555c20 {
public:
    ~Base_Cls_00555c20();
    unsigned char pad[216];
};
class Member_Cls_00555c20 {
public:
    ~Member_Cls_00555c20();
};
class Cls_00555c20 : public Base_Cls_00555c20 {
public:
    Member_Cls_00555c20 m;
    ~Cls_00555c20();
};
Cls_00555c20::~Cls_00555c20() {}
