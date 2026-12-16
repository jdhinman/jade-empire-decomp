// Function: je_game_00424710
// Address:  0x00424710 (463 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:11:03.835Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00424710
/*
 * Notes:
 * CCampaign::FindObjectInTagLookup (VA 0x00424710, 463 bytes, BioWare_GameLogic.cpp) searches the active campaign's sorted tag-hash lookup table for the nNth (0-based) game object matching sTag and an optional object-type filter, returning the object ID (uint32_t in EAX) or 0xffffffff (OBJECT_INVALID) when not found. Calling convention: __thiscall with CCampaign* this in ECX and three stack parameters (const CExoString& sTag at [esp+0x18], uint32_t nNth at [esp+0x1c], uint32_t nObjectTypeFilter at [esp+0x20] after 5 register pushes + 4-byte stack local), callee-cleaned via ret 0xc. Struct layouts: CCampaign holds STagLookupEntry** m_ppTagLookupEntries at +0x14c and uint32_t m_nTagLookupCount at +0x150. Each STagLookupEntry stores uint32_t m_dwHash (+0x00), uint32_t m_oidObject (+0x04), and CExoString m_sTag (+0x08: char* m_sString at +0x00, uint32_t m_nBufferLength at +0x04). CAppManager (g_pAppManager) holds CObjectStorage* m_pObjectStorage at +0xa0; CGameObject stores its packed ID m_dwObjectId at +0x08, whose object type is extracted via (m_dwObjectId & g_dwObjectTypeMask) >> g_nObjectTypeShift. Callees: CExoString::CStr (0x00653f10), tag hash helper (0x0065dac0, called with nLen=-1), CExoString::operator== (0x00653860), and CObjectStorage::GetGameObject(const CObjectId&) (0x00461950). Callers include campaign/script object-by-tag lookups (0x0044e310, 0x00453410, 0x00486160, 0x0048a260, 0x0049b080, 0x004e72b0). Edge cases & invariants: Null or empty tags immediately return 0xffffffff before pushing callee-saved registers. Duplicate tag hashes are stored with consecutive incremented hash keys (dwHash, dwHash+1, ...), so once binary search locates the base hash, the function validates the first hit and then linearly scans subsequent entries while nMid < m_nTagLookupCount && m_ppTagLookupEntries[nMid]->m_dwHash == dwHash. When nObjectTypeFilter == 0, object lookup is skipped entirely. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Passing the 4-byte CObjectId wrapper struct by value into inline CObjectStorage::GetGameObject(CObjectId) which forwards const CObjectId& to GetGameObjectByRef produces the exact stack-slot reuse ([esp+0x10] in the initial hit, [esp+0x1c] in the collision loop) and resolves the critical scheduler tie at instruction 62 so mov DWORD PTR [esp+0x10],edx emits immediately before mov ecx,DWORD PTR [eax+0xa0] for a 100% (161/161) byte-exact match.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_dwId;

    CObjectId(uint32_t dwId) : m_dwId(dwId) {}
};

struct CTagString {
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
    int operator==(const CTagString& rOther) const;
};

struct STagLookupEntry {
    uint32_t m_dwHash;
    uint32_t m_oidObject;
    CTagString m_sTag;
};

struct CGameObject {
    unsigned char m_pad00[0x8];
    uint32_t m_dwObjectId;
};

struct CObjectStorage {
    CGameObject* GetGameObjectByRef(const CObjectId& rObjectId);
    CGameObject* GetGameObject(CObjectId oidObject) {
        return GetGameObjectByRef(oidObject);
    }
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectStorage* m_pObjectStorage;
};

extern CAppManager* g_pAppManager;
extern uint32_t g_dwObjectTypeMask;
extern uint32_t g_nObjectTypeShift;
extern uint32_t ComputeTagHash(const char* szStr, int nLen);

class CCampaign {
public:
    unsigned char m_pad00[0x14c];
    STagLookupEntry** m_ppTagLookupEntries;
    uint32_t m_nTagLookupCount;

    uint32_t FindObjectInTagLookup(const CTagString& sTag, uint32_t nNth, uint32_t nObjectTypeFilter);
};

uint32_t CCampaign::FindObjectInTagLookup(const CTagString& sTag, uint32_t nNth, uint32_t nObjectTypeFilter) {
    if (sTag.m_sString == NULL) {
        return 0xffffffff;
    }
    if (sTag.m_sString[0] == '\0') {
        return 0xffffffff;
    }

    uint32_t dwHash = ComputeTagHash(sTag.CStr(), -1);
    uint32_t nLow = 0;
    uint32_t nHigh = m_nTagLookupCount;
    uint32_t nMid;

    while (nHigh > nLow) {
        nMid = (nLow + nHigh) >> 1;
        uint32_t dwCurHash = m_ppTagLookupEntries[nMid]->m_dwHash;
        if (dwCurHash > dwHash) {
            nHigh = nMid;
        } else if (dwCurHash < dwHash) {
            nLow = nMid + 1;
        } else {
            if (m_ppTagLookupEntries[nMid]->m_sTag == sTag) {
                if (nObjectTypeFilter != 0) {
                    CGameObject* pObj = g_pAppManager->m_pObjectStorage->GetGameObject(m_ppTagLookupEntries[nMid]->m_oidObject);
                    if (pObj != NULL && ((pObj->m_dwObjectId & g_dwObjectTypeMask) >> g_nObjectTypeShift) == nObjectTypeFilter) {
                        if (nNth == 0) {
                            return m_ppTagLookupEntries[nMid]->m_oidObject;
                        }
                        nNth--;
                    }
                } else {
                    if (nNth == 0) {
                        return m_ppTagLookupEntries[nMid]->m_oidObject;
                    }
                    nNth--;
                }
            }

            nMid++;
            dwHash++;
            while (nMid < m_nTagLookupCount && m_ppTagLookupEntries[nMid]->m_dwHash == dwHash) {
                if (m_ppTagLookupEntries[nMid]->m_sTag == sTag) {
                    if (nObjectTypeFilter != 0) {
                        CGameObject* pObj = g_pAppManager->m_pObjectStorage->GetGameObject(m_ppTagLookupEntries[nMid]->m_oidObject);
                        if (pObj != NULL && ((pObj->m_dwObjectId & g_dwObjectTypeMask) >> g_nObjectTypeShift) == nObjectTypeFilter) {
                            if (nNth == 0) {
                                return m_ppTagLookupEntries[nMid]->m_oidObject;
                            }
                            nNth--;
                        }
                    } else {
                        if (nNth == 0) {
                            return m_ppTagLookupEntries[nMid]->m_oidObject;
                        }
                        nNth--;
                    }
                }
                nMid++;
                dwHash++;
            }
            return 0xffffffff;
        }
    }

    return 0xffffffff;
}
