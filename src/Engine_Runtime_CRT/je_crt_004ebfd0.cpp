// Function: je_crt_004ebfd0
// Address:  0x004ebfd0 (1321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:56:17.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ebfd0
/*
 * Notes:
 * CPartyFollowerManager::InitializeFollowerFromTable (0x004ebfd0, 1,321 bytes) configures a party follower creature from its character-specific 2DA progression table and registers it in the active follower system.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CPartyFollowerManager containing CStyleRegistry at +0x464 and an array of CFollowerSlot entries (stride 0x8c) starting at +0xa28. Each CFollowerSlot stores m_sTag (+0x00, 12-byte Aurora string), m_nLevel (+0x18, byte row index), m_nSupportEffect (+0x34), m_nSupportEffectParam (+0x38), m_fStatMax (+0x3c), and m_oidCreature (+0x40).
 * - nSlotIndex (+0x04): Follower slot index into m_aFollowers[].
 * - pCreature (+0x08): Target CNWSCreature instance (m_oidObjectId at +0x08, m_sTag at +0x20, m_nState64C at +0x64c, virtual GetFactionState at +0x7c, IsActiveInParty at +0x94, SetMaxHealth/Chi/Focus at +0xf0/+0xf4/+0xf8, GetCurrentStyleIndex at +0x120).
 * - bApplyAdvanceInfo (+0x0c): Non-zero to query and apply the AdvanceInfo column to the follower's active combat style.
 * 
 * Algorithm & Side Effects:
 * 1. Copies the slot tag onto pCreature->m_sTag, records pCreature->m_oidObjectId into the slot, clears existing combat styles, and strips the trailing 5 characters from the tag to form the follower 2DA resref.
 * 2. Allocates and loads both the follower progression C2DA and the shared "henchstyles" C2DA (each 0x84 bytes, with C++ EH unwind states 0 through 12 across local strings, new C2DA, and temporary column-name strings).
 * 3. Reads "STYLE0" for row m_nLevel; when not -1, adds and activates the style via pStyles2DA. If bApplyAdvanceInfo is set and "AdvanceInfo" > 0, resolves the style instance from m_StyleRegistry, applies style advancement, recalculates stats, and refreshes active visuals if pCreature->IsActiveInParty() is true.
 * 4. Reads float columns "HEALTH", "CHI", "FOCUS", and "STATMAX", updating max (truncated via inline x87 control-word fistp) and current vitals as well as m_fStatMax, then reads integer columns "SupportEffect" and "SupportEffectParam".
 * 5. Unloads and deletes both 2DA objects, registers the follower tag and object ID with g_pServerApp->m_pFollowerRegistry (+0xa0), transitions the creature's faction to 7 (invoking OnFactionChanged), sets behavior flag 4, clears m_nState64C, and switches animation mode to 0xd.
 * 
 * Compiler Codegen Note:
 * Implicit CResRef and column-name string conversions eliminate temporary stack copies (matching the exact 0x3c local frame), and reading pCreature->GetObjectId() through an inline getter matches MSVC 7.1's exact scratch-register phase at the follower registration and cleanup sequence.
 */

#include "je_common.h"

class CAuroraString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolIndex;

    CAuroraString();
    CAuroraString(const char* pText);
    ~CAuroraString();
    CAuroraString& operator=(const CAuroraString& sOther);
    int GetLength() const;
    CAuroraString Left(int nCount) const;
};

class CAuroraResRef {
public:
    char m_szResRef[16];

    CAuroraResRef(const CAuroraString& sName);
    CAuroraResRef(const char* pName);
};

class C2DA {
public:
    unsigned char m_data[0x80];

    C2DA(CAuroraResRef resRef, int bSetAutoRequest);
    virtual ~C2DA();
    int Load2DArray();
    void Unload2DArray();
    int GetINTEntry(int nRow, const CAuroraString& sColumn, int* pValue);
    int GetFLOATEntry(int nRow, const CAuroraString& sColumn, float* pValue);
};

class CCombatStyleInstance {
public:
    void RecalculateStats();
    void RefreshActiveVisuals();
};

class CStyleRegistry {
public:
    CCombatStyleInstance** GetStyleEntry(int nStyleIndex);
};

class CFactionState {
public:
    unsigned char m_pad00[0x8];
    int m_nFactionId;

    void OnFactionChanged(int nOldFaction, int nNewFaction);
};

class CNWSCreature {
public:
    unsigned int m_nPad04;
    unsigned int m_oidObjectId;
    unsigned char m_pad0C[0x14];
    CAuroraString m_sTag;
    unsigned char m_pad2C[0x620];
    int m_nState64C;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CFactionState* GetFactionState();          // +0x7c
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual int IsActiveInParty();                     // +0x94
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void SetMaxHealth(int nMaxHealth);         // +0xf0
    virtual void SetMaxChi(int nMaxChi);               // +0xf4
    virtual void SetMaxFocus(int nMaxFocus);           // +0xf8
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual int GetCurrentStyleIndex();                // +0x120

