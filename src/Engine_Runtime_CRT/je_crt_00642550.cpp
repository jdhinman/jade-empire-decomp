// Function: je_crt_00642550
// Address:  0x00642550 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:13.995Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642550
/*
 * Notes:
 * This constructor is the 0x00642550 instantiation of the derived Aurora resource helper. It uses the same 0x20-byte layout as the neighboring helpers: vtable, auto-request flag, resource pointer, 16-byte resref, and derived flag at +0x1c. The inlined base constructor leaves the resref empty and the resource pointer null. The derived body writes the derived vtable, zeros +0x1c, and calls SetResRef at 0x00642390 with a pointer to the by-value resref argument and the auto-request flag. The function is thiscall, returns this in EAX, and cleans 0x14 bytes of arguments. The SEH frame is required because the base class destructor is virtual. Mods that allocate these helpers on the heap should use the matching deleting destructor for the same instantiation, and should not assume the derived flag remains zero after SetResRef if that method sets it.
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
class Helper642550 : public CResHelperBase {
public:
    unsigned m_bFlag;
    Helper642550(ResRefArg resRef, unsigned bAutoRequest);
    virtual ~Helper642550();
    void SetResRef(const ResRefArg& resRef, unsigned bAutoRequest);
};
Helper642550::Helper642550(ResRefArg resRef, unsigned bAutoRequest)
    : CResHelperBase()
{
    m_bFlag = 0;
    SetResRef(resRef, bAutoRequest);
}
