// Function: je_res_0064ffe0
// Address:  0x0064ffe0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:16.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ffe0
/*
 * Notes:
 * This Resource_Scripting constructor builds a derived resource helper from a C string name and an auto-request flag. The object layout matches the CRT helpers: vtable at +0x00, auto-request at +0x04, resource pointer at +0x08, 16-byte resref at +0x0c, and a derived flag at +0x1c. The inlined base constructor default-constructs the resref and assigns an empty name, then the derived body clears +0x1c and calls SetResRef with the original name pointer and flag. Unlike the CRT helpers, the arguments are two dwords, so the function ends with ret 8 and returns this in EAX. The SEH frame still exists because the base destructor is virtual. Mods that construct this helper must pass a stable name pointer; SetResRef copies the name into the embedded resref. A null name is forwarded unchanged, so callers should not assume the constructor substitutes an empty string beyond the base empty assignment.
 */

struct ResRefData {
    unsigned words[4];
    ResRefData();
    ResRefData operator=(const char* name);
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
class Helper64ffe0 : public CResHelperBase {
public:
    unsigned m_bFlag;
    Helper64ffe0(const char* name, unsigned bAutoRequest);
    virtual ~Helper64ffe0();
    void SetResRef(const char* name, unsigned bAutoRequest);
};
Helper64ffe0::Helper64ffe0(const char* name, unsigned bAutoRequest)
    : CResHelperBase()
{
    m_bFlag = 0;
    SetResRef(name, bAutoRequest);
}
