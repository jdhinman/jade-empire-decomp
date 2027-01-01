// Function: je_crt_0055ecd0
// Address:  0x0055ecd0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:40.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ecd0
/*
 * Notes:
 * Destructor of a panel fragment with a 0xd4-byte GUI base, a mid member at +0x0d4 destroyed by the 0x1f0-widget destructor 0x00513df0, and a trailing string-like member at +0x2d0 destroyed by 0x005a1a50. The gap from +0x0d4 to +0x2d0 is 0x1fc, twelve bytes larger than a bare 0x1f0 widget, so the mid member likely includes a small trailer or alignment before the string. Reverse order is string, widget, base. Empty body with SEH states 1/0/-1. Caller 0x0055ecb0 is the deleting wrapper. The string at +0x2d0 is owned by value: its destructor frees the character buffer. Mods that add fields after the widget must keep the string at +0x2d0 or this destructor will tear down the wrong subobject. No extra heap pointer is freed in this frame beyond what the member destructors do.
 */

class Base_0055ecd0 {
public:
    ~Base_0055ecd0();
    unsigned char pad[0xd4];
};
class Mid_0055ecd0 {
public:
    ~Mid_0055ecd0();
    unsigned char pad[0x1fc];
};
class Tail_0055ecd0 {
public:
    ~Tail_0055ecd0();
};
class Cls_0055ecd0 : public Base_0055ecd0 {
public:
    Mid_0055ecd0 m_mid;
    Tail_0055ecd0 m_tail;
    ~Cls_0055ecd0();
};
Cls_0055ecd0::~Cls_0055ecd0() {}
