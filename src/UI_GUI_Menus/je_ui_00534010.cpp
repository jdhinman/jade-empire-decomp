// Function: je_ui_00534010
// Address:  0x00534010 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:58.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534010
/*
 * Notes:
 * This is the compiler-generated destructor of a GUI panel derived from the 0xd4-byte panel base. After the empty body, members are destroyed in reverse declaration order: the widget at +0x6e0, the widget at +0x4b4, then the two-element array of 0x1f0-byte controls at +0xd4, and finally the base panel. The array teardown goes through the CRT vector destructor iterator with element size 0x1f0 and count 2, which is why the listing pushes those two immediates before the array address. EH state starts at 2 and steps down as each unwindable subobject is destroyed. Mods that add controls to this panel must keep the 0xd4 / 0x1f0 / 0x22c sizes consistent, because the destructor encodes those offsets directly. The destructor is thiscall with no stack arguments and a plain ret. Because the body is empty, all observable cleanup is in the member and base destructors.
 */

struct Base534010 {
    char data[0xd4];
    ~Base534010();
};
struct Widget1f0 {
    char data[0x1f0];
    ~Widget1f0();
};
struct Widget22c {
    char data[0x22c];
    ~Widget22c();
};
struct Panel534010 : Base534010 {
    Widget1f0 m_arr[2];
    Widget22c m_a;
    Widget22c m_b;
    ~Panel534010();
};
Panel534010::~Panel534010() {}
