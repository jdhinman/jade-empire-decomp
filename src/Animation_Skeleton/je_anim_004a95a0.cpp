// Function: je_anim_004a95a0
// Address:  0x004a95a0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:18:28.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a95a0
/*
 * Notes:
 * This is the compiler-generated destructor for an animation/skeleton object whose base occupies 0xa0 bytes and whose only extra member sits at +0xa0. Destruction order is member first (callee at the lea ecx,[esi+0xa0] site), then the base destructor. The SEH frame exists because both the member and the base have non-trivial destructors; if the member destructor throws, unwind still runs the base destructor. There is no vtable rewrite in this listing, so the destructor is non-virtual. Modders changing the base size must keep the +0xa0 member offset consistent with constructors and any deleting-destructor thunk. The saved this pointer at [esp+4] is only for EH funclets. Calling convention is thiscall with this in ECX, no stack arguments, plain ret. Do not add extra members with destructors or the EH state count and call sequence will change.
 */

class Base_Cls_004a95a0 {
public:
    ~Base_Cls_004a95a0();
    unsigned char pad[160];
};
class Member_Cls_004a95a0 {
public:
    ~Member_Cls_004a95a0();
};
class Cls_004a95a0 : public Base_Cls_004a95a0 {
public:
    Member_Cls_004a95a0 m;
    ~Cls_004a95a0();
};
Cls_004a95a0::~Cls_004a95a0() {}
