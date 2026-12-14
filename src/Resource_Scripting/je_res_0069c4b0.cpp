// Function: je_res_0069c4b0
// Address:  0x0069c4b0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:53:03.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c4b0
/*
 * Notes:
 * CResHelper::ReleaseResource (0x0069C4B0, Resource_Scripting.cpp) cancels/releases the currently bound Aurora resource on a CResHelper instance and resets its stored resource reference to an empty CResRef.
 * 
 * Layout & Parameters:
 * - ECX: CResHelper* this. Key fields confirmed by SetResRef (0x0069C2A0): +0x04 m_bAutoRequest (int), +0x08 m_pRes (CRes*), +0x0C m_cResRef (16-byte CResRef).
 * - No stack arguments (__thiscall, plain ret).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes the virtual method at vtable offset +0x18 on m_pRes (slot 6, CancelRequest) without a null check, assuming a valid CRes* is currently bound.
 * 2. Constructs a 16-byte stack-allocated CResRef initialized from the empty string literal "" via CResRef::CResRef(const char*) at 0x00656C00.
 * 3. Calls CResHelper::SetResRef(cEmptyResRef, 0) at 0x0069C2A0 to unbind the resource and clear m_bAutoRequest.
 * 
 * Edge Cases & Codegen Notes:
 * - Dereferences m_pRes unconditionally; callers (such as 0x0069B7F0) must ensure m_pRes is non-null before invoking.
 * - The 16-byte local CResRef allocates a 0x10-byte stack frame with no /GS security cookie and no SEH unwind frame (trivial destructor), passing its stack address by const reference to SetResRef.
 */

class CResRef {
public:
    uint32_t m_aResRef[4];

    CResRef(const char* szResRef);
};

class CRes {
public:
    virtual ~CRes();
    virtual int GetFixedResourceSize();
    virtual int GetFixedResourceDataOffset();
    virtual int OnResourceFreed();
    virtual int OnResourceServiced();
    virtual void Dump(int bRemoveFromCache);
    virtual void CancelRequest();
};

class CResHelper {
public:
    uint32_t m_nVtblOrPad;
    int m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bAutoRequest);
    void ReleaseResource();
};

void CResHelper::ReleaseResource() {
    m_pRes->CancelRequest();
    CResRef cEmptyResRef("");
    SetResRef(cEmptyResRef, 0);
}
