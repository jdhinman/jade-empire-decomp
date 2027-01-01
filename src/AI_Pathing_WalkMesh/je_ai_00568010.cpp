// Function: je_ai_00568010
// Address:  0x00568010 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:47.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00568010
/*
 * Notes:
 * Walk-mesh panel event thunk that forwards to the embedded list box at offset +0x4b4. It ignores the incoming stack argument, writes constant 0x19 into that slot, adjusts this to the subobject, and tail-jumps through vtable slot +0x18 (index 6). The list-box method therefore owns the ret 4 cleanup. Offset +0x4b4 matches the 0x54c-byte list box constructed by the 0x2d74-byte walk-mesh panel. Changing the constant retargets the list-box command; changing the slot index dispatches a different virtual. There is no null check on the embedded object because it is a by-value member, not a pointer.
 */

struct ListBox {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6(int);
};

struct WalkMeshPanel {
    unsigned char pad[0x4b4];
    ListBox obj;
    void foo(int x);
};

void WalkMeshPanel::foo(int x)
{
    obj.m6(0x19);
}
