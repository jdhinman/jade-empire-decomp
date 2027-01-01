// Function: je_ui_0046e5d0
// Address:  0x0046e5d0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:30.808Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046e5d0
/*
 * Notes:
 * Destructor for a UI_GUI_Menus helper object that owns a raw buffer, a heap object, and an embedded string. Layout: +0x00 is a raw pointer released with operator delete (je_crt_006b2306) and then cleared; +0x04..+0x0B are unused POD; +0x0C is a pointer to an object whose destructor is je_anim_0046b370, invoked with this in ECX before operator delete frees the block, after which the slot is cleared; +0x10 is an embedded string/buffer whose destructor is je_render_005a1a50 and which runs automatically after the body. Both owned pointers are null-checked, so partially constructed or already-cleared instances are safe. The listing uses an fs:0 EH frame and stores this for unwind; EH state 0 covers the explicit frees, then state -1 destroys the string member. The type is non-polymorphic: there is no vtable rewrite. Caller je_game_0046e9c0 treats this as the owning teardown path. Modders replacing the +0x0C object must keep a non-virtual destructor followed by operator delete, because the listing uses a direct call rather than a virtual scalar deleting destructor. Clearing the slots after free prevents double-free if the destructor is invoked twice through an owning container.
 */

void __cdecl operator delete(void*);
class COwned46e5d0 {
public:
    ~COwned46e5d0();
};
class CStr46e5d0 {
public:
    ~CStr46e5d0();
};
class Cls0046e5d0 {
public:
    void* m_p00;
    unsigned char m_pad04[8];
    COwned46e5d0* m_p0c;
    CStr46e5d0 m_str;
    ~Cls0046e5d0();
};
Cls0046e5d0::~Cls0046e5d0() {
    if (m_p00 != 0) {
        operator delete(m_p00);
        m_p00 = 0;
    }
    if (m_p0c != 0) {
        delete m_p0c;
        m_p0c = 0;
    }
}
