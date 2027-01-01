// Function: je_crt_00554310
// Address:  0x00554310 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:39:14.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554310
/*
 * Notes:
 * Panel54310 destructor unwinds a 0xd4-byte GUI base plus three children at +0xd4, +0x300, and +0x4f0. The first child is 0x22c bytes and the later two are 0x1f0-byte widgets. The destructor body is empty; EH states 2,1,0 track the three members. Modders adding controls must append after the last child so these offsets stay stable. The scalar deleting destructor at the caller depends on this complete-object destructor. Reordering children would change both the unwind path and any code that addresses those slots by offset.
 */

class Base_Panel54310 { public: char data[0xd4]; ~Base_Panel54310(); };
class M0_Panel54310 { public: char data[0x22c]; ~M0_Panel54310(); };
class M1_Panel54310 { public: char data[0x1f0]; ~M1_Panel54310(); };
class M2_Panel54310 { public: char data[0x1f0]; ~M2_Panel54310(); };
class Panel54310 : public Base_Panel54310 { public:
    M0_Panel54310 m0;
    M1_Panel54310 m1;
    M2_Panel54310 m2;
    ~Panel54310(); };
Panel54310::~Panel54310() {}
