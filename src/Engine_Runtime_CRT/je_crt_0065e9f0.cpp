// Function: je_crt_0065e9f0
// Address:  0x0065e9f0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:28:32.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e9f0
/*
 * Notes:
 * CResHelperBase::`scalar deleting destructor' tears down a resource-helper wrapper object (vtable at offset +0x00, m_bAutoRequest flag at +0x04, CRes* m_pRes pointer at +0x08) and optionally frees the object memory when invoked via delete.
 * 
 * Algorithm: restores the CResHelperBase vtable pointer at [esi]. If m_pRes is non-null, checks m_bAutoRequest; when non-zero, calls m_pRes->CancelRequest() and clears m_bAutoRequest to 0. Next, releases the resource reference through g_pExoResMan->ReleaseResObject(m_pRes); if ReleaseResObject returns 0 (last reference), deletes m_pRes via its virtual scalar deleting destructor (vtable[0](1)) if still non-null and clears m_pRes to 0. Finally, if bit 0 of the scalar deleting flag is set, calls operator delete(this) and returns this.
 * 
 * Under MSVC 7.1 /O2, defining virtual ~CResHelperBase() inline and invoking delete on a CResHelperBase* causes the compiler to emit the exact 31-instruction scalar deleting destructor with zero stack delta.
 */

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperBase {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    CResHelperBase();
    virtual ~CResHelperBase();
};

CResHelperBase::CResHelperBase() {
}

CResHelperBase::~CResHelperBase() {
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (g_pExoResMan->ReleaseResObject(m_pRes) == 0) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}
