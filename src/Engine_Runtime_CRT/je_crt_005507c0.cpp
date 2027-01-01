// Function: je_crt_005507c0
// Address:  0x005507c0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:47:48.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005507c0
/*
 * Notes:
 * This destructor tears down a GUI panel derived from the 0xd8-byte base destroyed by 0x0051e490. On entry it writes the derived vtable, then asks the global input object to reset cursor state through 0x0051c2e0. The helper is a global object, so the call uses the object address directly rather than loading a pointer. If the owned polymorphic pointer at +0xd8 is non-null, it is destroyed through vtable slot 0 with delete flag 1 and the slot is cleared. The embedded widget at +0xdc is destroyed next, and the base destructor runs last. EH state starts at 1 for the derived body, drops to 0 before the widget destructor, and to -1 before the base destructor. The function is thiscall with no stack arguments and a plain ret. Mods that replace the owned object must leave a valid virtual destructor in slot 0, because this path always deletes with flag 1. Clearing +0xd8 after delete prevents a second destructor call from deleting the same object again.
 */

struct Global5507c0 {
    void ResetCursor();
};
extern Global5507c0 g_5507c0;
struct Owned5507c0 {
    virtual ~Owned5507c0();
};
struct Base5507c0 {
    virtual ~Base5507c0();
    char pad[0xd4];
};
struct Widget5507c0 {
    char data[4];
    ~Widget5507c0();
};
struct Panel5507c0 : Base5507c0 {
    Owned5507c0* m_pOwned;
    Widget5507c0 m_w;
    virtual ~Panel5507c0();
};
Panel5507c0::~Panel5507c0() {
    g_5507c0.ResetCursor();
    if (m_pOwned != 0) {
        delete m_pOwned;
        m_pOwned = 0;
    }
}
