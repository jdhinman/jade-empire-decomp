// Function: je_crt_0055e210
// Address:  0x0055e210 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:42.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e210
/*
 * Notes:
 * Compiler-generated destructor for a GUI panel derived from a 0xd4-byte base, with one extra member at +0xd4. MSVC tears down the member first, then the base, inside an /EHsc fs:0 frame. No vtable rewrite appears, so the destructor is non-virtual. EH state 0 covers the +0xd4 member; state -1 covers the base destructor. this is saved at [esp+4] for unwind funclets. The 0xd4 base size is the common CGuiBase layout used across many panels; changing it would desynchronize constructors, event handlers, and this destructor. ABI is thiscall, this in ECX, no stack arguments, plain ret. Extra members with destructors would add EH states.
 */

class Base_Cls_0055e210 {
public:
    ~Base_Cls_0055e210();
    unsigned char pad[212];
};
class Member_Cls_0055e210 {
public:
    ~Member_Cls_0055e210();
};
class Cls_0055e210 : public Base_Cls_0055e210 {
public:
    Member_Cls_0055e210 m;
    ~Cls_0055e210();
};
Cls_0055e210::~Cls_0055e210() {}
