// Function: je_crt_00538800
// Address:  0x00538800 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:48.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538800
/*
 * Notes:
 * Complete destructor for an object whose first 12 bytes are a header or vtable-sized prefix, followed by two packed CExoString members at +0x0c and +0x18. Empty destructor body, reverse destruction: +0x18 first, then +0x0c. The 12-byte prefix is not torn down here, so if it holds a vtable or owned pointer some other path is responsible. This layout is a common GUI/control pattern where the control header is 0xc bytes and two strings follow. Mods that add a field between the strings must update the second lea. Thiscall destructor, this in ECX, plain ret. Both strings are 12-byte CExoString objects using the shared free helper.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Obj538800 {
    char m_lead[0xc];
    CExoString m_a;
    CExoString m_b;
    ~Obj538800();
};
Obj538800::~Obj538800() {}
