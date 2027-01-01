// Function: je_crt_00523130
// Address:  0x00523130 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:39:13.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523130
/*
 * Notes:
 * Widget23130 is destroyed by an empty destructor that only runs member teardown at +0x244, +0x180, and +0xbc, then the 0xbc-byte base destructor. The first two members are 0xc4-byte controls. Unwind states are 2, 1, 0, then -1 for the base. Modders editing this widget must keep those member offsets; several CRT callers invoke this destructor directly or through a deleting wrapper. Inserting fields before +0x244 would shift the later member and break both construction and destruction. The empty body is intentional: all observable work is compiler-generated cleanup.
 */

class Base_Widget23130 { public: char data[0xbc]; ~Base_Widget23130(); };
class M0_Widget23130 { public: char data[0xc4]; ~M0_Widget23130(); };
class M1_Widget23130 { public: char data[0xc4]; ~M1_Widget23130(); };
class M2_Widget23130 { public: char data[0x98]; ~M2_Widget23130(); };
class Widget23130 : public Base_Widget23130 { public:
    M0_Widget23130 m0;
    M1_Widget23130 m1;
    M2_Widget23130 m2;
    ~Widget23130(); };
Widget23130::~Widget23130() {}
