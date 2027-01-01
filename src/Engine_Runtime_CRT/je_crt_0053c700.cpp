// Function: je_crt_0053c700
// Address:  0x0053c700 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:38.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c700
/*
 * Notes:
 * The constructor at 0x0053C700 default-constructs four engine string members on a CRT/UI object: at +0x00, +0x0C, +0x54 and +0x60. The body is empty; the compiler emits the four string constructors and returns this in EAX. SEH states advance after each successful member so a throwing later constructor unwinds the earlier strings. The caller at 0x0053DC30 uses this object as an embedded subobject. Modders changing string placement must keep the 12-byte string size and those offsets. The constructor is thiscall with a plain ret.
 */

#include "je_common.h"

class BioString {
public:
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    BioString();
    ~BioString();
};

class Obj53c700 {
public:
    BioString m_a;
    BioString m_b;
    char pad[0x54 - 0x18];
    BioString m_c;
    BioString m_d;
    Obj53c700();
};

Obj53c700::Obj53c700() {}
