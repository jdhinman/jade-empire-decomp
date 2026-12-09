// Function: je_ai_0042f560
// Address:  0x0042f560 (584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:46:11.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042f560
/*
 * Notes:
 * CCampaign::Load(const CStr& sSaveName) loads a saved campaign state from the scratch `INPROGRESS` directory into the active campaign object, handling archive extraction, alias path resolution, GFF loading, loading-screen refresh, and save-name bookkeeping.
 * 
 * Parameters and struct layout:
 * - `this` (`CCampaign*`, spilled to `[esp+0x14]`): invokes `LoadFromGFF(CResGFF*, const CStr&)` and `SetCurrentSaveName(const char*)`.
 * - `sSaveName` (`const CStr&` in `ebp`): requested save identifier; `CStr` is 12 bytes with ctor/dtor requiring `/EHsc` unwind tracking.
 * - Globals: `g_pExoBase->m_pAliasList` (+0x0C) resolves `SCRATCH:` aliases; `g_pApp->m_pGuiManager` (+0xB4) retrieves loading-screen panel `0x41`.
 * 
 * Algorithm and side effects:
 * 1. Searches `sSaveName` for `"INPROGRESS"` via scoped `CStr`. If absent (`Find() == -1`), calls `ExtractSaveArchive(sSaveName, 1)` and returns the non-zero error code (logging `"CCampaign::Load - NO INPROGRESS SAVE(%s)\n"`) on failure; otherwise marks `bIsInProgress = 1`.
 * 2. Formats `"SCRATCH:\\%s\\save.sav"` with `"INPROGRESS"` into `sSavePath` and resolves the alias via `CAliasList::ResolveAlias(sSavePath, 0xFFFF, 0)`.
 * 3. Allocates a `0xA0`-byte `CResGFF` (`operator new` + EH state 3 constructor guard) and reads the file via `GetFileData(sSavePath.GetCStr())`. On failure, logs `"CCaompaign::Load - GetFileData(%s) FAILED\n"`, deletes `pGFF`, and returns the error.
 * 4. If GUI panel `0x41` is active, refreshes it and calls `UpdateLoadScreen(0, 1)`.
 * 5. Calls `LoadFromGFF(pGFF, sSaveName)` (returning error `4` on failure). When `!bIsInProgress`, records `SetCurrentSaveName(sSaveName.GetCStr())` and returns `0`.
 * 
 * Codegen: Scoping `CStr sInProg("INPROGRESS")` + `bool bNotFound` and binding `CAliasList* pAlias = g_pExoBase->m_pAliasList;` match all 4 EH states (`0..3`), `0x2C` frame, and scratch-register phase across all 177 instructions.
 */

#include "je_common.h"

struct CStr {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CStr();
    CStr(const char* sSource);
    ~CStr();

    CStr& operator=(const CStr& rhs);
    int Find(const CStr& sSub) const;
    const char* GetCStr() const;
    void __cdecl Format(const char* sFmt, ...);
};

struct CAliasList {
    CStr ResolveAlias(const CStr& sPath, int nType, int bFlag);
};

struct CExoBase {
    uint8_t m_pad00[0x0C];
    CAliasList* m_pAliasList; // +0x0C
};

extern CExoBase* g_pExoBase;

struct CResGFF {
    uint8_t m_pad00[0x9C];

    CResGFF();
    virtual ~CResGFF();
    int GetFileData(const char* sFilename);
};

struct CGuiPanel {
    void Refresh();
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
};

struct CClientExoApp {
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CClientExoApp* g_pApp;

int __cdecl ExtractSaveArchive(const CStr& sSaveName, int bFlag);
void __cdecl DebugPrintf(const char* sFmt, ...);
void __cdecl UpdateLoadScreen(int nArg0, int nArg1);

struct CCampaign {
    int Load(const CStr& sSaveName);
    int LoadFromGFF(CResGFF* pGFF, const CStr& sSaveName);
    void SetCurrentSaveName(const char* sName);
};

int CCampaign::Load(const CStr& sSaveName) {
    int bIsInProgress = 0;

    bool bNotFound;
    {
        CStr sInProg("INPROGRESS");
        bNotFound = (sSaveName.Find(sInProg) == -1);
    }
    if (bNotFound) {
        int nErr = ExtractSaveArchive(sSaveName, 1);
        if (nErr != 0) {
            DebugPrintf("CCampaign::Load - NO INPROGRESS SAVE(%s)\n", sSaveName.GetCStr());
            return nErr;
        }
    } else {
        bIsInProgress = 1;
    }

    CStr sSavePath;
    sSavePath.Format("SCRATCH:\\%s\\save.sav", "INPROGRESS");
    CAliasList* pAlias = g_pExoBase->m_pAliasList;
    sSavePath = pAlias->ResolveAlias(sSavePath, 0xFFFF, 0);

    CResGFF* pGFF = new CResGFF();
    int nResult = pGFF->GetFileData(sSavePath.GetCStr());
    if (nResult != 0) {
        DebugPrintf("CCaompaign::Load - GetFileData(%s) FAILED\n", sSavePath.GetCStr());
        delete pGFF;
        return nResult;
    }

    if (g_pApp->m_pGuiManager->GetPanel(0x41)) {
        g_pApp->m_pGuiManager->GetPanel(0x41)->Refresh();
        UpdateLoadScreen(0, 1);
    }

    if (!LoadFromGFF(pGFF, sSaveName)) {
        return 4;
    }

    if (!bIsInProgress) {
        SetCurrentSaveName(sSaveName.GetCStr());
    }

    return 0;
}
