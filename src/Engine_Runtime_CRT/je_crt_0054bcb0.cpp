// Function: je_crt_0054bcb0
// Address:  0x0054bcb0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:58.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054bcb0
/*
 * Notes:
 * This complete destructor releases an object composed of two packed 12-byte CExoString members at +0x00 and +0x0c. Because the destructor body is empty, MSVC emits only the EH frame and the two member destructor calls in reverse declaration order: +0x0c first under EH state 0, then +0x00 under state -1. Each string destructor frees the heap buffer when the pointer is non-null, so destroying an already-cleared object is safe. The listed caller is the matching constructor/cleanup path for this pair. Mods that insert a field between the two strings must update both offsets; the second lea is hardcoded as +0xc. Do not reorder the members unless every constructor and serializer is updated too. Thiscall destructor, this in ECX, no stack args, plain ret. The 12-byte stride is the standard Jade Empire CExoString layout: pointer, length, allocated.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Obj54bcb0 {
    CExoString m_a;
    CExoString m_b;
    ~Obj54bcb0();
};
Obj54bcb0::~Obj54bcb0() {}
