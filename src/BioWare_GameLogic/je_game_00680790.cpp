// Function: je_game_00680790
// Address:  0x00680790 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:49:45.307Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680790
/*
 * Notes:
 * CResHelperLTR::SetResRef (CResHelper<CResLTR, 0x07f4>::SetResRef) manages binding a letter-combination probability resource (RESTYPE_LTR, 0x07f4 / 2036) to a CResHelper instance in BioWare's Aurora resource subsystem.
 * 
 * Parameters & Layout:
 * - this (ECX): CResHelperLTR with vtable (+0x00), int m_bAutoRequest (+0x04), CResLTR* m_pRes (+0x08), and 16-byte CResRef m_cResRef (+0x0c).
 * - cResRef ([esp+4]): const CResRef& target resource reference.
 * - bAutoRequest ([esp+8]): non-zero to set m_bAutoRequest = 1 and immediately issue m_pRes->Request().
 * 
 * Behavior & Side Effects:
 * 1. Early-outs if cResRef == m_cResRef.
 * 2. If m_pRes is non-null and m_cResRef != "", cancels any pending request when m_bAutoRequest is set, then calls g_pExoResMan->ReleaseResObjectIfNotInUse(m_pRes); if no other references remain, deletes m_pRes via its virtual deleting destructor and clears m_pRes.
 * 3. If cResRef == "", clears m_pRes, resets m_cResRef to "", and returns early.
 * 4. Looks up an existing resource via g_pExoResMan->GetResObject(cResRef, 0x07f4). On miss, allocates a 0x5c-byte CResLTR via operator new, registers it via SetResObject(cResRef, 0x07f4, pRes), and returns early if allocation failed.
 * 5. Stores m_pRes = pRes, optionally sets m_bAutoRequest = 1 and calls m_pRes->Request(), and assigns m_cResRef = cResRef.
 * 
 * Compiler Codegen Notes:
 * - CResRef::operator=(const char*) and CResRef::operator=(const CResRef&) both return CResRef by value via hidden sret stack temporaries (two 16-byte slots plus a 4-byte spill = 0x24 local frame).
 * - The new CResLTR() expression under /EHsc generates an SEH frame (state 0 around the constructor call) to free the allocation if construction throws.
 */

class CResRef {
public:
    char m_resRef[16];

    int operator==(const CResRef& cResRef) const;
    int operator!=(const char* sName) const;
    int operator==(const char* sName) const;
    CResRef operator=(const char* sName);
    CResRef operator=(const CResRef& cResRef);
};

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
    void Request();

    unsigned char m_pad04[0x24];
};

class CResLTR : public CRes {
public:
    CResLTR();

    unsigned char m_pad28[0x34];
};

class CExoResMan {
public:
    int ReleaseResObjectIfNotInUse(CRes* pRes);
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperLTR {
public:
    virtual ~CResHelperLTR();

    int m_bAutoRequest;
    CResLTR* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bAutoRequest);
};

void CResHelperLTR::SetResRef(const CResRef& cResRef, int bAutoRequest) {
    if (cResRef == m_cResRef) {
        return;
    }

    if (m_pRes != 0 && m_cResRef != "") {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->ReleaseResObjectIfNotInUse(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }

    if (cResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CResLTR* pRes = (CResLTR*)g_pExoResMan->GetResObject(cResRef, 0x07f4);
    if (pRes == 0) {
        pRes = new CResLTR();
        g_pExoResMan->SetResObject(cResRef, 0x07f4, pRes);
        if (pRes == 0) {
            return;
        }
    }

    m_pRes = pRes;
    if (bAutoRequest) {
        m_bAutoRequest = 1;
        m_pRes->Request();
    }

    m_cResRef = cResRef;
}
