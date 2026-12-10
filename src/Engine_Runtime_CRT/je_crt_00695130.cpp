// Function: je_crt_00695130
// Address:  0x00695130 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:28:43.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695130
/*
 * Notes:
 * CResHelperScript::`scalar deleting destructor' destroys a script-subsystem resource helper (vtable at offset +0x00, m_bAutoRequest at +0x04, CRes* m_pRes at +0x08) and frees the object allocation when the scalar delete flag bit is set.
 * 
 * Algorithm: sets the CResHelperScript vtable pointer at [esi]. When m_pRes is non-null, if m_bAutoRequest is non-zero, invokes m_pRes->CancelRequest() and zeroes m_bAutoRequest. It then notifies g_pExoResMan->ReleaseResObject(m_pRes); if the returned reference count is 0, deletes m_pRes via virtual vtable[0](1) and sets m_pRes = 0. Lastly, tests bit 0 of the deleting flags parameter, calling operator delete(this) if set, and returns this in eax.
 * 
 * Under MSVC 7.1 /O2, checking m_bAutoRequest via local/member load reproduces all 32 instructions of the compiler-generated scalar deleting destructor with zero stack delta.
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

class CResHelperScript {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    CResHelperScript();
    virtual ~CResHelperScript();
};

CResHelperScript::CResHelperScript() {
}

CResHelperScript::~CResHelperScript() {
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
