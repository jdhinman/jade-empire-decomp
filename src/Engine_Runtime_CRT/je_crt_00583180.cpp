// Function: je_crt_00583180
// Address:  0x00583180 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:45.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583180
/*
 * Notes:
 * Compiler-generated destructor for a panel derived from a 0xd4-byte base with one extra member at +0xd4. MSVC emits reverse-order destruction: member destructor at EH state 0, then base destructor at state -1, inside the standard fs:0 SEH frame. The absence of a vtable write means the destructor is non-virtual. this is saved at [esp+4] for unwind. Modders changing this panel layout must keep the 0xd4 base size. ABI: thiscall, this in ECX, zero stack arguments, plain ret. Additional members with destructors would insert more EH states and destructor calls.
 */

class Base_Cls_00583180 {
public:
    ~Base_Cls_00583180();
    unsigned char pad[212];
};
class Member_Cls_00583180 {
public:
    ~Member_Cls_00583180();
};
class Cls_00583180 : public Base_Cls_00583180 {
public:
    Member_Cls_00583180 m;
    ~Cls_00583180();
};
Cls_00583180::~Cls_00583180() {}
