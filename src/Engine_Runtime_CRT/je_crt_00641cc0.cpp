// Function: je_crt_00641cc0
// Address:  0x00641cc0 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:47:41.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641cc0
/*
 * Notes:
 * CResHelper::SetResRef (VA 0x00641CC0, __thiscall, 341 bytes) is the BioWare Aurora Engine CResHelper template instantiation for resource type 0x0BC2 (3010), managing reference-counted binding, release, and optional auto-request of a 0x34-byte CRes resource object via CExoResMan.
 * 
 * Parameters & Key Struct Fields:
 * - cNewResRef (const CResRef&): 16-byte target resource reference.
 * - bSetAutoRequest (int): If non-zero, sets m_bAutoRequest = 1 and invokes pRes->Request() (0x00656C40) on the newly bound resource.
 * - this+0x04 (int m_bAutoRequest): Tracks whether an active resource request needs CancelRequest() (0x00657890) before release.
 * - this+0x08 (CRes* m_pRes): Currently bound resource object (size 0x34, constructor 0x0064FC20, virtual destructor at vtable slot 0).
 * - this+0x0C (CResRef m_cResRef): Currently bound 16-byte resource reference.
 * - g_pExoResMan (0x0076AD7C): Global CExoResMan* supporting Free (0x00657DD0), GetResObject (0x006559C0), and SetResObject (0x00655A10).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if cNewResRef == m_cResRef (0x00654F60).
 * 2. If m_pRes is non-null and m_cResRef != "" (0x00654F00), cancels any auto-request, calls g_pExoResMan->Free(m_pRes), and if Free returns 0, deletes m_pRes via its scalar deleting destructor and nulls m_pRes.
 * 3. If cNewResRef == "" (0x00654FC0), nulls m_pRes, clears m_cResRef = "" (0x00655210), and returns.
 * 4. Queries g_pExoResMan->GetResObject(cNewResRef, 0x0BC2); on cache miss, allocates a new 0x34-byte CRes (ctor 0x0064FC20) and registers it via SetResObject.
 * 5. If pRes is non-null, stores m_pRes = pRes, optionally sets m_bAutoRequest = 1 and calls pRes->Request(), and assigns m_cResRef = cNewResRef (0x00655020).
 * 
 * Compiler Codegen:
 * Compiled with /G7 Pentium 4 tuning (mov eax, [reg+off]; test eax, eax instead of cmp [reg+off], 0), reserving two 16-byte by-value CResRef return temporaries plus a 4-byte saved &m_cResRef slot (0x24-byte local frame) with SEH around new CRes().
 */

class CResRef {
public:
    char m_resRef[16];

    int operator==(const CResRef& cOther) const;
    int operator==(const char* szOther) const;
    int operator!=(const char* szOther) const;
    CResRef operator=(const char* szOther);
    CResRef operator=(const CResRef& cOther);
};

class CRes {
public:
    unsigned char m_pad04[0x30]; // total size 0x34 with vptr

    CRes();
    virtual ~CRes();
    void CancelRequest();
    void Request();
};

class CExoResMan {
public:
    int Free(CRes* pRes);
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    void* m_vtable;        // 0x00
    int m_bAutoRequest;    // 0x04
    CRes* m_pRes;          // 0x08
    CResRef m_cResRef;     // 0x0c

    void SetResRef(const CResRef& cNewResRef, int bSetAutoRequest);
};

void CResHelper::SetResRef(const CResRef& cNewResRef, int bSetAutoRequest) {
    if (cNewResRef == m_cResRef) {
        return;
    }

    if (m_pRes != 0 && m_cResRef != "") {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->Free(m_pRes)) {
            if (m_pRes != 0) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }

    if (cNewResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CRes* pRes = g_pExoResMan->GetResObject(cNewResRef, 0xbc2);
    if (pRes == 0) {
        pRes = new CRes();
        g_pExoResMan->SetResObject(cNewResRef, 0xbc2, pRes);
    }

    if (pRes != 0) {
        m_pRes = pRes;
        if (bSetAutoRequest != 0) {
            m_bAutoRequest = 1;
            pRes->Request();
        }
        m_cResRef = cNewResRef;
    }
}
