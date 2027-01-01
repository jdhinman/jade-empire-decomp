// Function: je_crt_00642090
// Address:  0x00642090 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:10.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642090
/*
 * Notes:
 * This constructor instantiates a derived Aurora resource helper whose SetResRef implementation lives at 0x00641cc0. Layout matches the rest of the family: vtable, auto-request dword, resource pointer, 16-byte resref, and a derived flag at +0x1c that starts at zero. The base constructor is inlined, so the listing shows the base vtable store, the resref default constructor, the empty-name assignment, and the two clears before the derived vtable is written. SetResRef then receives the address of the by-value resref argument and the flag. ABI is thiscall, ret 0x14, this returned in EAX. Because the base destructor is virtual, MSVC emits an SEH frame and saves this for the unwind funclet. Mods that hook construction should preserve the by-value resref convention and the +0x1c clear, otherwise later helper methods that test that flag will see uninitialized state.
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
class Helper642090 : public CResHelperBase {
public:
    unsigned m_bFlag;
    Helper642090(ResRefArg resRef, unsigned bAutoRequest);
    virtual ~Helper642090();
    void SetResRef(const ResRefArg& resRef, unsigned bAutoRequest);
};
Helper642090::Helper642090(ResRefArg resRef, unsigned bAutoRequest)
    : CResHelperBase()
{
    m_bFlag = 0;
    SetResRef(resRef, bAutoRequest);
}