    unsigned int GetObjectId() const { return m_oidObjectId; }
    void ClearCombatStyles();
    void AddCombatStyle(int nStyleId, C2DA* pStyles2DA);
    void SetActiveStyle(int nStyleId, C2DA* pStyles2DA);
    void ApplyStyleAdvance(CCombatStyleInstance* pStyle, int nAdvanceInfo);
    void SetCurrentHealth(float fHealth, int bNotify);
    void SetCurrentChi(float fChi, int bNotify);
    void SetCurrentFocus(float fFocus);
    void SetBehaviorFlag(int nFlag);
    void SetAnimationMode(int nMode);
};

class CFollowerRegistry {
public:
    void RegisterFollowerTag(CAuroraString* pTag, unsigned int oidCreature, int bActive);
};

class CServerExoAppInternal {
public:
    unsigned char m_pad00[0xa0];
    CFollowerRegistry* m_pFollowerRegistry;
};

extern CServerExoAppInternal* g_pServerApp;

struct CFollowerSlot {
    CAuroraString m_sTag;
    unsigned char m_pad0C[0x0c];
    unsigned char m_nLevel;
    unsigned char m_pad19[0x1b];
    int m_nSupportEffect;
    int m_nSupportEffectParam;
    float m_fStatMax;
    unsigned int m_oidCreature;
    unsigned char m_pad44[0x48];
};

class CPartyFollowerManager {
public:
    unsigned char m_pad000[0x464];
    CStyleRegistry m_StyleRegistry;
    unsigned char m_pad468[0x5c0];
    CFollowerSlot m_aFollowers[16];

    void InitializeFollowerFromTable(int nSlotIndex, CNWSCreature* pCreature, int bApplyAdvanceInfo);
};

void CPartyFollowerManager::InitializeFollowerFromTable(int nSlotIndex, CNWSCreature* pCreature, int bApplyAdvanceInfo) {
    CAuroraString sTableName;
    CAuroraString sUnused;

    pCreature->m_sTag = m_aFollowers[nSlotIndex].m_sTag;
    m_aFollowers[nSlotIndex].m_oidCreature = pCreature->m_oidObjectId;
    pCreature->ClearCombatStyles();

    sTableName = m_aFollowers[nSlotIndex].m_sTag;
    sTableName = sTableName.Left(sTableName.GetLength() - 5);

    unsigned char nLevel = m_aFollowers[nSlotIndex].m_nLevel;

    C2DA* pFollower2DA = new C2DA(sTableName, 0);
    pFollower2DA->Load2DArray();

    C2DA* pStyles2DA = new C2DA("henchstyles", 0);
    pStyles2DA->Load2DArray();

    int nStyleId;
    pFollower2DA->GetINTEntry(nLevel, "STYLE0", &nStyleId);
    if (nStyleId != -1) {
        pCreature->AddCombatStyle(nStyleId, pStyles2DA);
        pCreature->SetActiveStyle(nStyleId, pStyles2DA);
        if (bApplyAdvanceInfo) {
            int nAdvanceInfo = -1;
            pFollower2DA->GetINTEntry(nLevel, "AdvanceInfo", &nAdvanceInfo);
            if (nAdvanceInfo > 0) {
                CCombatStyleInstance* pStyle = *m_StyleRegistry.GetStyleEntry(pCreature->GetCurrentStyleIndex());
                pCreature->ApplyStyleAdvance(pStyle, nAdvanceInfo);
                pStyle->RecalculateStats();
                if (pCreature->IsActiveInParty()) {
                    pStyle->RefreshActiveVisuals();
                }
            }
        }
    }

    float fStat;
    pFollower2DA->GetFLOATEntry(nLevel, "HEALTH", &fStat);
    pCreature->SetMaxHealth((int)fStat);
    pCreature->SetCurrentHealth(fStat, 0);

    pFollower2DA->GetFLOATEntry(nLevel, "CHI", &fStat);
    pCreature->SetMaxChi((int)fStat);
    pCreature->SetCurrentChi(fStat, 0);

    pFollower2DA->GetFLOATEntry(nLevel, "FOCUS", &fStat);
    pCreature->SetMaxFocus((int)fStat);
    pCreature->SetCurrentFocus(fStat);

    pFollower2DA->GetFLOATEntry(nLevel, "STATMAX", &fStat);
    m_aFollowers[nSlotIndex].m_fStatMax = fStat;

    int nSupportVal;
    pFollower2DA->GetINTEntry(nLevel, "SupportEffect", &nSupportVal);
    m_aFollowers[nSlotIndex].m_nSupportEffect = nSupportVal;

    pFollower2DA->GetINTEntry(nLevel, "SupportEffectParam", &nSupportVal);
    m_aFollowers[nSlotIndex].m_nSupportEffectParam = nSupportVal;

    pStyles2DA->Unload2DArray();
    delete pStyles2DA;

    g_pServerApp->m_pFollowerRegistry->RegisterFollowerTag(&pCreature->m_sTag, pCreature->GetObjectId(), 1);

    pFollower2DA->Unload2DArray();
    delete pFollower2DA;

    CFactionState* pFaction = pCreature->GetFactionState();
    pFaction->OnFactionChanged(pFaction->m_nFactionId, 7);
    pFaction->m_nFactionId = 7;

    pCreature->SetBehaviorFlag(4);
    pCreature->m_nState64C = 0;
    pCreature->SetAnimationMode(0xd);
}
