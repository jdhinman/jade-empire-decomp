// Function: je_crt_00669e10
// Address:  0x00669e10 (1483 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:10:23.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669e10
/*
 * Notes:
 * CAreaLipSyncManager::LoadCutsceneLips loads cutscene lip-sync data for an area from the `cutscenelips` GFF resource (`0x7f5`, `"GFF "`) in the BioWare Aurora cutscene/lip-sync subsystem.
 * 
 * Parameters & Offsets:
 * - `this` (`CAreaLipSyncManager*`): writes group count to `m_nNumCutscenes` (`+0x42c`) and allocated `CCutsceneLipGroup[]` array to `m_pCutscenes` (`+0x438`).
 * - `sAreaName` (`const CExoString&`, `[ebp+0x8]`): area name matched against `"Name"` entries in `"Areas"`.
 * - `CCutsceneLipGroup` (`0x14` B): `CExoString m_sName` (`+0x00`), `unsigned long m_nNumLips` (`+0x0c`), `CCutsceneLipEntry* m_pLips` (`+0x10`).
 * - `CCutsceneLipEntry` (`0x20` B): `CExoString m_sSpeakerTag` (`+0x00`), `unsigned long m_nLipId` (`+0x0c`), `int m_nField10`/`m_nField14` (`+0x10`/`+0x14`), `int m_bAlien` (`+0x18`), `float m_fTime` (`+0x1c`).
 * 
 * Algorithm & Edge Cases:
 * Initializes 4 `CResStruct`s (`-1`), 3 `CResList`s (`-1,-1`), and a local `CExoString` (SEH 0), then allocates `new CResGFF(0x7f5, "GFF ", "cutscenelips")` (SEH 1). Deletes `pGFF` and returns on any load, list, element, or array allocation failure. Iterates `"Areas"` -> `"Cutscenes"` -> `"Lips"`, allocating `CCutsceneLipGroup[]` (SEH 4) and `CCutsceneLipEntry[]` (SEH 7, skipped if count is 0) via `__ehvec_ctor`, reading `"Lip"` (`DWORD`), `"Alien"` (`BYTE == 1`), `"Speaker Tag"` (`CExoString`), and `"Time"` (`FLOAT`).
 * 
 * Codegen Notes:
 * 8-byte-aligned `CResRef` (`__int64[2]`) triggers `and esp, 0xfffffff8` (`sub esp, 0xa8`), and implicit `"cutscenelips"` -> `const CResRef&` matches all 398 instructions including loop alignment NOPs.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& rOther);
    int operator==(const CExoString& rOther) const;
};

struct CResRef {
    __int64 m_nData[2];

    CResRef(const char* szName);
};

struct CResStruct {
    int m_nID;

    CResStruct() : m_nID(-1) {}
};

struct CResList {
    int m_nField00;
    int m_nField04;

    CResList() : m_nField00(-1), m_nField04(-1) {}
};

struct CResGFF {
    unsigned char m_pad04[0x90];
    int m_bLoaded;                  // +0x94
    unsigned char m_pad98[0x08];    // total 0xa0

    CResGFF(unsigned short nResType, const char* szHeader, const CResRef& rResRef);
    virtual ~CResGFF();

    int GetTopLevelStruct(CResStruct* pStruct);
    int GetList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    unsigned long GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, unsigned long nIndex);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szLabel, int& bSuccess, const CExoString& sDefault);
    unsigned long ReadFieldDWORD(CResStruct* pStruct, const char* szLabel, int& bSuccess, unsigned long nDefault);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* szLabel, int& bSuccess, unsigned char nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szLabel, int& bSuccess, float fDefault);
};

struct CCutsceneLipEntry {
    CExoString m_sSpeakerTag;       // +0x00 (12 B)
    unsigned long m_nLipId;         // +0x0c
    int m_nField10;                 // +0x10
    int m_nField14;                 // +0x14
    int m_bAlien;                   // +0x18
    float m_fTime;                  // +0x1c (total 0x20 B)

    CCutsceneLipEntry();
};

struct CCutsceneLipGroup {
    CExoString m_sName;             // +0x00 (12 B)
    unsigned long m_nNumLips;       // +0x0c
    CCutsceneLipEntry* m_pLips;     // +0x10 (total 0x14 B)

    CCutsceneLipGroup();
};

struct CAreaLipSyncManager {
    unsigned char m_pad00[0x42c];
    unsigned long m_nNumCutscenes;  // +0x42c
    unsigned char m_pad430[0x08];
    CCutsceneLipGroup* m_pCutscenes; // +0x438

    void LoadCutsceneLips(const CExoString& sAreaName);
};

void CAreaLipSyncManager::LoadCutsceneLips(const CExoString& sAreaName)
{
    CResStruct structTop;
    CResStruct structArea;
    CResStruct structCutscene;
    CResStruct structLip;
    CResList listCutscenes;
    CResList listLips;
    CResList listAreas;
    CExoString sUnused;
    int bSuccess;

    CResGFF* pGFF = new CResGFF(0x7f5, "GFF ", "cutscenelips");
    if (pGFF == 0) {
        return;
    }

    if (!pGFF->m_bLoaded) {
        delete pGFF;
        return;
    }

    if (!pGFF->GetTopLevelStruct(&structTop)) {
        delete pGFF;
        return;
    }

    if (!pGFF->GetList(&listAreas, &structTop, "Areas")) {
        delete pGFF;
        return;
    }

    for (unsigned long i = 0; i < pGFF->GetListCount(&listAreas); ++i) {
        if (!pGFF->GetListElement(&structArea, &listAreas, i)) {
            delete pGFF;
            return;
        }

        if (sAreaName == pGFF->ReadFieldCExoString(&structArea, "Name", bSuccess, "")) {
            if (!pGFF->GetList(&listCutscenes, &structArea, "Cutscenes")) {
                delete pGFF;
                return;
            }

            m_nNumCutscenes = pGFF->GetListCount(&listCutscenes);
            m_pCutscenes = new CCutsceneLipGroup[m_nNumCutscenes];
            if (m_pCutscenes == 0) {
                delete pGFF;
                return;
            }

            for (unsigned long j = 0; j < m_nNumCutscenes; ++j) {
                if (!pGFF->GetListElement(&structCutscene, &listCutscenes, j)) {
                    delete pGFF;
                    return;
                }

                m_pCutscenes[j].m_sName = pGFF->ReadFieldCExoString(&structCutscene, "Name", bSuccess, "");
                if (!pGFF->GetList(&listLips, &structCutscene, "Lips")) {
                    delete pGFF;
                    return;
                }

                m_pCutscenes[j].m_nNumLips = pGFF->GetListCount(&listLips);
                if (m_pCutscenes[j].m_nNumLips != 0) {
                    m_pCutscenes[j].m_pLips = new CCutsceneLipEntry[m_pCutscenes[j].m_nNumLips];
                    if (m_pCutscenes[j].m_pLips == 0) {
                        delete pGFF;
                        return;
                    }

                    for (unsigned long k = 0; k < pGFF->GetListCount(&listLips); ++k) {
                        if (!pGFF->GetListElement(&structLip, &listLips, k)) {
                            delete pGFF;
                            return;
                        }

                        m_pCutscenes[j].m_pLips[k].m_nLipId = pGFF->ReadFieldDWORD(&structLip, "Lip", bSuccess, 0);
                        m_pCutscenes[j].m_pLips[k].m_bAlien = (pGFF->ReadFieldBYTE(&structLip, "Alien", bSuccess, 0) == 1) ? 1 : 0;
                        m_pCutscenes[j].m_pLips[k].m_sSpeakerTag = pGFF->ReadFieldCExoString(&structLip, "Speaker Tag", bSuccess, "");
                        m_pCutscenes[j].m_pLips[k].m_fTime = pGFF->ReadFieldFLOAT(&structLip, "Time", bSuccess, 0.0f);
                    }
                }
            }
        }
    }

    delete pGFF;
}
