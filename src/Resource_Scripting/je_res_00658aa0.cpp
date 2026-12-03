// Function: je_res_00658aa0
// Address:  0x00658aa0 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:39:13.421Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658aa0
/*
 * Notes:
 * Constructor for the multiply-inherited resource wrapper class (paired with destructor je_res_006599a0) taking a 16-byte CResRef by value and an integer flags argument. It first runs the inlined CResBase constructor: installing the CResBase vtable at +0x00, constructing the embedded 16-byte CResRef at +0x0c, clearing m_pData08 (+0x08) to null, assigning an empty string to m_resRef0C via BioWare by-value CResRef::operator= (using 16 bytes of hidden sret stack space), zeroing m_bLoaded04 (+0x04), and entering SEH state 0. It then initializes CInterfaceBase (+0x1c, SEH state 1), installs both derived vtables at +0x00 and +0x1c, constructs the three members at +0x20 (SEH state 2), +0x64 (SEH state 3), and +0x70 (SEH state 4), and finally calls Init() and Load(resRef, nFlags) before returning this.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CResRef {
public:
    CResRef();
    CResRef operator=(const char* szName);
    uint32_t m_a[4];
};

class CResBase {
public:
    int32_t m_bLoaded04;
    void* m_pData08;
    CResRef m_resRef0C;

    CResBase() {
        m_pData08 = 0;
        m_resRef0C = "";
        m_bLoaded04 = 0;
    }
    virtual ~CResBase();
};

class CInterfaceBase {
public:
    virtual ~CInterfaceBase();
};

class CSubObj44 {
public:
    CSubObj44();
    ~CSubObj44();
    uint8_t m_pad00[0x44];
};

class CExoString {
public:
    CExoString();
    ~CExoString();
    uint32_t m_a, m_b, m_c;
};

class CResDerived : public CResBase, public CInterfaceBase {
public:
    CSubObj44 m_sub20;
    CExoString m_s64;
    CExoString m_s70;

    void Init();
    void Load(const CResRef& resRef, int32_t nFlags);
    CResDerived(CResRef resRef, int32_t nFlags);
};

CResDerived::CResDerived(CResRef resRef, int32_t nFlags) {
    Init();
    Load(resRef, nFlags);
}
