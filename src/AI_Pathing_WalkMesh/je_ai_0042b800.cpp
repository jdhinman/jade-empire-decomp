// Function: je_ai_0042b800
// Address:  0x0042b800 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T11:14:11.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042b800
/*
 * Notes:
 * Creates and starts an instance for entry nId of record nIndex. Thiscall, two stack arguments (ret 8), returns the new instance or null. The record table is reached from the app manager through +0xac and then +0xc; it holds 0xbc-byte records at +0x4c with a count at +0x50. If the index is in range and the record's first pointer is set, the count is read from +0x70 of the item returned for nId; otherwise it is zero. A count of zero or less returns null. Otherwise an instance is created from the count and an entry type. If the low three bits of the word at instance+0xa are nonzero, a float from a manager call is stored at +0xc. The index goes to +0x1c, bit 4 is cleared, bit 3 is set, and bit 5 follows a last manager query. The lookup checks the index a second time and would read through a null pointer if that check failed. Class, field and method names are guesses. Compiler quirk: the function keeps a redundant test of a constant zero and a duplicated item lookup in both arms of the second range check.
 */

#include "je_common.h"

struct CPathItem {
    uint8_t m_pad00[0x70];
    int32_t m_nCount;
};

class CPathItemContainer {
public:
    CPathItem* GetItem(int32_t nId);
};

struct CPathModel {
    uint8_t m_pad00[0xC];
    CPathItemContainer* m_pContainer;
};

struct CPathRecord {
    CPathModel* m_pModel;
    uint8_t m_pad04[0xB8];
};

class CPathRecordTable {
public:
    uint8_t m_pad00[0x4C];
    CPathRecord* m_pRecords;
    uint32_t m_nCount;

    bool HasModel(uint32_t nIndex) {
        return nIndex < m_nCount && m_pRecords[nIndex].m_pModel != 0;
    }

    CPathModel* GetModel(uint32_t nIndex) {
        if (nIndex < m_nCount) {
            return m_pRecords[nIndex].m_pModel;
        }
        return 0;
    }
};

class CPathManager {
public:
    uint8_t m_pad00[0xC];
    CPathRecordTable* m_pTable;

    float GetEntryDuration(int32_t nId, uint32_t nIndex);
    int32_t GetEntryType(int32_t nId, uint32_t nIndex);
    int32_t GetEntryLooping(int32_t nId, uint32_t nIndex);
};

class CAppManager {
public:
    uint8_t m_pad00[0xAC];
    CPathManager* m_pPathManager;
};

extern CAppManager* g_pAppManager;

struct CPathInstance {
    uint8_t m_pad00[0xA];
    uint16_t m_nMode : 3;
    uint16_t m_bBit3 : 1;
    uint16_t m_bBit4 : 1;
    uint16_t m_bBit5 : 1;
    float m_fDuration;
    uint8_t m_pad10[0xC];
    uint32_t m_nIndex;
};

class CPathController {
public:
    CPathInstance* CreateInstance(int32_t nCount, int32_t nType);
    CPathInstance* StartPath(int32_t nId, uint32_t nIndex);
};

CPathInstance* CPathController::StartPath(int32_t nId, uint32_t nIndex) {
    int32_t nCount;
    if (g_pAppManager->m_pPathManager->m_pTable->HasModel(nIndex)) {
        nCount = g_pAppManager->m_pPathManager->m_pTable->GetModel(nIndex)->m_pContainer->GetItem(nId)->m_nCount;
    } else {
        nCount = 0;
    }
    CAppManager* pApp = g_pAppManager;
    CPathInstance* pInst;
    if (nCount > 0) {
        int32_t nType = pApp->m_pPathManager->GetEntryType(nId, nIndex);
        pInst = CreateInstance(nCount, nType);
        if (pInst->m_nMode != 0) {
            pInst->m_fDuration = g_pAppManager->m_pPathManager->GetEntryDuration(nId, nIndex);
        }
        pInst->m_nIndex = nIndex;
        pInst->m_bBit4 = 0;
        pInst->m_bBit3 = 1;
        if (g_pAppManager->m_pPathManager->GetEntryLooping(nId, nIndex)) {
            pInst->m_bBit5 = 1;
        } else {
            pInst->m_bBit5 = 0;
        }
    } else {
        pInst = 0;
    }
    return pInst;
}
