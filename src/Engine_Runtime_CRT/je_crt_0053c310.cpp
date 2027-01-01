// Function: je_crt_0053c310
// Address:  0x0053c310 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:20.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c310
/*
 * Notes:
 * This is an empty destructor whose generated body destroys three members and a base in reverse construction order. The member at +0x60 is destroyed first under EH state 2, then the member at +0x54 under state 1, then the member at +0x0c under state 0, and finally the 12-byte base. The derived destructor body itself is empty; all calls come from compiler-generated member teardown. The function is thiscall with a plain ret and an SEH frame. Modders adding fields must preserve these four destructor-bearing subobjects and their offsets, because the unwind table is built from that layout.
 */

class Base0053c310 {
public:
    ~Base0053c310();
    unsigned char pad[12];
};
class Mem0c_0053c310 {
public:
    ~Mem0c_0053c310();
    unsigned char pad[0x54 - 0x0c];
};
class Mem54_0053c310 {
public:
    ~Mem54_0053c310();
    unsigned char pad[0x60 - 0x54];
};
class Mem60_0053c310 {
public:
    ~Mem60_0053c310();
};
class Cls0053c310 : public Base0053c310 {
public:
    Mem0c_0053c310 m0c;
    Mem54_0053c310 m54;
    Mem60_0053c310 m60;
    ~Cls0053c310();
};
Cls0053c310::~Cls0053c310() {}
