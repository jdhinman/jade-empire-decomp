// Function: je_crt_00641100
// Address:  0x00641100 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:05.980Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641100
/*
 * Notes:
 * This constructor creates a derived Aurora resource helper. The object is 0x20 bytes: vtable at +0x00, auto-request flag at +0x04, resource pointer at +0x08, 16-byte resref at +0x0c, and a derived flag at +0x1c. The inlined base constructor writes the base vtable, default-constructs the resref, assigns an empty name, and clears +0x08 and +0x04. The derived constructor then writes the derived vtable, clears +0x1c, and calls SetResRef with the by-value resref and the auto-request flag. The resref is passed as four stack dwords plus the flag, so the function ends with ret 0x14 and returns this in EAX. The SEH frame exists because the base has a virtual destructor; if SetResRef throws, the base is unwound. Mods that construct this helper must pass a 16-byte resref by value, not a pointer, and should treat +0x1c as derived state that starts at zero.
 */

struct ResRefData {
    unsigned words[4];
    ResRefData();
    ResRefData operator=(const char* name);
};
struct ResRefArg {
    unsigned words[4];
};
class CResHelperBase {
public:
    unsigned m_bAutoRequest;
    void* m_pRes;
    ResRefData m_cResRef;
    CResHelperBase() {
        m_pRes = 0;
        m_cResRef = "";
        m_bAutoRequest = 0;
    }
    virtual ~CResHelperBase();
};
class Helper641100 : public CResHelperBase {
public:
    unsigned m_bFlag;
    Helper641100(ResRefArg resRef, unsigned bAutoRequest);
    virtual ~Helper641100();
    void SetResRef(const ResRefArg& resRef, unsigned bAutoRequest);
};
Helper641100::Helper641100(ResRefArg resRef, unsigned bAutoRequest)
    : CResHelperBase()
{
    m_bFlag = 0;
    SetResRef(resRef, bAutoRequest);
}
