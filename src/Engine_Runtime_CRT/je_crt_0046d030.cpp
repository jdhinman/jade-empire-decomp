// Function: je_crt_0046d030
// Address:  0x0046d030 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:45:18.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046d030
/*
 * Notes:
 * CNWSCreatureStats::SaveStats serializes creature resistance entries to a BioWare Aurora GFF resource structure after delegating base stat persistence to its superclass.
 * 
 * Parameters and struct layout:
 * - `this` (`CNWSCreatureStats*`, ECX): creature stats object containing `CExoArrayList<SResistEntry*> m_aResistList` at offset `+0x104` (`+0x104` `m_nCount`, `+0x108` `m_nAllocated`, `+0x10C` `SResistEntry** m_pElements`). Each `SResistEntry` holds `uint32_t m_nResistStyle` at `+0x00` and `int32_t m_nResistAmount` at `+0x04`.
 * - `pGFF` (`CResGFF*`, stack arg 1): destination GFF writer instance.
 * - `pStruct` (`CResStruct*`, stack arg 2): parent GFF struct receiving the `"ResistList"` list field.
 * 
 * Algorithm and side effects:
 * 1. Initializes `bResult = 1` and accumulates `bResult &= SaveBaseStats(pGFF, pStruct)` via bitwise AND so a base-class save failure propagates through the final return value.
 * 2. Constructs local `CResList` (8 bytes, both index fields initialized to `-1`) and `CResStruct` (4 bytes, initialized to `-1`), then calls `pGFF->AddList(&cResistList, pStruct, "ResistList")`. If list creation fails, returns `0` immediately.
 * 3. Iterates `i` from `0` to `m_aResistList.m_nCount - 1`. For each entry, appends a struct with `pGFF->AddListElement(&cEntryStruct, &cResistList, 0)` and writes `"ResistStyle"` (`WriteFieldDWORD`) and `"ResistAmount"` (`WriteFieldINT`), triggering the inline `CExoArrayList::operator[]` bounds-check assert (`exobase.h` line `0x72b`) on each element lookup.
 * 
 * Compiler codegen notes:
 * - Because `pStruct` is dead after `AddList`, MSVC 7.1 overlays the 4-byte `CResStruct` local onto the incoming `pStruct` stack slot (`[esp+0x24]` / `[esp+0x28]`), leaving only an 8-byte `sub esp, 0x8` frame for `CResList`.
 * - Initializing `bResult = 1` and applying `bResult &= SaveBaseStats(...)` generates `mov ebp, eax` followed by `and ebp, 1` scheduled right before `AddList`.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResList {
    int32_t m_nListIndex;
    int32_t m_nListField;

    CResList() : m_nListIndex(-1), m_nListField(-1) {}
};

struct CResStruct {
    int32_t m_nStructIndex;

    CResStruct() : m_nStructIndex(-1) {}
};

struct SResistEntry {
    uint32_t m_nResistStyle;
    int32_t m_nResistAmount;
};

template <class T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CResGFF {
public:
    int32_t AddList(CResList* pList, CResStruct* pStruct, const char* sFieldId);
    int32_t AddListElement(CResStruct* pStruct, CResList* pList, uint32_t nStructType);
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* sFieldId);
    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* sFieldId);
};

class CNWSCreatureStatsBase {
public:
    int32_t SaveBaseStats(CResGFF* pGFF, CResStruct* pStruct);
};

class CNWSCreatureStats : public CNWSCreatureStatsBase {
public:
    unsigned char m_pad00[0x104];
    CExoArrayList<SResistEntry*> m_aResistList;

    int32_t SaveStats(CResGFF* pGFF, CResStruct* pStruct);
};

int32_t CNWSCreatureStats::SaveStats(CResGFF* pGFF, CResStruct* pStruct) {
    int32_t bResult = 1;
    bResult &= SaveBaseStats(pGFF, pStruct);

    CResList cResistList;
    CResStruct cEntryStruct;
    if (!pGFF->AddList(&cResistList, pStruct, "ResistList")) {
        return 0;
    }

    for (int32_t i = 0; i < m_aResistList.m_nCount; ++i) {
        pGFF->AddListElement(&cEntryStruct, &cResistList, 0);
        pGFF->WriteFieldDWORD(&cEntryStruct, m_aResistList[i]->m_nResistStyle, "ResistStyle");
        pGFF->WriteFieldINT(&cEntryStruct, m_aResistList[i]->m_nResistAmount, "ResistAmount");
    }

    return bResult;
}
