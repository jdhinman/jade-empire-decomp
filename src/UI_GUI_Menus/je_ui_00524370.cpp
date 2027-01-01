// Function: je_ui_00524370
// Address:  0x00524370 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:38.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00524370
/*
 * Notes:
 * UI destructor for a control that derives from the 0x2cc-byte large GUI base destroyed by 0x00517f60. Two 0xc4-byte child objects sit at +0x2cc and +0x390 and are destroyed by 0x00526c80, the same mid-widget destructor used inside the 0x1f0 control. Reverse teardown is +0x390, +0x2cc, then the large base. Empty body, SEH states 1/0/-1, no vtable write. Caller 0x00524350 is the scalar deleting wrapper. The 0xc4 children are smaller than a full 0x1f0 widget, so this parent is composing the inner pieces rather than two complete widgets. Keep the 0x2cc base size: it is the same large-control size seen in other panel destructors. No owned heap pointer is released here.
 */

class Base_00524370 {
public:
    ~Base_00524370();
    unsigned char pad[0x2cc];
};
class Mid_00524370 {
public:
    ~Mid_00524370();
    unsigned char pad[0xc4];
};
class Cls_00524370 : public Base_00524370 {
public:
    Mid_00524370 m_a;
    Mid_00524370 m_b;
    ~Cls_00524370();
};
Cls_00524370::~Cls_00524370() {}
