// Function: je_crt_005780b0
// Address:  0x005780b0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:44.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005780b0
/*
 * Notes:
 * Compiler-generated destructor for a GUI object whose base is 0xd4 bytes and whose extra member begins at +0xd4. Reverse-order teardown destroys the member first and the base second, with an /EHsc fs:0 frame because both have non-trivial destructors. No vtable store is present, so the destructor is non-virtual. EH state 0 covers the member; state -1 covers the base. this is spilled to [esp+4] only for EH funclets. Layout mods must preserve the 0xd4 offset used by constructors and this destructor. ABI is thiscall with this in ECX, no stack arguments, and a plain ret.
 */

class Base_Cls_005780b0 {
public:
    ~Base_Cls_005780b0();
    unsigned char pad[212];
};
class Member_Cls_005780b0 {
public:
    ~Member_Cls_005780b0();
};
class Cls_005780b0 : public Base_Cls_005780b0 {
public:
    Member_Cls_005780b0 m;
    ~Cls_005780b0();
};
Cls_005780b0::~Cls_005780b0() {}
