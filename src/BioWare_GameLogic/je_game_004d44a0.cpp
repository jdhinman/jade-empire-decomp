// Function: je_game_004d44a0
// Address:  0x004d44a0 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:57:04.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d44a0
/*
 * Notes:
 * Loads up to four bytes from a list field of a GFF-style resource; __thiscall (reader, struct handle), ret 0x8. The four bytes at +0x18 are first set to 1, so a failed or short load leaves the remaining entries at 1. The list is found by label through 0x006518b0 and its count is read through 0x00651030. A missing list or more than four elements returns 0. For each element, 0x00651090 opens the struct and 0x006519e0 reads a byte field with default 0, stored at +0x18+i. If an element cannot be opened the function returns 0 and keeps the entries written so far. The per-field success flag is never checked. Returns 1 after all elements are read. Class and label names are inferred.
 */

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned int nCount);

struct CResStruct {
    int m_nIndex;
    CResStruct() { m_nIndex = -1; }
};

struct CResList {
    int m_nIndex;
    int m_nOwner;
    CResList() { m_nIndex = -1; m_nOwner = -1; }
};

class CResGFF {
public:
    int GetList(CResList* pList, CResStruct* pStruct, const char* sLabel);
    unsigned int GetListCount(CResList* pList);
    int GetListElement(CResStruct* pElement, CResList* pList, unsigned int nIndex);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* sLabel, int* pSuccess, unsigned char nDefault);
};

extern const char g_sSlotListLabel[];
extern const char g_sSlotValueLabel[];

class CSlotOwner {
public:
    char m_pad00[0x18];
    unsigned char m_aSlots[4]; // +0x18

    int LoadSlots(CResGFF* pGff, CResStruct* pStruct);
};

int CSlotOwner::LoadSlots(CResGFF* pGff, CResStruct* pStruct) {
    CResList list;
    int bSuccess = 0;
    memset(m_aSlots, 1, sizeof(m_aSlots));
    bSuccess = pGff->GetList(&list, pStruct, g_sSlotListLabel);
    if (!bSuccess) {
        return 0;
    }

    unsigned int nCount = pGff->GetListCount(&list);
    if (nCount > 4) {
        return 0;
    }

    CResStruct element;
    for (unsigned int i = 0; i < nCount; ++i) {
        if (!pGff->GetListElement(&element, &list, i)) {
            return 0;
        }
        m_aSlots[i] = pGff->ReadFieldBYTE(&element, g_sSlotValueLabel, &bSuccess, 0);
    }
    return 1;
}
