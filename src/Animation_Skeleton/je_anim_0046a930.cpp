// Function: je_anim_0046a930
// Address:  0x0046a930 (2612 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:38:30.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046a930
/*
 * Notes:
 * Role & Subsystem:
 * Constructor CStyleAnimStorage::CStyleAnimStorage(int nStyleId, int nStorageFlags) loads the per-martial-style animation and sound event metadata table in Jade Empire's Animation/Skeleton subsystem (source file .\cstyleanimstorage.cpp). Each style owns an array of 204-byte SStyleAnimEntry records populated from Excel (development override), a 2DA table, or a pre-baked binary AAI resource.
 * 
 * Parameters & Key Struct Layout:
 * - nStyleId (arg 1): Row index in the master styles 2DA table (table ID 0x4d).
 * - nStorageFlags (arg 2): Storage configuration flags stored at this+0x0c.
 * - CStyleAnimStorage fields: m_pEntries (+0x00, SStyleAnimEntry*), m_nNumEntries (+0x04), m_nStyleId (+0x08), m_nStorageFlags (+0x0c).
 * - SStyleAnimEntry (0xcc = 204 bytes): holds m_sAnimName (+0x00), timing floats (+0x0c..+0x14), animation type/group/next/cancel/hit ints (+0x18..+0x28), m_sFollowUpAnim (+0x2c), frame/loop/damage/sound/effect/hit counts (+0x38..+0x50), sound CResRef (+0x54) and CExoString tag (+0x64), event/delay/float parameters (+0x70..+0x90), cost/boolean flags (+0x94..+0xa0), and combat feedback fields (+0xa4..+0xc8).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes members and fetches master styles table 0x4d via g_pRules->m_pTables->GetTable(0x4d), querying the "UseExcel" integer column for nStyleId.
 * 2. When global Excel mode is active and UseExcel is non-zero, reads "Workbook" and "AnimSoundWorksheet" and tries animTable.LoadFromExcel().
 * 3. If not loaded, reads "AnimSound2DA", assigns the CResRef to animTable, and calls animTable.Load2DArray().
 * 4. If still not loaded, formats "AAI_%d" into a 256-byte stack buffer, constructs a scoped CResAnimInfo, demands its binary payload, and invokes LoadFromBinary() on success. If that also fails, logs "Could not find 2da for CStyleAnimStorage %d." (line 0x15f of .\cstyleanimstorage.cpp) via g_pExoBase->m_pDebug->LogError and allocates a single default SStyleAnimEntry[1].
 * 5. Otherwise allocates SStyleAnimEntry[animTable.m_nNumRows] and iterates over all rows, populating columns 1..41 through SStyleAnimEntry inline setters, applying defaults (0, -1, -1.0f, and normalized 0/1 booleans) whenever optional cells are absent.
 * 
 * Compiler Codegen Notes:
 * - Built with /O2 /GS /EHsc /G7 (12-state SEH unwind table, sub esp, 0x1ec). C2DA uses multiple inheritance (CRes2DAHelper at +0x00, C2DABase at +0x1c, m_nNumRows at +0x2c) with embedded CResRef char[16] buffers placing szBuffer (-0x110), resInfo (-0x130), and animTable (-0x1b4) above sWorksheet (-0x1c0).
 * - Inline SStyleAnimEntry::SetXxx() setters produce the exact /G7 add eax, edi + integer float-copy stores across all 41 columns; implicit CExoString->CResRef conversion in 1-arg SetResRef produces lea edx,[esp+0x34] before push edx; caching bHasTrail on column 40 yields cmp eax, ebx.
 */

#include <stdio.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

class CResRef {
public:
    char m_szName[16];

    CResRef(const CExoString& sName);
    CResRef(const char* szName);
    CResRef operator=(const CExoString& sName);
};

