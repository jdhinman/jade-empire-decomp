// Function: je_crt_0055f950
// Address:  0x0055f950 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:43.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f950
/*
 * Notes:
 * Compiler-generated destructor for a panel class with a 0xd4-byte base and a single extra member at +0xd4. Destruction order is member then base under the MSVC /EHsc SEH frame. The listing does not rewrite a vtable, so this is a non-virtual destructor. EH state 0 covers the member destructor; state -1 covers the base. The this spill at [esp+4] is for unwind funclets. Modders should keep the 0xd4 base size aligned with sibling GUI objects. ABI: thiscall, this in ECX, zero stack args, plain ret. Adding further destructible members would change the EH state count and call list.
 */

class Base_Cls_0055f950 {
public:
    ~Base_Cls_0055f950();
    unsigned char pad[212];
};
class Member_Cls_0055f950 {
public:
    ~Member_Cls_0055f950();
};
class Cls_0055f950 : public Base_Cls_0055f950 {
public:
    Member_Cls_0055f950 m;
    ~Cls_0055f950();
};
Cls_0055f950::~Cls_0055f950() {}
