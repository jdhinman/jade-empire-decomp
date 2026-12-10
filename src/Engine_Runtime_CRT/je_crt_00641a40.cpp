// Function: je_crt_00641a40
// Address:  0x00641a40 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:47:23.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641a40
/*
 * Notes:
 * CResHelperMaterial::~CResHelperMaterial (compiled as the virtual scalar deleting destructor) tears down a material resource helper wrapper object and cleanly releases its associated Aurora resource handle. Fields: vtable pointer at offset 0x0, m_bServiced flag at offset 0x4 indicating whether an asynchronous request is currently active, and CRes* m_pRes at offset 0x8. After restoring the class vtable pointer, the destructor checks whether m_pRes is non-null. If an active request is marked by m_bServiced != 0, it calls m_pRes->CancelRequest() and clears m_bServiced to 0. Next, it calls g_pExoResMan->ReleaseResObject(m_pRes); when the resource manager reports that the resource is no longer owned elsewhere (returns 0), the destructor deletes m_pRes through its virtual deleting destructor and nulls m_pRes. Finally, the MSVC scalar deleting destructor wrapper checks bit 0 of the hidden flags parameter and invokes global operator delete(this) when heap deallocation is requested, returning this in eax.
 */

struct CRes {
    virtual ~CRes();
    void CancelRequest();
};

struct CExoResMan {
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CResHelperMaterial {
    int m_bServiced;
    CRes* m_pRes;

    virtual ~CResHelperMaterial();
};

CResHelperMaterial::~CResHelperMaterial() {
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
