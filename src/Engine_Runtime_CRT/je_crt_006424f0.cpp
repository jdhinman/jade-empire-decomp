// Function: je_crt_006424f0
// Address:  0x006424f0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:29:53.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006424f0
/*
 * Notes:
 * CResHelperAnimation::~CResHelperAnimation (compiled as the virtual scalar deleting destructor) tears down a animation resource helper wrapper object and releases its owned Aurora resource handle. Fields: vtable pointer at offset 0x0, m_bServiced active-request flag at offset 0x4, and CRes* m_pRes at offset 0x8. After restoring the class vtable pointer, if m_pRes is non-null and m_bServiced is non-zero, it cancels the pending asynchronous request via m_pRes->CancelRequest() and clears m_bServiced. It then invokes g_pExoResMan->ReleaseResObject(m_pRes); if the resource manager returns 0 (no remaining external references), the destructor deletes m_pRes through its virtual deleting destructor and nulls m_pRes. Finally, the MSVC scalar deleting destructor wrapper checks bit 0 of the hidden flags argument, calling global operator delete(this) when set and returning this in eax.
 */

struct CRes {
    virtual ~CRes();
    void CancelRequest();
};

struct CExoResMan {
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CResHelperAnimation {
    int m_bServiced;
    CRes* m_pRes;

    virtual ~CResHelperAnimation();
};

CResHelperAnimation::~CResHelperAnimation() {
    if (m_pRes != 0) {
        if (m_bServiced != 0) {
            m_pRes->CancelRequest();
            m_bServiced = 0;
        }
        if (g_pExoResMan->ReleaseResObject(m_pRes) == 0) {
            if (m_pRes != 0) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }
}
