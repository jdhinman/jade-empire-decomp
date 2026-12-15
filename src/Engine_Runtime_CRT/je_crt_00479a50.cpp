// Function: je_crt_00479a50
// Address:  0x00479a50 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:09:01.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479a50
/*
 * Notes:
 * Role & Subsystem:
 * CExoResourceOwner::GetResourceResRef retrieves a 16-byte CResRef identifier from an attached resource entry object in Engine_Runtime_CRT.cpp (called from game logic at VA 0x00482930), returning an empty CResRef when no resource entry is bound.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to CExoResourceOwner containing CExoResourceEntry* m_pResourceEntry at offset +0x74.
 * - CExoResourceEntry::m_cResRef (+0x68): 16-byte CResRef value storing the resource reference name.
 * - Hidden sret pointer (CResRef*, [esp+0x4]): Caller-allocated 16-byte return slot populated and returned in EAX.
 * 
 * Algorithm & Side Effects:
 * Loads m_pResourceEntry from [this+0x74]. If non-null, copies all four 32-bit dwords (16 bytes) of m_pResourceEntry->m_cResRef (+0x68) directly into the caller's sret buffer and returns the sret pointer in EAX. If m_pResourceEntry is NULL, invokes CResRef::CResRef("") (VA 0x00656c00) directly on the sret buffer and returns it in EAX.
 * 
 * Edge Cases & Codegen:
 * Safely handles a NULL m_pResourceEntry pointer by constructing a zeroed/empty CResRef without dereferencing the missing entry. Compiled under MSVC 2003 (/O2) as a __thiscall sret method (ret 0x4) preserving ESI, using RVO to construct CResRef("") in place and unrolling the 16-byte copy into four dword mov pairs.
 */

class CResRef {
public:
    char m_resRef[16];
    CResRef(const char* pName);
};

struct CExoResourceEntry {
    unsigned char m_pad00[0x68];
    CResRef m_cResRef;
};

class CExoResourceOwner {
public:
    unsigned char m_pad00[0x74];
    CExoResourceEntry* m_pResourceEntry;

    CResRef GetResourceResRef();
};

CResRef CExoResourceOwner::GetResourceResRef() {
    if (m_pResourceEntry != 0) {
        return m_pResourceEntry->m_cResRef;
    }
    return CResRef("");
}
