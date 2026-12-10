// Function: je_res_005f5300
// Address:  0x005f5300 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:38:33.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5300
/*
 * Notes:
 * CBinaryDataResource::OnResourceServiced initializes a newly serviced binary resource payload by tagging its preceding 6-byte metadata header and marking the wrapper as serviced.
 * 
 * Parameters: None (implicit this in ECX). Returns 1 if the resource was already serviced or successfully initialized, or 0 if m_pRes or its data pointer is null.
 * 
 * Key fields: CBinaryDataResource::m_pRes (+0x08, underlying CRes* resource handle) and m_bServiced (+0x1C, boolean completion flag). Also references g_pExoBase->m_pAssertHandler (+0x08).
 * 
 * Algorithm: Returns 0 immediately if m_pRes is null, and returns 1 immediately if m_bServiced is already non-zero. Fetches the payload pointer via m_pRes->GetData() (vtable +0x04); if null, returns 0. Verifies m_pRes->GetRefCount() == 1, raising an assertion at ".\\binarydataresource.cpp" line 41 if not exclusive. Writes magic tag 11 (0x0B) as a 16-bit word at pData - 6 and stores this as a 32-bit pointer at pData - 4, sets m_bServiced = 1, and returns 1.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push/pop edi into the post-early-return path and uses negative displacements [edi-0x6] and [edi-0x4] for the 2-byte-packed SBinaryDataHeader fields.
 */

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nPad0[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

class CRes {
public:
    virtual void V00();
    virtual void* GetData();

    int GetRefCount();
};

#pragma pack(push, 2)
struct SBinaryDataHeader {
    unsigned short m_nMagic;
    void* m_pOwner;
};
#pragma pack(pop)

class CBinaryDataResource {
public:
    int m_nPad0[2];
    CRes* m_pRes;
    int m_nPadC[4];
    int m_bServiced;

    int OnResourceServiced();
};

int CBinaryDataResource::OnResourceServiced() {
    if (m_pRes == 0) {
        return 0;
    }
    if (m_bServiced != 0) {
        return 1;
    }
    unsigned char* pData = (unsigned char*)m_pRes->GetData();
    if (pData != 0) {
        if (m_pRes->GetRefCount() != 1) {
            g_pExoBase->m_pAssertHandler->Assert(41, ".\\binarydataresource.cpp", 0);
        }
        unsigned short* pMagic = (unsigned short*)(pData - 6);
        void** pOwner = (void**)(pData - 4);
        *pMagic = 11;
        *pOwner = this;
        m_bServiced = 1;
        return 1;
    }
    return 0;
}
