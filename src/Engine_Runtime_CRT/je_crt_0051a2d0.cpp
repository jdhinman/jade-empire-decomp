// Function: je_crt_0051a2d0
// Address:  0x0051a2d0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:06:45.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a2d0
/*
 * Notes:
 * This is the virtual destructor of a GUI-owned object. The derived destructor writes the derived vtable, loads the global application object, takes the GUI manager pointer at +0xb4, and calls Remove with the owned child pointer stored at +0x28. If that child pointer is non-null it is deleted through its virtual deleting destructor with flag 1. After the derived body, the compiler inlines the base destructor: EH state returns to -1, the vtable is rewritten to the base vtable, and the 12-byte string member at +0x18 is destroyed. Layout: vptr at +0, string at +0x18, owned pointer at +0x28. The second vtable store is required because the string lives in the base, not the derived class. Callers should treat this as ownership transfer of the +0x28 child into the GUI manager before teardown. The function uses thiscall with no stack arguments and a plain ret. EH state is 0 while the body runs so the string is destroyed if Remove or delete throws, then -1 once member teardown begins.
 */

class Str_0051a2d0 {
public:
    ~Str_0051a2d0();
    unsigned char pad[12];
};
class Owned_0051a2d0 {
public:
    virtual ~Owned_0051a2d0();
};
class GuiMgr_0051a2d0 {
public:
    void Remove(Owned_0051a2d0* p);
};
class App_0051a2d0 {
public:
    unsigned char pad[0xb4];
    GuiMgr_0051a2d0* m_pGui;
};
extern App_0051a2d0* g_pApp_0051a2d0;
class Base_0051a2d0 {
public:
    virtual ~Base_0051a2d0() {}
    unsigned char pad04[0x18 - 4];
    Str_0051a2d0 m_str;
};
class Cls_0051a2d0 : public Base_0051a2d0 {
public:
    unsigned char pad24[0x28 - 0x24];
    Owned_0051a2d0* m_pOwned;
    virtual ~Cls_0051a2d0();
};
Cls_0051a2d0::~Cls_0051a2d0() {
    GuiMgr_0051a2d0* pGui = g_pApp_0051a2d0->m_pGui;
    pGui->Remove(m_pOwned);
    if (m_pOwned != 0) {
        delete m_pOwned;
    }
}
