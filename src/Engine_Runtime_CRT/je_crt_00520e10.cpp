// Function: je_crt_00520e10
// Address:  0x00520e10 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:39:12.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520e10
/*
 * Notes:
 * Widget20e10 destructor is empty and exists to unwind three members at +0x210, +0x178, and +0xb4 before a 0xb4-byte base. The first member is 0xc4 bytes; the next two occupy the remaining span through +0x210 and beyond. EH states count down 2,1,0 as each member is destroyed. Modders must preserve these offsets because sibling constructors and deleting-destructor wrappers assume the same layout. Changing member order would reverse the unwind sequence and desynchronize exception cleanup. This control is embedded by larger CRT panel objects.
 */

class Base_Widget20e10 { public: char data[0xb4]; ~Base_Widget20e10(); };
class M0_Widget20e10 { public: char data[0xc4]; ~M0_Widget20e10(); };
class M1_Widget20e10 { public: char data[0x98]; ~M1_Widget20e10(); };
class M2_Widget20e10 { public: char data[0x98]; ~M2_Widget20e10(); };
class Widget20e10 : public Base_Widget20e10 { public:
    M0_Widget20e10 m0;
    M1_Widget20e10 m1;
    M2_Widget20e10 m2;
    ~Widget20e10(); };
Widget20e10::~Widget20e10() {}
