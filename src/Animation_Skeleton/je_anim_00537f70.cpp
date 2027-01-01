// Function: je_anim_00537f70
// Address:  0x00537f70 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:54.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00537f70
/*
 * Notes:
 * Animation helper that rebuilds the owned object stored at +0x98. The method is __thiscall with no stack arguments. If the slot is non-null it performs a virtual delete: load vtable, push 1, call slot 0. The slot is then cleared to null before the replacement is allocated, which keeps the owner consistent if the later constructor throws. A 0x94-byte block is allocated and, if non-null, constructed with the default constructor; the resulting pointer is stored back at +0x98. The EH frame covers the new-expression. Mods that subclass this owned object must keep a virtual destructor in slot 0 and a 0x94-byte size. Because the old object is destroyed before the new one is created, any external cache of the +0x98 pointer is invalid across this call.
 */

class Obj_00537f70 {
public:
    virtual ~Obj_00537f70();
    Obj_00537f70();
    unsigned char pad[0x94 - 4];
};
class Cls_00537f70 {
public:
    unsigned char pad[0x98];
    Obj_00537f70* m_pOwned;
    void Reset();
};
void Cls_00537f70::Reset() {
    if (m_pOwned != 0) {
        delete m_pOwned;
    }
    m_pOwned = 0;
    m_pOwned = new Obj_00537f70();
}
