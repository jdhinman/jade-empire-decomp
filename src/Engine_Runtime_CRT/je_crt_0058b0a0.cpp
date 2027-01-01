// Function: je_crt_0058b0a0
// Address:  0x0058b0a0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:50:49.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b0a0
/*
 * Notes:
 * Panel destructor with an empty C++ body. ECX holds this. Four child widgets of size 0x1f0 sit at +0xd4, +0x2c4, +0x4b4 and +0x6a4 on a 0xd4-byte base. Destruction walks those children backward under EH states 3 through 0, then destroys the base. Caller 0x0058b080 is the scalar deleting destructor. Layout matches other four-slot panels; mods that insert fields must keep child alignment or later GUI code that hardcodes these offsets will break. No return value and no extra stores beyond the unwind bookkeeping.
 */

class Base_Panel58b0a0 { public: char data[0xd4]; ~Base_Panel58b0a0(); };
class M0_Panel58b0a0 { public: char data[0x1f0]; ~M0_Panel58b0a0(); };
class M1_Panel58b0a0 { public: char data[0x1f0]; ~M1_Panel58b0a0(); };
class M2_Panel58b0a0 { public: char data[0x1f0]; ~M2_Panel58b0a0(); };
class M3_Panel58b0a0 { public: char data[0x1f0]; ~M3_Panel58b0a0(); };
class Panel58b0a0 : public Base_Panel58b0a0 { public:
    M0_Panel58b0a0 m0;
    M1_Panel58b0a0 m1;
    M2_Panel58b0a0 m2;
    M3_Panel58b0a0 m3;
    ~Panel58b0a0(); };
Panel58b0a0::~Panel58b0a0() {}
