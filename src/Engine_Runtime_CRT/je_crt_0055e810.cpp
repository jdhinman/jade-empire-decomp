// Function: je_crt_0055e810
// Address:  0x0055e810 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:39:15.928Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e810
/*
 * Notes:
 * Panel5e810 destructor tears down three 0x1f0-byte widgets at +0x4b4, +0x2c4, and +0xd4, then the 0xd4-byte panel base. The body is empty. This is the standard BioWare panel layout of base plus three identical controls. Modders should keep the 0x1f0 stride; many screens share that widget size. EH states 2,1,0 correspond to the three widgets in reverse declaration order. Changing the base size from 0xd4 would shift every child and break the matching constructor as well as this destructor.
 */

class Base_Panel5e810 { public: char data[0xd4]; ~Base_Panel5e810(); };
class M0_Panel5e810 { public: char data[0x1f0]; ~M0_Panel5e810(); };
class M1_Panel5e810 { public: char data[0x1f0]; ~M1_Panel5e810(); };
class M2_Panel5e810 { public: char data[0x1f0]; ~M2_Panel5e810(); };
class Panel5e810 : public Base_Panel5e810 { public:
    M0_Panel5e810 m0;
    M1_Panel5e810 m1;
    M2_Panel5e810 m2;
    ~Panel5e810(); };
Panel5e810::~Panel5e810() {}
