// Function: je_game_004fa100
// Address:  0x004fa100 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:36.218Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004fa100
/*
 * Notes:
 * Compiler-generated destructor for a game object whose resource-style base occupies 0xa0 bytes and whose extra member sits at +0xa0. Destruction is reverse order: member first at EH state 0, then the base destructor at state -1, under the MSVC /EHsc fs:0 frame. No vtable rewrite appears, so this destructor is non-virtual. this is spilled to [esp+4] for unwind funclets. Modders changing the 0xa0 base size must keep constructors and this destructor in sync. ABI is thiscall, this in ECX, no stack arguments, plain ret. Extra members with destructors would add EH states and calls. The member destructor callee differs from the animation sibling, but the class layout and codegen shape are the same.
 */

class Base_Cls_004fa100 {
public:
    ~Base_Cls_004fa100();
    unsigned char pad[160];
};
class Member_Cls_004fa100 {
public:
    ~Member_Cls_004fa100();
};
class Cls_004fa100 : public Base_Cls_004fa100 {
public:
    Member_Cls_004fa100 m;
    ~Cls_004fa100();
};
Cls_004fa100::~Cls_004fa100() {}
