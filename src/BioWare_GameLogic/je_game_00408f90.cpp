// Function: je_game_00408f90
// Address:  0x00408f90 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:55.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408f90
/*
 * Notes:
 * Game object method that stores a name string. The argument is a 12-byte CExoString passed by value (ret 0xc). The method calls CStr (0x00653f10) on that argument, copies the NUL-terminated bytes into the inline buffer at this+0xec34, then destroys the by-value string with 0x005a1a50. EH state 0 covers the copy so a throw still destroys the argument. Caller 0x0058cfb0 supplies the string. The destination is an inline character buffer, not a CExoString, so the copy is a raw strcpy and will overflow if the source is longer than the buffer the original layout reserved. Mods writing names should keep the +0xec34 offset and ensure the source C string is valid. Unused stack arguments are not present; all three dwords of the by-value string are the cleanup size.
 */

class CExoString_00408f90 {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    const char* CStr();
    ~CExoString_00408f90();
};
class Cls_00408f90 {
public:
    unsigned char pad[0xec34];
    char m_szName[1];
    void SetName(CExoString_00408f90 s);
};
void Cls_00408f90::SetName(CExoString_00408f90 s) {
    const char* src = s.CStr();
    char* dst = m_szName;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c);
}
