// Function: je_crt_004e0080
// Address:  0x004e0080 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:30:04.211Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0080
/*
 * Notes:
 * CEffectManager::SaveEffectList (0x004e0080, 172 B) is a __thiscall GFF serializer invoked during object persistence (0x004d8840) that writes the active effect list position and every active CGameEffect entry into a target CResGFF structure.
 * 
 * Parameters and layout:
 * - this (ecx): CEffectManager* containing CExoArrayList<CGameEffect*> m_aEffects at +0x10 (m_nNum at +0x10, m_pElement at +0x18) and uint16_t m_nEffectListPosition at +0x40.
 * - pGFF (arg0): CResGFF* writer; pStruct (arg1): CResStruct* parent GFF structure.
 * - Local stack frame (0x0C bytes): CResList cEffectList (8 bytes initialized to {-1, -1}) and CResStruct cEffectStruct (4 bytes initialized to -1).
 * - Callees: CResGFF::WriteFieldWORD (0x006525b0), CResGFF::AddList (0x006523f0), CResGFF::AddStructToList (0x00651140), CExoDebug::WriteAssert (0x006531f0), and CGameEffect::SaveEffect (0x005104d0).
 * 
 * Algorithm and edge cases:
 * - If m_nEffectListPosition != 0, writes the 16-bit field "EffectListPosition" to pStruct.
 * - Creates a child list named "EffectList" on pStruct via AddList.
 * - Loops i = 0 .. m_aEffects.m_nNum - 1, appending an anonymous struct (id 0) to cEffectList via AddStructToList and serializing m_aEffects[i]->SaveEffect(pGFF, &cEffectStruct) using the bounds-asserting CExoArrayList::operator[] (exobase.h line 0x72b). Always returns 1.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) initializes both local descriptors via a single or eax, -1, inlines CExoArrayList::operator[], and reuses esi as the loop counter after AddList consumes pStruct (ret 0x8).
 */

#include "je_common.h"

struct CResList {
    int m_nData0;
    int m_nData1;

    CResList() : m_nData0(-1), m_nData1(-1) {}
};

struct CResStruct {
    int m_nId;

    CResStruct() : m_nId(-1) {}
};

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CResGFF {
    void WriteFieldWORD(CResStruct* pStruct, uint16_t nValue, const char* szLabel);
    void AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    void AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructId);
};

struct CGameEffect {
    void SaveEffect(CResGFF* pGFF, CResStruct* pStruct);
};

struct CEffectManager {
    uint8_t m_pad00[0x10];
    CExoArrayList<CGameEffect*> m_aEffects; // +0x10
    uint8_t m_pad1C[0x24];
    uint16_t m_nEffectListPosition;         // +0x40

    int SaveEffectList(CResGFF* pGFF, CResStruct* pStruct);
};

int CEffectManager::SaveEffectList(CResGFF* pGFF, CResStruct* pStruct) {
    CResList cEffectList;
    CResStruct cEffectStruct;

    if (m_nEffectListPosition != 0) {
        pGFF->WriteFieldWORD(pStruct, m_nEffectListPosition, "EffectListPosition");
    }

    pGFF->AddList(&cEffectList, pStruct, "EffectList");

    for (int i = 0; i < m_aEffects.m_nNum; ++i) {
        pGFF->AddStructToList(&cEffectStruct, &cEffectList, 0);
        m_aEffects[i]->SaveEffect(pGFF, &cEffectStruct);
    }

    return 1;
}
