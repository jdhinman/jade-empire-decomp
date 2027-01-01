// Function: je_crt_00538850
// Address:  0x00538850 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:14.086Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538850
/*
 * Notes:
 * Default constructor for a derived animation or UI object. It first runs the base constructor, which initializes the shared prefix including the packed flag word at +0x38. The derived constructor then clears bits 3, 4, and 5 of that flag word and sets bit 2, leaving the other bits unchanged. It installs the derived vtable, clears the dword at +0x98, and calls InitDerived to finish subclass setup. The EH frame exists because the base has a destructor; if InitDerived throws, the runtime destroys the base. The constructor returns this in EAX. Callers include several panel and animation setup paths. Modders who change the flag layout must preserve the 0xFFFFFFC7 mask and the OR with 4, because later code tests those bits to distinguish this subclass from the base.
 */

class CAnimBase38850 {
public:
    CAnimBase38850();
    virtual ~CAnimBase38850();
    unsigned char m_pad04[0x34];
    unsigned int m_nFlags38;
};

class CAnimDerived38850 : public CAnimBase38850 {
public:
    unsigned char m_pad3C[0x5c];
    unsigned int m_nField98;
    CAnimDerived38850();
    void InitDerived();
};

CAnimDerived38850::CAnimDerived38850() {
    m_nFlags38 = (m_nFlags38 & 0xffffffc7) | 4;
    m_nField98 = 0;
    InitDerived();
}
