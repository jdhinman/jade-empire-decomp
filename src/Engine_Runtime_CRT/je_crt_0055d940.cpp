// Function: je_crt_0055d940
// Address:  0x0055d940 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:14.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d940
/*
 * Notes:
 * Default constructor for a resource wrapper object. It constructs a 12-byte CExoString at offset +0x08 and a 16-byte resource reference at +0x1C, then zeros six dwords at +0x30, +0x34, +0x38, +0x40, +0x44, and +0x48. Fields +0x00, +0x04, +0x14, +0x18, +0x2C, and +0x3C are intentionally left uninitialized by this constructor. The EH frame exists because the string member has a destructor; if the resref constructor throws, the runtime destroys the string. The constructor returns this in EAX. Callers allocate this wrapper and then fill the unset fields. Modders must not assume +0x3C is zero after construction. The resref constructor is treated as trivial for EH, so only the string advances the unwind state.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    CExoString();
    ~CExoString();
};

class CResRef16 {
public:
    CResRef16();
    unsigned char m_data[16];
};

class CResWrap5D940 {
public:
    unsigned int m_nField00;
    unsigned int m_nField04;
    CExoString m_sName;
    unsigned int m_nField14;
    unsigned int m_nField18;
    CResRef16 m_resRef;
    unsigned int m_nField2C;
    unsigned int m_nField30;
    unsigned int m_nField34;
    unsigned int m_nField38;
    unsigned int m_nField3C;
    unsigned int m_nField40;
    unsigned int m_nField44;
    unsigned int m_nField48;
    CResWrap5D940();
};

CResWrap5D940::CResWrap5D940() {
    m_nField30 = 0;
    m_nField34 = 0;
    m_nField38 = 0;
    m_nField40 = 0;
    m_nField44 = 0;
    m_nField48 = 0;
}
