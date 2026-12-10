// Function: je_crt_004c5b00
// Address:  0x004c5b00 (790 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:38:09.717Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c5b00
/*
 * Notes:
 * Loads area-specific, shared area (`S_Area_`), and appearance-table stunt animation models onto a creature's primary and secondary model parts in CNWSCreature::LoadAreaAnimations() (Jade Empire creature animation / Aurora model subsystem).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CNWSCreature*`): virtual `GetModelController()` at vtable +0xcc returning `CModelController*`, whose virtual `GetModelPart(int)` (+0x0c) fetches primary body part `0xff` and secondary/sub-part `0xfe`; each `CModelPart` exposes virtual `LoadAnimation(const char*, int)` at vtable +0x28.
 * - Globals: `g_pAppManager->GetDataManager()` (+0xa0) resolves the current `CNWSArea*` (`m_resArea` `CResRef` at +0x0c); `g_pRulesSystem->m_p2DAManager` holds `m_nLength` at +0x04 and `C2DATable** m_pElements` at +0x0c (table index 3 is `appearance.2da`); `g_bSuppressMissingRes` controls missing-resource warning suppression; `DoesModelResourceExist(const char*)` checks whether `S_Area_` exists before attempting load.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local `CExoString sModelName` and returns `0` early if `GetModelController()` or primary part `0xff` is null.
 * 2. Copies the active area's ResRef string into `sModelName`. If `CanLoadModel(&sModelName, pMainModel, 0)` succeeds, loads the area animation onto `pMainModel` (`bStunt = 0`) and, if `pSubModel` exists and passes `CanLoadModel`, onto `pSubModel` as well, accumulating success via `|| bResult`.
 * 3. Saves `g_bSuppressMissingRes`, sets it to `1`, sets `sModelName = "S_Area_"`, and if `DoesModelResourceExist(sModelName.CStr())` returns true, loads `"S_Area_"` onto `pMainModel` and `pSubModel` (`bStunt = 0`), then restores `g_bSuppressMissingRes`.
 * 4. Performs a bounds-checked lookup of 2DA table 3 (`exobase.h` line 0x72b assert) and queries column `"AreaStuntModel"` at row `GetAppearanceType()`. If both the lookup and `CanLoadModel(&sModelName, pMainModel, 0)` succeed, loads the stunt model onto `pMainModel` with `bStunt = 1` (combining with `&& bResult`) and onto `pSubModel` with `bStunt = 1` (combining with `|| bResult`).
 * 5. Destroys `sModelName` and returns `bResult`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /EHsc` with 2 SEH states plus a conditional-destruction bitmask at `[esp+0x0c]` (reused for `bSavedFlag`) guarding the temporary `CExoString("AreaStuntModel")` inside the short-circuit `&&` expression.
 * - Using `CNWSArea* pArea = g_pAppManager->GetDataManager()->GetCurrentArea();` matches `lea ecx, [eax+0xc]` and resolves the `esi/edi` tiebreaker across all 262 instructions.
 */

class CExoAssertHandler {
public:
    void AssertFail(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0;
    int m_nPad4;
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
    CExoString& operator=(const char* szSource);
    const char* CStr() const;
};

class CResRef {
public:
    char m_szResRef[16];
    const char* GetResRefStr();
};

class CNWSArea {
public:
    int m_nPad00[3];
    CResRef m_resArea; // +0x0c
};

class CDataManager {
public:
    CNWSArea* GetCurrentArea();
};

class CAppManager {
public:
    int m_nPad00[40];
    CDataManager* m_pDataManager; // +0xa0
    CDataManager* GetDataManager() { return m_pDataManager; }
};

extern CAppManager* g_pAppManager;

class C2DATable {
public:
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOutValue);
};

class C2DATableManager {
public:
    int m_nPad00;
    int m_nLength; // +0x04
    int m_nAllocSize; // +0x08
    C2DATable** m_pElements; // +0x0c

    C2DATable* GetTableChecked(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pAssertHandler->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRulesSystem {
public:
    C2DATableManager* m_p2DAManager;
};

extern CRulesSystem* g_pRulesSystem;
extern int g_bSuppressMissingRes;
extern int __cdecl DoesModelResourceExist(const char* szModelName);

class CModelPart {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual int LoadAnimation(const char* szModelName, int bStunt); // +0x28
};

class CModelController {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CModelPart* GetModelPart(int nPartId); // +0x0c
};

class CNWSCreature {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual CModelController* GetModelController(); // +0xcc

    int GetAppearanceType();
    int CanLoadModel(CExoString* pModelName, CModelPart* pPart, int nFlags);
    int LoadAreaAnimations();
};

int CNWSCreature::LoadAreaAnimations() {
    CExoString sModelName;
    int bResult = 0;

    if (!GetModelController()) {
        return 0;
    }

    CModelPart* pMainModel = GetModelController()->GetModelPart(0xff);
    CModelPart* pSubModel = GetModelController()->GetModelPart(0xfe);

    if (!pMainModel) {
        return 0;
    }

    CNWSArea* pArea = g_pAppManager->GetDataManager()->GetCurrentArea();
    sModelName = pArea->m_resArea.GetResRefStr();
    if (CanLoadModel(&sModelName, pMainModel, 0)) {
        bResult = pMainModel->LoadAnimation(sModelName.CStr(), 0) || bResult;
        if (pSubModel && CanLoadModel(&sModelName, pSubModel, 0)) {
            bResult = pSubModel->LoadAnimation(sModelName.CStr(), 0) || bResult;
        }
    }

    int bSavedFlag = g_bSuppressMissingRes;
    g_bSuppressMissingRes = 1;
    sModelName = "S_Area_";
    if (DoesModelResourceExist(sModelName.CStr())) {
        if (CanLoadModel(&sModelName, pMainModel, 0)) {
            bResult = pMainModel->LoadAnimation(sModelName.CStr(), 0) || bResult;
            if (pSubModel && CanLoadModel(&sModelName, pSubModel, 0)) {
                bResult = pSubModel->LoadAnimation(sModelName.CStr(), 0) || bResult;
            }
        }
    }
    g_bSuppressMissingRes = bSavedFlag;

    if (g_pRulesSystem->m_p2DAManager->GetTableChecked(3)->GetCExoStringEntry(GetAppearanceType(), "AreaStuntModel", &sModelName)
        && CanLoadModel(&sModelName, pMainModel, 0)) {
        bResult = pMainModel->LoadAnimation(sModelName.CStr(), 1) && bResult;
        if (pSubModel && CanLoadModel(&sModelName, pSubModel, 0)) {
            bResult = pSubModel->LoadAnimation(sModelName.CStr(), 1) || bResult;
        }
    }

    return bResult;
}
