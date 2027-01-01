// Function: je_game_00590d00
// Address:  0x00590d00 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:50:50.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00590d00
/*
 * Notes:
 * Destructor of a composite game/UI object. this in ECX, empty body, SEH-protected reverse destruction: member at +0x84c, then two 0x2c4-byte children at +0x588 and +0x2c4, then a 0x1f0-byte child at +0xd4, then the 0xd4-byte base. The 0x2c4 children match the previously matched three-member widget size. Caller 0x00590ce0 is the deleting destructor. Mods that resize any child must update every later offset; +0x84c is especially sensitive because it is the last constructed member. The last member size is not constrained by this destructor beyond sitting at +0x84c.
 */

class Base_Panel590d00 { public: char data[0xd4]; ~Base_Panel590d00(); };
class M0_Panel590d00 { public: char data[0x1f0]; ~M0_Panel590d00(); };
class M1_Panel590d00 { public: char data[0x2c4]; ~M1_Panel590d00(); };
class M2_Panel590d00 { public: char data[0x2c4]; ~M2_Panel590d00(); };
class M3_Panel590d00 { public: char data[4]; ~M3_Panel590d00(); };
class Panel590d00 : public Base_Panel590d00 { public:
    M0_Panel590d00 m0;
    M1_Panel590d00 m1;
    M2_Panel590d00 m2;
    M3_Panel590d00 m3;
    ~Panel590d00(); };
Panel590d00::~Panel590d00() {}
