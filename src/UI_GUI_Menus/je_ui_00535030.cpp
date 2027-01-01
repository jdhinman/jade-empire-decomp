// Function: je_ui_00535030
// Address:  0x00535030 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:37.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00535030
/*
 * Notes:
 * Compiler-generated destructor for a large menu object whose base is 0x514 bytes and whose trailing member begins at +0x514. MSVC destroys the member first, then the base, inside an /EHsc SEH frame. There is no vtable store, so the destructor is non-virtual. EH state 0 covers the +0x514 member; state -1 covers the base. this is saved at [esp+4] for unwind. Modders resizing this menu must preserve the 0x514 member offset used by constructors and this destructor. ABI: thiscall, this in ECX, zero stack arguments, plain ret. Additional destructible members would lengthen the EH state machine and add destructor calls.
 */

class Base_Cls_00535030 {
public:
    ~Base_Cls_00535030();
    unsigned char pad[1300];
};
class Member_Cls_00535030 {
public:
    ~Member_Cls_00535030();
};
class Cls_00535030 : public Base_Cls_00535030 {
public:
    Member_Cls_00535030 m;
    ~Cls_00535030();
};
Cls_00535030::~Cls_00535030() {}
