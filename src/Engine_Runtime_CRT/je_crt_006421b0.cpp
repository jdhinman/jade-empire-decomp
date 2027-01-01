// Function: je_crt_006421b0
// Address:  0x006421b0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:12.255Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006421b0
/*
 * Notes:
 * This constructor builds the derived resource helper whose SetResRef is at 0x00641e70. The object layout is the standard helper layout plus a derived flag at +0x1c. Construction writes the base vtable, constructs the embedded resref, assigns an empty name through the assignment operator that returns a 16-byte temporary, clears the resource pointer and auto-request flag, writes the derived vtable, clears +0x1c, and calls SetResRef. The caller passes the resref by value as four dwords followed by the flag, and the function returns this in EAX with ret 0x14. The 0x14-byte local frame holds the saved this pointer and the assignment temporary. Mods that construct this helper from script or renderer code must keep that argument layout. If SetResRef throws, the SEH handler runs the base destructor using the saved this slot.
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
class Helper6421b0 : public CResHelperBase {
public:
    unsigned m_bFlag;
    Helper6421b0(ResRefArg resRef, unsigned bAutoRequest);
    virtual ~Helper6421b0();
    void SetResRef(const ResRefArg& resRef, unsigned bAutoRequest);
};
Helper6421b0::Helper6421b0(ResRefArg resRef, unsigned bAutoRequest)
    : CResHelperBase()
{
    m_bFlag = 0;
    SetResRef(resRef, bAutoRequest);
}
