// Function: je_crt_00517f60
// Address:  0x00517f60 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:38:57.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517f60
/*
 * Notes:
 * Widget17f60 is the 0x2c4-byte GUI control whose destructor tears down three embedded subobjects at +0x230, +0x16c, and +0xa8 before the 0xa8-byte base. The destructor body is empty; all work is member and base destruction. Layout strides are 0xc4 for the first two members and 0x94 for the tail member. Modders adding fields must append after +0x2c4 or they will shift these destructor offsets. Construction of the same class writes the derived vtable and constructs the same three members in forward order. Several panels embed this widget, so layout changes have wide UI impact.
 */

class Base_Widget17f60 { public: char data[0xa8]; ~Base_Widget17f60(); };
class M0_Widget17f60 { public: char data[0xc4]; ~M0_Widget17f60(); };
class M1_Widget17f60 { public: char data[0xc4]; ~M1_Widget17f60(); };
class M2_Widget17f60 { public: char data[0x94]; ~M2_Widget17f60(); };
class Widget17f60 : public Base_Widget17f60 { public:
    M0_Widget17f60 m0;
    M1_Widget17f60 m1;
    M2_Widget17f60 m2;
    ~Widget17f60(); };
Widget17f60::~Widget17f60() {}
