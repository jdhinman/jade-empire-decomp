// Function: je_crt_00557ea0
// Address:  0x00557ea0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:32.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557ea0
/*
 * Notes:
 * Compiler-generated destructor for a large UI object whose base occupies 0x4cc bytes and whose trailing member sits at +0x4cc. Destruction runs member first, then base, under the standard MSVC /EHsc SEH frame. There is no vtable store, so this destructor is non-virtual. EH state 0 covers the member at +0x4cc; state -1 covers the base. this is spilled to [esp+4] for unwind funclets. Modders editing this panel must preserve the 0x4cc base size used by constructors and sibling methods. ABI is thiscall with this in ECX, zero stack arguments, and a plain ret. Inserting more members with destructors would add EH states and extra destructor calls.
 */

class Base_Cls_00557ea0 {
public:
    ~Base_Cls_00557ea0();
    unsigned char pad[1228];
};
class Member_Cls_00557ea0 {
public:
    ~Member_Cls_00557ea0();
};
class Cls_00557ea0 : public Base_Cls_00557ea0 {
public:
    Member_Cls_00557ea0 m;
    ~Cls_00557ea0();
};
Cls_00557ea0::~Cls_00557ea0() {}
