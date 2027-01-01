// Function: je_crt_0054fb20
// Address:  0x0054fb20 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:50:47.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fb20
/*
 * Notes:
 * Compiler-generated destructor for a GUI/panel object. this is in ECX, no stack args, plain ret. The body is empty; MSVC emits an SEH frame and destroys four identical child widgets in reverse construction order at this+0x6a4, +0x4b4, +0x2c4 and +0xd4, then the 0xd4-byte base subobject. Each child is 0x1f0 bytes, the same widget size seen on nearby panels. EH states run 3,2,1,0,-1 so a throw in a later member dtor still unwinds earlier members. Callers go through the scalar deleting destructor at 0x0054fb00. Modders who replace this panel must keep the four child offsets and the base size, otherwise sibling methods that index +0xd4-family fields will desync. No heap free happens here; lifetime of the panel allocation is owned by the deleting destructor.
 */

class Base_Panel4fb20 { public: char data[0xd4]; ~Base_Panel4fb20(); };
class M0_Panel4fb20 { public: char data[0x1f0]; ~M0_Panel4fb20(); };
class M1_Panel4fb20 { public: char data[0x1f0]; ~M1_Panel4fb20(); };
class M2_Panel4fb20 { public: char data[0x1f0]; ~M2_Panel4fb20(); };
class M3_Panel4fb20 { public: char data[0x1f0]; ~M3_Panel4fb20(); };
class Panel4fb20 : public Base_Panel4fb20 { public:
    M0_Panel4fb20 m0;
    M1_Panel4fb20 m1;
    M2_Panel4fb20 m2;
    M3_Panel4fb20 m3;
    ~Panel4fb20(); };
Panel4fb20::~Panel4fb20() {}
