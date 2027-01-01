// Function: je_crt_00537a10
// Address:  0x00537a10 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:01.628Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00537a10
/*
 * Notes:
 * This destructor belongs to a large UI_GUI_Menus object whose base occupies 0x3250 bytes. Four identical 0x2c4-byte widgets sit immediately after that base, at +0x3250, +0x3514, +0x37d8 and +0x3a9c. The destructor body is empty, so the listing is entirely the compiler teardown: EH state starts at 3 and each widget destructor runs as the state drops, then the base destructor runs at state -1. Because the widgets are the same type, all four calls go to the same destructor. Mods that resize the base or the widget stride will desynchronize this teardown from the constructor and from any code that addresses those four controls. The function is thiscall, takes no stack arguments, and returns with a plain ret. No heap pointers are released in this function itself; ownership lives inside the widget and base destructors.
 */

struct Base537a10 {
    char data[0x3250];
    ~Base537a10();
};
struct Widget2c4 {
    char data[0x2c4];
    ~Widget2c4();
};
struct Panel537a10 : Base537a10 {
    Widget2c4 m_a;
    Widget2c4 m_b;
    Widget2c4 m_c;
    Widget2c4 m_d;
    ~Panel537a10();
};
Panel537a10::~Panel537a10() {}
