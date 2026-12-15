// Function: je_crt_004e05b0
// Address:  0x004e05b0 (364 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:24:54.543Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e05b0
/*
 * Notes:
 * Deserializes a game object's active effects list from a BioWare GFF structure (CGameObject::LoadEffects). Reads the saved effect iteration index and reconstructs each CGameEffect entry into the object's CExoArrayList<CGameEffect*>.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CGameObject.
 *   - Offset 0x28: CExoArrayList<CGameEffect*> m_effectList (m_nNum at +0x0, m_nArraySize at +0x4, m_pElements at +0x8).
 *   - Offset 0x40: uint16_t m_nEffectListPosition.
 * - `pResGFF` ([ebp+0x8]): pointer to CResGFF reader.
 * - `pResStruct` ([ebp+0xc]): pointer to parent CResStruct (callee-cleaned via `ret 0x8`).
 * - Returns: int (always 1 / TRUE).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes 8-byte aligned CResList effectList (~0ULL), CResStruct effectStruct (~0U), and bSuccess = 1.
 * 2. Reads WORD field "EffectListPosition" (default 0) into m_nEffectListPosition.
 * 3. Calls pResGFF->GetList(&effectList, pResStruct, "EffectList"). If present, iterates unsigned index i from 0 while i < pResGFF->GetListCount(&effectList):
 *    - Fetches element i into effectStruct via GetListElement.
 *    - Allocates a 0x100-byte CGameEffect via `new CGameEffect(0)` (protected by single-state SEH unwind), invokes LoadEffect(pResGFF, &effectStruct), and appends it to m_effectList via inlined CExoArrayList::Add (asserting m_nNum <= m_nArraySize at exobase.h line 0x77c and doubling capacity or initializing to 16 when full).
 * 
 * Compiler Codegen:
 * The 8-byte aligned CResList local triggers `and esp, 0xfffffff8` stack alignment with an EBP frame and 0x20-byte local area. Using `uint32_t i` reproduces the unsigned `jbe`/`jb` loop bounds against GetListCount().
 */

#include "je_common.h"

class CAssertHandler {
public:
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

class CAppManager {
public:
    unsigned char m_pad0[0x8];
    CAssertHandler* m_pAssertHandler;
};

extern CAppManager* g_pAppManager;

struct CResList {
    uint64_t m_nData;
    CResList() : m_nData(0xffffffffffffffffULL) {}
};

struct CResStruct {
    uint32_t m_nId;
    CResStruct() : m_nId(0xffffffff) {}
};

class CResGFF {
public:
    uint16_t ReadFieldWORD(CResStruct* pStruct, const char* szLabel, int& bSuccess, uint16_t nDefault);
    int GetList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    uint32_t GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
};

class CGameEffect {
public:
    CGameEffect(int bCreateDefault);
    void LoadEffect(CResGFF* pResGFF, CResStruct* pResStruct);
    unsigned char m_pad[0x100];
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    void Allocate(int nSize);

    void Add(T elem) {
        if (m_nNum > m_nArraySize) {
            g_pAppManager->m_pAssertHandler->AssertFail(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? (m_nArraySize * 2) : 16);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }
};

class CGameObject {
public:
    unsigned char m_pad0[0x28];
    CExoArrayList<CGameEffect*> m_effectList; // 0x28
    unsigned char m_pad34[0xc];
    uint16_t m_nEffectListPosition;           // 0x40

    int LoadEffects(CResGFF* pResGFF, CResStruct* pResStruct);
};

int CGameObject::LoadEffects(CResGFF* pResGFF, CResStruct* pResStruct) {
    CResList effectList;
    CResStruct effectStruct;
    int bSuccess = 1;

    m_nEffectListPosition = pResGFF->ReadFieldWORD(pResStruct, "EffectListPosition", bSuccess, 0);
    if (pResGFF->GetList(&effectList, pResStruct, "EffectList")) {
        for (uint32_t i = 0; i < pResGFF->GetListCount(&effectList); ++i) {
            if (pResGFF->GetListElement(&effectStruct, &effectList, i)) {
                CGameEffect* pEffect = new CGameEffect(0);
                pEffect->LoadEffect(pResGFF, &effectStruct);
                m_effectList.Add(pEffect);
            }
        }
    }
    return 1;
}
