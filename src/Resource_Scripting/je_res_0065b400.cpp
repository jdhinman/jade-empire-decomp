// Function: je_res_0065b400
// Address:  0x0065b400 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:17.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b400
/*
 * Notes:
 * Default constructor for a localized-string object laid out as two consecutive 12-byte string members. The first member at +0x00 is default-constructed, the EH state advances to 0, then the second member at +0x0c is default-constructed. The constructor returns this in EAX. If the second construction throws, unwind destroys the first string. Both members start empty until later assignment. The extra string at +0x0c is part of the loc-string payload used when a StrRef is absent or when a raw override is stored beside the base text. Mods that subclass or embed this object must keep the 24-byte size and the two-string layout, because copy and destroy paths walk both members. Construction does not set a StrRef; callers that need a talk-table id write it after this constructor returns. The local BioStr type stands in for the engine CExoString layout of pointer, length, and tag.
 */

#include "je_common.h"
struct BioStr {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    BioStr();
    ~BioStr();
};
struct CExoLocString {
    BioStr m_sBase;
    BioStr m_sExtra;
    CExoLocString();
};
CExoLocString::CExoLocString() {
}
