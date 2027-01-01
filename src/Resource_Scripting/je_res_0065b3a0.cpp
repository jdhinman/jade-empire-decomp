// Function: je_res_0065b3a0
// Address:  0x0065b3a0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:14.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b3a0
/*
 * Notes:
 * Default constructor for a resource-side object that owns a 12-byte CExoString at offset +0x04 and a 32-bit field at +0x00. The string is default-constructed first, then the leading field is cleared to zero, then the string is assigned from a global default name. The EH frame exists because the string member has a non-trivial destructor and Assign can throw; if Assign fails, the runtime destroys the already-constructed string. The constructor returns this in EAX. Callers allocate or embed this object and then rely on the default name until a later setter replaces it. Modders changing the default name must keep the global a valid C string, because Assign copies from that pointer. Field +0x00 is not a vtable; this class is not polymorphic in this constructor.
 */

extern const char g_szDefaultName[];

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    CExoString();
    ~CExoString();
    void Assign(const char* s);
};

class CResNamedObj {
public:
    unsigned int m_nField0;
    CExoString m_sName;
    CResNamedObj();
};

CResNamedObj::CResNamedObj() {
    m_nField0 = 0;
    m_sName.Assign(g_szDefaultName);
}
