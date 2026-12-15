// Function: je_game_004acc70
// Address:  0x004acc70 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:27:07.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acc70
/*
 * Notes:
 * CAmuletData::LoadFromGFF (0x004acc70, 330 bytes) in BioWare_GameLogic.cpp.
 * 
 * Role & Subsystem:
 * Deserializes an amulet/gem container's state and socketed gems from a BioWare GFF struct during savegame/template loading. Reads scalar properties ("Active", "Type", "Changed"), opens the "OpenGemsList" GFF list, and instantiates a COpenGem for each non-empty list element.
 * 
 * Parameters & Key Offsets:
 * - pGFF (CResGFF*): GFF reader providing ReadFieldINT, ReadFieldBYTE, GetList, GetListCount, GetListElement, and GetFieldCount
 * - pStruct (CResStruct*): parent GFF struct handle
 * - CAmuletData: m_bActive (int) at +0x04, m_nType (uint8) at +0x3c, m_bChanged (int) at +0x40
 * - COpenGem (size 0x5c): heap-allocated per populated socket via operator new(0x5c) under SEH state 0
 * 
 * Algorithm & Codegen:
 * Default-constructs local CResList (8 bytes, both ints initialized to -1) and CResStruct (4 bytes, initialized to -1), reads "Active", "Type", and "Changed" with default 0, and returns 0 early if GetList("OpenGemsList") fails. Otherwise iterates i from 0 to GetListCount(&list) - 1; for each valid element with GetFieldCount(&elemStruct) > 0, allocates new COpenGem(), loads it via LoadFromGFF(pGFF, &elemStruct), and registers it via AddOpenGem(pGem, i), returning 1. MSVC 7.1 (/O2 /EHsc) merges local bSuccess into the dead pStruct parameter slot and spills nCount into the pGFF parameter slot.
 */

#include "je_common.h"

struct CResStruct {
    int m_nStructId;
    CResStruct() : m_nStructId(-1) {}
};

struct CResList {
    int m_nListId;
    int m_nEntryId;
    CResList() : m_nListId(-1), m_nEntryId(-1) {}
};

struct CResGFF {
    int ReadFieldINT(CResStruct* pStruct, const char* sLabel, int* pSuccess, int nDefault);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* sLabel, int* pSuccess, unsigned char nDefault);
    int GetList(CResList* pList, CResStruct* pStruct, const char* sLabel);
    unsigned int GetListCount(CResList* pList);
    int GetListElement(CResStruct* pOutStruct, CResList* pList, unsigned int nIndex);
    unsigned int GetFieldCount(CResStruct* pStruct);
};

struct COpenGem {
    unsigned char m_pad00[0x5c];

    COpenGem();
    void LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
};

class CAmuletData {
public:
    unsigned char m_pad00[0x04];
    int m_bActive;                 // +0x04
    unsigned char m_pad08[0x34];
    unsigned char m_nType;         // +0x3c
    unsigned char m_pad3d[0x03];
    int m_bChanged;                // +0x40

    void AddOpenGem(COpenGem* pGem, unsigned int nSlot);
    int LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
};

int CAmuletData::LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct) {
    CResList list;
    CResStruct elemStruct;
    int bSuccess;

    m_bActive = pGFF->ReadFieldINT(pStruct, "Active", &bSuccess, 0);
    m_nType = pGFF->ReadFieldBYTE(pStruct, "Type", &bSuccess, 0);
    m_bChanged = pGFF->ReadFieldINT(pStruct, "Changed", &bSuccess, 0);

    if (!pGFF->GetList(&list, pStruct, "OpenGemsList")) {
        return 0;
    }

    unsigned int nCount = pGFF->GetListCount(&list);
    for (unsigned int i = 0; i < nCount; ++i) {
        if (pGFF->GetListElement(&elemStruct, &list, i)) {
            if (pGFF->GetFieldCount(&elemStruct) > 0) {
                COpenGem* pGem = new COpenGem();
                pGem->LoadFromGFF(pGFF, &elemStruct);
                AddOpenGem(pGem, i);
            }
        }
    }

    return 1;
}
