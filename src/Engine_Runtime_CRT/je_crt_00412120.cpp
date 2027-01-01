// Function: je_crt_00412120
// Address:  0x00412120 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:19.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00412120
/*
 * Notes:
 * Constructor for an object whose first member is a 12-byte engine string. It default-constructs the string under an EH frame, then assigns the empty string literal so the name is a valid empty buffer rather than a null pointer. The assignment helper is 0x006537b0. The constructor returns this in EAX. If assignment throws, unwind destroys the string member. Callers that immediately overwrite the name still pay for the empty-string assign. Mods that want a non-empty default can change the literal, but every constructed instance will copy that text. Because the member destructor is non-trivial, stack instances of this object must be destroyed on every path; the EH frame exists so a throw during assign does not leak the string buffer. The object size beyond the 12-byte string is unused by this constructor. BioStr matches the CExoString layout of pointer, allocated length, and tag.
 */

#include "je_common.h"
struct BioStr {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    BioStr();
    ~BioStr();
    BioStr& Assign(const char* s);
};
struct CNamedThing {
    BioStr m_sName;
    CNamedThing();
};
CNamedThing::CNamedThing() {
    m_sName.Assign("");
}
