// Function: je_crt_005545d0
// Address:  0x005545d0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:50:48.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005545d0
/*
 * Notes:
 * Empty destructor of a four-widget panel. this in ECX, ret with no stack cleanup. SEH frame protects reverse destruction of members at +0x6a4, +0x4b4, +0x2c4, +0xd4, then the base at +0. Each member occupies 0x1f0 bytes and shares the same destructor callee, so they are the same widget type. The deleting destructor lives at the caller 0x005545b0. When editing this UI object, preserve the 0xd4/0x1f0 layout; changing child size shifts every later field. The destructor itself writes no gameplay flags and only runs child cleanup.
 */

class Base_Panel545d0 { public: char data[0xd4]; ~Base_Panel545d0(); };
class M0_Panel545d0 { public: char data[0x1f0]; ~M0_Panel545d0(); };
class M1_Panel545d0 { public: char data[0x1f0]; ~M1_Panel545d0(); };
class M2_Panel545d0 { public: char data[0x1f0]; ~M2_Panel545d0(); };
class M3_Panel545d0 { public: char data[0x1f0]; ~M3_Panel545d0(); };
class Panel545d0 : public Base_Panel545d0 { public:
    M0_Panel545d0 m0;
    M1_Panel545d0 m1;
    M2_Panel545d0 m2;
    M3_Panel545d0 m3;
    ~Panel545d0(); };
Panel545d0::~Panel545d0() {}
