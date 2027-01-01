// Function: je_crt_00641aa0
// Address:  0x00641aa0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:09.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641aa0
/*
 * Notes:
 * This is another derived CResHelper constructor in the same family as 0x00641100 and 0x00641770. Object layout is vtable +0x00, auto-request flag +0x04, resource pointer +0x08, 16-byte resref +0x0c, and derived flag +0x1c. Construction inlines the base helper: default resref, assign empty name, clear pointer and auto-request. The derived body then clears +0x1c and binds the caller resref through SetResRef. Arguments are a 16-byte resref by value plus a 4-byte flag, cleaned up with ret 0x14, and this is returned in EAX. The SEH frame protects the base destructor if SetResRef throws. Mods should treat each helper instantiation as a distinct vtable even though the constructor bodies are identical, and must not pass the resref by pointer.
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
class Helper641aa0 : public CResHelperBase {
public:
    unsigned m_bFlag;
    Helper641aa0(ResRefArg resRef, unsigned bAutoRequest);
    virtual ~Helper641aa0();
    void SetResRef(const ResRefArg& resRef, unsigned bAutoRequest);
};
Helper641aa0::Helper641aa0(ResRefArg resRef, unsigned bAutoRequest)
    : CResHelperBase()
{
    m_bFlag = 0;
    SetResRef(resRef, bAutoRequest);
}