class CExoDebug {
public:
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nHeaderPad[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class C2DABase {
public:
    int m_nBasePad[4];
    int m_nNumRows; // +0x10 (+0x2c in C2DA)
    int m_nNumCols; // +0x14

    int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class CRes2DAHelper {
public:
    int m_nHelperPad[3];
    CResRef m_resRef; // 0x1c bytes total
    void SetResRefInternal(const CResRef& resRef, int bFlag);
    void SetResRef(const CResRef& resRef) { SetResRefInternal(resRef, 0); }
};

class C2DA : public CRes2DAHelper, public C2DABase {
public:
    int m_nTailPad[19]; // total 0x84 bytes (0x1c + 0x18 + 0x4c = 0x80? Wait: 0x54..0xd7 = 0x84 => 0x84 - 0x1c - 0x18 = 0x50 = 20 ints!)
    int m_nExtraPad;

    C2DA();
    ~C2DA();
    int Load2DArray();
    int LoadFromExcel(const CExoString& sWorkbook, const CExoString& sWorksheet);
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* pOut);
    int GetINTEntry(int nRow, const CExoString& sCol, int* pOut);
    int GetFLOATEntry(int nRow, int nCol, float* pOut);
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class C2DATableList {
public:
    int m_nHeaderPad[4];
    int m_bExcelEnabled; // +0x10
    int IsExcelEnabled() { return m_bExcelEnabled; }

    C2DA* GetTable(int nTableId);
};

struct CNWRules {
    C2DATableList* m_pTables; // +0x00
    C2DATableList* GetTables() { return m_pTables; }
};

extern CNWRules* g_pRules;

class CResAnimInfo {
public:
    CResRef m_resRef;
    int m_nData[4]; // 0x20 bytes

    CResAnimInfo(const CResRef& resRef);
    ~CResAnimInfo();
    int Demand();
    void* GetData();
    void Release();
};

struct SStyleAnimEntry {
    CExoString m_sAnimName;        // +0x00
    float m_fBlendTime;            // +0x0c
    float m_fPlayRate;             // +0x10
    float m_fImpactTime;           // +0x14
    int m_nAnimType;               // +0x18
    int m_nAnimGroup;              // +0x1c
    int m_nNextAnim;               // +0x20
    int m_nCancelFrame;            // +0x24
    int m_nHitFrame;               // +0x28
    CExoString m_sFollowUpAnim;    // +0x2c
    int m_nStartFrame;             // +0x38
    int m_nEndFrame;               // +0x3c
    int m_nLoopCount;              // +0x40
    int m_nDamageType;             // +0x44
    int m_nSoundFlags;             // +0x48
    int m_nEffectFlags;            // +0x4c
    int m_nHitCount;               // +0x50
    CResRef m_resSound;            // +0x54
    CExoString m_sSoundTag;        // +0x64
    int m_nSoundEvent;             // +0x70
    float m_fSoundVolume;          // +0x74
    int m_nSoundDelay;             // +0x78
    int m_nSecondaryEvent;         // +0x7c
    int m_nPrimaryEvent;           // +0x80
    int m_nTertiaryEvent;          // +0x84
    int m_bCanInterrupt;           // +0x88
    int m_bCanBlock;               // +0x8c
    float m_fRangeScale;           // +0x90
    int m_nChiCost;                // +0x94
    int m_nFocusCost;              // +0x98
    int m_bIsAreaAttack;           // +0x9c
    int m_bIsHarmonic;             // +0xa0
    int m_nKnockbackType;          // +0xa4
    int m_nStunDuration;           // +0xa8
    int m_nComboWindow;            // +0xac
    int m_nTransitionFlags;        // +0xb0
    float m_fMoveSpeed;            // +0xb4
    int m_nCameraShake;            // +0xb8
    int m_nRumbleIntensity;        // +0xbc
    int m_nBlurFrames;             // +0xc0
    int m_nWeaponTrail;            // +0xc4
    int m_nPriority;               // +0xc8

    void SetAnimName(const CExoString& s) { m_sAnimName = s; }
    void SetBlendTime(float f) { m_fBlendTime = f; }
    void SetPlayRate(float f) { m_fPlayRate = f; }
    void SetImpactTime(float f) { m_fImpactTime = f; }
    void SetAnimType(int n) { m_nAnimType = n; }
    void SetAnimGroup(int n) { m_nAnimGroup = n; }
    void SetNextAnim(int n) { m_nNextAnim = n; }
    void SetCancelFrame(int n) { m_nCancelFrame = n; }
    void SetHitFrame(int n) { m_nHitFrame = n; }
    void SetFollowUpAnim(const CExoString& s) { m_sFollowUpAnim = s; }
    void SetStartFrame(int n) { m_nStartFrame = n; }
    void SetEndFrame(int n) { m_nEndFrame = n; }
    void SetLoopCount(int n) { m_nLoopCount = n; }
    void SetDamageType(int n) { m_nDamageType = n; }
    void SetSoundFlags(int n) { m_nSoundFlags = n; }
    void SetEffectFlags(int n) { m_nEffectFlags = n; }
    void SetHitCount(int n) { m_nHitCount = n; }
    void SetSoundRes(const CExoString& s) { m_resSound = s; }
    void SetSoundTag(const CExoString& s) { m_sSoundTag = s; }
    void SetSoundEvent(int n) { m_nSoundEvent = n; }
    void SetSoundVolume(float f) { m_fSoundVolume = f; }
    void SetSoundDelay(int n) { m_nSoundDelay = n; }
    void SetPrimaryEvent(int n) { m_nPrimaryEvent = n; }
    void SetSecondaryEvent(int n) { m_nSecondaryEvent = n; }
    void SetTertiaryEvent(int n) { m_nTertiaryEvent = n; }
    void SetCanInterrupt(int b) { m_bCanInterrupt = b; }
    void SetCanBlock(int b) { m_bCanBlock = b; }
    void SetRangeScale(float f) { m_fRangeScale = f; }
    void SetChiCost(int n) { m_nChiCost = n; }
    void SetFocusCost(int n) { m_nFocusCost = n; }
    void SetIsAreaAttack(int b) { m_bIsAreaAttack = b; }
    void SetIsHarmonic(int b) { m_bIsHarmonic = b; }
    void SetKnockbackType(int n) { m_nKnockbackType = n; }
    void SetStunDuration(int n) { m_nStunDuration = n; }
    void SetComboWindow(int n) { m_nComboWindow = n; }
    void SetTransitionFlags(int n) { m_nTransitionFlags = n; }
    void SetMoveSpeed(float f) { m_fMoveSpeed = f; }
    void SetCameraShake(int n) { m_nCameraShake = n; }
    void SetRumbleIntensity(int n) { m_nRumbleIntensity = n; }
    void SetBlurFrames(int n) { m_nBlurFrames = n; }
    void SetWeaponTrail(int n) { m_nWeaponTrail = n; }
    void SetPriority(int n) { m_nPriority = n; }

    SStyleAnimEntry();
    ~SStyleAnimEntry();
};

class CStyleAnimStorage {
public:
    SStyleAnimEntry* m_pEntries;   // +0x00
    int m_nNumEntries;             // +0x04
    int m_nStyleId;                // +0x08
    int m_nStorageFlags;           // +0x0c

    void LoadFromBinary(void* pData);
    CStyleAnimStorage(int nStyleId, int nStorageFlags);
};

CStyleAnimStorage::CStyleAnimStorage(int nStyleId, int nStorageFlags)
{
    m_nStorageFlags = nStorageFlags;
    m_nStyleId = nStyleId;
    m_pEntries = 0;
    m_nNumEntries = 0;

    C2DA* pStylesTable = g_pRules->m_pTables->GetTable(0x4d);
    int bUseExcel = 0;
    pStylesTable->GetINTEntry(nStyleId, "UseExcel", &bUseExcel);

    CExoString sCell;
    C2DA animTable;
    int bNeedLoad = 1;

    if (g_pRules->GetTables()->IsExcelEnabled() && bUseExcel) {
        CExoString sWorkbook;
        CExoString sWorksheet;
        pStylesTable->GetCExoStringEntry(nStyleId, "Workbook", &sWorkbook);
        pStylesTable->GetCExoStringEntry(nStyleId, "AnimSoundWorksheet", &sWorksheet);
        bNeedLoad = !animTable.LoadFromExcel(sWorkbook, sWorksheet);
    }

    if (bNeedLoad) {
        CExoString sTableName;
        pStylesTable->GetCExoStringEntry(nStyleId, "AnimSound2DA", &sTableName);
        animTable.SetResRef(sTableName);
        bNeedLoad = !animTable.Load2DArray();
    }

    if (bNeedLoad) {
        char szBuffer[256];
        sprintf(szBuffer, "AAI_%d", nStyleId);
        {
            int bBinaryLoaded = 0;
            CResAnimInfo resInfo(szBuffer);
            if (resInfo.Demand()) {
                void* pData = resInfo.GetData();
                if (pData) {
                    LoadFromBinary(pData);
                    bBinaryLoaded = 1;
                }
                resInfo.Release();
                if (bBinaryLoaded) {
                    return;
                }
            }
        }
        sprintf(szBuffer, "Could not find 2da for CStyleAnimStorage %d.", nStyleId);
        CExoDebug* pDebug = g_pExoBase->m_pDebug;
        pDebug->LogError(0x15f, ".\\cstyleanimstorage.cpp", szBuffer);
        m_nNumEntries = 1;
        m_pEntries = new SStyleAnimEntry[1];
        return;
    }

    int nVal;
    float fVal;
    m_nNumEntries = animTable.m_nNumRows;
    m_pEntries = new SStyleAnimEntry[m_nNumEntries];

    for (int i = 0; i < m_nNumEntries; i++) {

        animTable.C2DABase::GetCExoStringEntry(i, 1, &sCell);
        m_pEntries[i].SetAnimName(sCell);

        if (animTable.GetFLOATEntry(i, 2, &fVal)) {
            m_pEntries[i].SetBlendTime(fVal);
        }
        animTable.GetFLOATEntry(i, 3, &fVal);
        m_pEntries[i].SetPlayRate(fVal);
        animTable.GetFLOATEntry(i, 4, &fVal);
        m_pEntries[i].SetImpactTime(fVal);

        animTable.GetINTEntry(i, 5, &nVal);
        m_pEntries[i].SetAnimType(nVal);
        animTable.GetINTEntry(i, 6, &nVal);
        m_pEntries[i].SetAnimGroup(nVal);
        animTable.GetINTEntry(i, 7, &nVal);
        m_pEntries[i].SetNextAnim(nVal);
        animTable.GetINTEntry(i, 8, &nVal);
        m_pEntries[i].SetCancelFrame(nVal);
        animTable.GetINTEntry(i, 9, &nVal);
        m_pEntries[i].SetHitFrame(nVal);

        animTable.C2DABase::GetCExoStringEntry(i, 10, &sCell);
        m_pEntries[i].SetFollowUpAnim(sCell);

        animTable.GetINTEntry(i, 11, &nVal);
        m_pEntries[i].SetStartFrame(nVal);
        animTable.GetINTEntry(i, 12, &nVal);
        m_pEntries[i].SetEndFrame(nVal);
        animTable.GetINTEntry(i, 13, &nVal);
        m_pEntries[i].SetLoopCount(nVal);
        if (animTable.GetINTEntry(i, 14, &nVal)) {
            m_pEntries[i].SetDamageType(nVal);
        }
        if (!animTable.GetINTEntry(i, 15, &nVal)) {
            m_pEntries[i].SetSoundFlags(0);
        } else {
            m_pEntries[i].SetSoundFlags(nVal);
        }
        if (!animTable.GetINTEntry(i, 16, &nVal)) {
            m_pEntries[i].SetEffectFlags(0);
        } else {
            m_pEntries[i].SetEffectFlags(nVal);
        }
        animTable.GetINTEntry(i, 17, &nVal);
        m_pEntries[i].SetHitCount(nVal);

        animTable.C2DABase::GetCExoStringEntry(i, 18, &sCell);
        m_pEntries[i].SetSoundRes(sCell);
        m_pEntries[i].SetSoundTag(sCell);

        if (!animTable.GetINTEntry(i, 19, &nVal)) {
            nVal = -1;
        }
        m_pEntries[i].SetSoundEvent(nVal);

        animTable.GetFLOATEntry(i, 20, &fVal);
        m_pEntries[i].SetSoundVolume(fVal);
        animTable.GetINTEntry(i, 21, &nVal);
        m_pEntries[i].SetSoundDelay(nVal);

        if (!animTable.GetINTEntry(i, 22, &nVal)) {
            nVal = -1;
        }
        m_pEntries[i].SetPrimaryEvent(nVal);
        if (!animTable.GetINTEntry(i, 23, &nVal)) {
            nVal = -1;
        }
        m_pEntries[i].SetSecondaryEvent(nVal);
        if (!animTable.GetINTEntry(i, 24, &nVal)) {
            nVal = -1;
        }
        m_pEntries[i].SetTertiaryEvent(nVal);

        if (!animTable.GetINTEntry(i, 25, &nVal)) {
            nVal = 0;
        }
        if (nVal) {
            m_pEntries[i].SetCanInterrupt(1);
        } else {
            m_pEntries[i].SetCanInterrupt(0);
        }

        if (!animTable.GetINTEntry(i, 26, &nVal)) {
            nVal = 0;
        }
        if (nVal) {
            m_pEntries[i].SetCanBlock(1);
        } else {
            m_pEntries[i].SetCanBlock(0);
        }

        if (!animTable.GetFLOATEntry(i, 27, &fVal)) {
            fVal = -1.0f;
        }
        m_pEntries[i].SetRangeScale(fVal);

        if (!animTable.GetINTEntry(i, 28, &nVal)) {
            nVal = 0;
        }
        m_pEntries[i].SetChiCost(nVal);
        if (!animTable.GetINTEntry(i, 29, &nVal)) {
            nVal = 0;
        }
        m_pEntries[i].SetFocusCost(nVal);

        if (!animTable.GetINTEntry(i, 30, &nVal)) {
            nVal = 0;
        }
        if (nVal) {
            m_pEntries[i].SetIsAreaAttack(1);
        } else {
            m_pEntries[i].SetIsAreaAttack(0);
        }

        if (!animTable.GetINTEntry(i, 31, &nVal)) {
            nVal = 0;
        }
        if (nVal) {
            m_pEntries[i].SetIsHarmonic(1);
        } else {
            m_pEntries[i].SetIsHarmonic(0);
        }

        animTable.GetINTEntry(i, 32, &nVal);
        m_pEntries[i].SetKnockbackType(nVal);
        animTable.GetINTEntry(i, 33, &nVal);
        m_pEntries[i].SetStunDuration(nVal);
        animTable.GetINTEntry(i, 34, &nVal);
        m_pEntries[i].SetComboWindow(nVal);
        animTable.GetINTEntry(i, 35, &nVal);
        m_pEntries[i].SetTransitionFlags(nVal);

        animTable.GetFLOATEntry(i, 36, &fVal);
        m_pEntries[i].SetMoveSpeed(fVal);

        animTable.GetINTEntry(i, 37, &nVal);
        m_pEntries[i].SetCameraShake(nVal);
        animTable.GetINTEntry(i, 38, &nVal);
        m_pEntries[i].SetRumbleIntensity(nVal);
        animTable.GetINTEntry(i, 39, &nVal);
        m_pEntries[i].SetBlurFrames(nVal);

        int bHasTrail = animTable.GetINTEntry(i, 40, &nVal);
        if (!bHasTrail) {
            nVal = 0;
        }
        m_pEntries[i].SetWeaponTrail(nVal);
        animTable.GetINTEntry(i, 41, &nVal);
        m_pEntries[i].SetPriority(nVal);
    }
}
