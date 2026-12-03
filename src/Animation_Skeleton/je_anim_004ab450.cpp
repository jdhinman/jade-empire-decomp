// Function: je_anim_004ab450
// Address:  0x004ab450 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:48:13.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ab450
/*
 * Notes:
 * CAnimResWrapper::EnsureLoaded implements the standard Aurora resource cache lookup-or-create pattern for animation resources of type 0xbce. It constructs a local 16-byte CResRef from the embedded CExoString name at offset +0x3d0 (m_sName.CStr()) and queries g_pExoResMan->GetResource(resRef, 0xbce), storing the result at +0x3cc (m_pRes). If the resource is not yet cached, it heap-allocates a 0xdc-byte CResBCE object under an EH guard (state 0), writes a 4-byte resource tag into offset +0x8d via strncpy, constructs a second CResRef from m_sName.CStr(), and registers the new resource via g_pExoResMan->AddResource(resRef2, 0xbce, m_pRes). Finally, it increments the resource reference count by calling virtual slot +0x04 (AddRef). Modders intercepting type-0xbce animation loads can hook GetResource or AddResource here.
 */

#include <string.h>

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* sz);
};

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    const char* CStr();
};

class CResBCE {
public:
    uint8_t m_pad04[0x89];
    char m_tag[4];
    uint8_t m_pad91[0x4b];

    CResBCE();
    virtual void V0();
    virtual void AddRef();
};

class CExoResMan {
public:
    CResBCE* GetResource(const CResRef& resRef, uint32_t nType);
    void AddResource(const CResRef& resRef, uint32_t nType, CResBCE* pRes);
};

extern CExoResMan* g_pExoResMan;

class CAnimResWrapper {
public:
    uint8_t m_pad00[0x3cc];
    CResBCE* m_pRes;
    CExoString m_sName;

    void EnsureLoaded();
};

void CAnimResWrapper::EnsureLoaded() {
    CResRef resRef(m_sName.CStr());
    m_pRes = g_pExoResMan->GetResource(resRef, 0xbce);
    if (!m_pRes) {
        m_pRes = new CResBCE();
        strncpy(m_pRes->m_tag, "TAG ", 4);
        CResRef resRef2(m_sName.CStr());
        g_pExoResMan->AddResource(resRef2, 0xbce, m_pRes);
    }
    m_pRes->AddRef();
}
