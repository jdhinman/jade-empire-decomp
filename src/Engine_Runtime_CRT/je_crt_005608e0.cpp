// Function: je_crt_005608e0
// Address:  0x005608e0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:39:17.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005608e0
/*
 * Notes:
 * Panel608e0 destructor destroys two 0x1f0-byte widgets at +0x810 and +0x620, then a larger 0x54c-byte child at +0xd4, then the 0xd4-byte base. The body is empty and EH states run 2,1,0. The 0x54c child matches other CRT list/panel composites. Modders must preserve +0xd4/+0x620/+0x810; those offsets are also used by the panel constructor and event handlers. Appending fields after +0x810 is safer than inserting between children. The deleting-destructor wrapper for this panel calls this complete destructor before optionally freeing the heap block.
 */

class Base_Panel608e0 { public: char data[0xd4]; ~Base_Panel608e0(); };
class M0_Panel608e0 { public: char data[0x54c]; ~M0_Panel608e0(); };
class M1_Panel608e0 { public: char data[0x1f0]; ~M1_Panel608e0(); };
class M2_Panel608e0 { public: char data[0x1f0]; ~M2_Panel608e0(); };
class Panel608e0 : public Base_Panel608e0 { public:
    M0_Panel608e0 m0;
    M1_Panel608e0 m1;
    M2_Panel608e0 m2;
    ~Panel608e0(); };
Panel608e0::~Panel608e0() {}
