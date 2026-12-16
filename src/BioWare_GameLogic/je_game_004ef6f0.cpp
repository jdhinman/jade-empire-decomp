// Function: je_game_004ef6f0
// Address:  0x004ef6f0 (973 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:36:19.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ef6f0
/*
 * Notes:
 * Subsystem & Purpose: CPlayerCreature::CleanHenchmenCombatMode (VA 0x004ef6f0, 973 bytes, BioWare_GameLogic.cpp / cplayercreature.cpp) tears down a follower/henchman combat mode when exiting combat or switching support state. It ends combat on the follower combat controller, optionally plays the support transition animation if state 0x35 is active, strips all active effects on the player created by the follower and immediately stops visual effect 0x0A owned by the follower, looks up the follower combat mode effect in 2DA table 0x50 column 6 to remove it, executes any queued henchman swap (m_nPendingHenchman != 0xFF when !bPlayTransition) complete with VFX 0x1FA8 on HeadBone/Root, animation channel 0xFF/0xFE resets, and 0.5s model fade-in, accumulates elapsed combat time in seconds, marks creature flag 0x40, and clears AI m_nLastTarget to -1.
 * Calling Convention & Registers: __thiscall (ret 0x8, 2 stack args: int nHenchIndex in ebx, int bPlayTransition at [esp+0x60]; this in esi; local pCreature in ebp; &pCreature->m_oid cached in edi; local_frame=0x3c with SEH frame for CExoString temporaries).
 * Key Struct Layouts & Callees: CPlayerCreature uses #pragma pack(push, 4) so m_nCombatStartTime sits at +0x1168 (not 8-byte aligned to +0x1168/0x1170 shift); SHenchmanSlot m_aHenchmen[13] starts at +0xA28 with 0x8C (140-byte) stride (m_fCombatTime +0x28, m_nCombatMode +0x2C); m_nSelectedHenchman +0x1144, m_nPendingHenchman +0x1174, m_nPendingSubtype +0x1178. CCreature has m_nFlags +0x04, CObjectId m_oid +0x08, m_vPosition +0x44, m_vOrientation +0x50, m_pAI +0x358 (m_nLastTarget +0x338), m_pCombat +0x620, m_nAnimState +0x73A, m_bNeedsFadeIn +0x7A0. Key callees: GetHenchmanObject (0x004e8220), PlayHenchmanSupportTransitionAnimation (0x004e6d20), virtual GetEffectList() (vtable +0x80, 0 args) chained to CEffectList::RemoveEffectsByCreator (0x004e0bc0, 1 uint32 arg), StopVisualEffectsByOwner (0x005039c0), RestoreHenchmanStats (0x004ec620), ActivateHenchman (0x004eef00), IsInCutscene (0x0040ee80), AttachEffect (0x004e3db0), CTimer::GetMicroseconds (0x004a5750).
 * Edge Cases & Invariants: Out-of-range nHenchIndex (<0 or >=13) or null follower immediately returns; pending henchman swaps only trigger when !bPlayTransition and the currently selected henchman matches pCreature; if the new follower has no loaded CModel yet, m_bNeedsFadeIn is deferred to 1.
 * MSVC .NET 2003 Codegen Rationale: Modeling vtable[+0x80] (GetEffectList) as a 0-argument virtual method chained into the 1-argument callee RemoveEffectsByCreator(pCreature->m_oid) (matching je_crt_004e0bc0) causes MSVC 7.1 (/O2 /Ob2 /Oi /Oy /GS /EHsc) to evaluate and push pCreature->m_oid via CObjectId::operator unsigned int() into eax first, then load the vtable pointer into eax (mov eax, [esi]; mov ecx, esi; call [eax+0x80]) without hoisting into edx. Combined with CObjectId self-check copy ctor, explicit local pCombat and pTables, and #pragma pack(push, 4), this produces a 100% byte-exact match.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CObjectId {
    unsigned int m_id;

    operator unsigned int() const { return m_id; }

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

extern CObjectId g_InvalidObjectId;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* sText);
    ~CExoString();
};

class C2DA {
public:
    int GetINTEntry(int nRow, int nCol, int* pOutValue);
};

class C2DATableList {
public:
    C2DA* GetTable(int nTableId);
};

class CRules {
public:
    C2DATableList* m_pTables;
};

extern CRules* g_pRules;

class CTimer {
public:
    unsigned __int64 GetMicroseconds();
};

class CClientApp {
public:
    unsigned char m_pad00[0xD0];
    CTimer* m_pTimer; // +0xD0
};

extern CClientApp* g_pClientApp;

class CCombatController {
public:
    void EndCombat();
};

class CCreatureAI {
public:
    unsigned char m_pad000[0x338];
    int m_nLastTarget; // +0x338
};

class CAnimController {
public:
    virtual void VFunc000(); virtual void VFunc004(); virtual void VFunc008(); virtual void VFunc00C();
    virtual void VFunc010(); virtual void VFunc014(); virtual void VFunc018(); virtual void VFunc01C();
    virtual void VFunc020(); virtual void VFunc024(); virtual void VFunc028(); virtual void VFunc02C();
    virtual void VFunc030(); virtual void VFunc034(); virtual void VFunc038(); virtual void VFunc03C();
    virtual void VFunc040(); virtual void VFunc044(); virtual void VFunc048(); virtual void VFunc04C();
    virtual void VFunc050(); virtual void VFunc054(); virtual void VFunc058(); virtual void VFunc05C();
    virtual void VFunc060(); virtual void VFunc064(); virtual void VFunc068(); virtual void VFunc06C();
    virtual void VFunc070(); virtual void VFunc074(); virtual void VFunc078(); virtual void VFunc07C();
    virtual void VFunc080(); virtual void VFunc084(); virtual void VFunc088(); virtual void VFunc08C();
    virtual void VFunc090(); virtual void VFunc094(); virtual void VFunc098(); virtual void VFunc09C();
    virtual void VFunc0A0(); virtual void VFunc0A4(); virtual void VFunc0A8(); virtual void VFunc0AC();
    virtual void VFunc0B0(); virtual void VFunc0B4(); virtual void VFunc0B8(); virtual void VFunc0BC();
    virtual void VFunc0C0(); virtual void VFunc0C4(); virtual void VFunc0C8(); virtual void VFunc0CC();
    virtual void VFunc0D0(); virtual void VFunc0D4(); virtual void VFunc0D8(); virtual void VFunc0DC();
    virtual void VFunc0E0(); virtual void VFunc0E4(); virtual void VFunc0E8(); virtual void VFunc0EC();
    virtual void VFunc0F0(); virtual void VFunc0F4(); virtual void VFunc0F8(); virtual void VFunc0FC();
    virtual void VFunc100(); virtual void VFunc104(); virtual void VFunc108(); virtual void VFunc10C();
    virtual void VFunc110();
    virtual void Reset(int nParam); // +0x114
};

class CModel {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08();
    virtual CAnimController* GetAnimController(int nChannel); // +0x0C
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68(); virtual void VFunc6C();
    virtual void VFunc70(); virtual void VFunc74(); virtual void VFunc78();
    virtual void FadeIn(float fTargetAlpha, float fDuration); // +0x7C
};

class CVfxTarget {
public:
    void AttachEffect(int nEffectId, int nP1, int nP2, int nP3, int nP4, int nP5,
                      const CExoString& sBone1, const CExoString& sBone2, const Vector3& vOffset);
};

class CCreature {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68(); virtual void VFunc6C();
    virtual void VFunc70(); virtual void VFunc74(); virtual void VFunc78(); virtual void VFunc7C();
    virtual void VFunc80();
    virtual CVfxTarget* GetVfxTarget(); // +0x84
    virtual void VFunc88(); virtual void VFunc8C(); virtual void VFunc90();
    virtual int IsInScene();            // +0x94
    virtual void VFunc98(); virtual void VFunc9C(); virtual void VFuncA0(); virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void AddToScene();          // +0xAC
    virtual void SetVisible(int bVis);  // +0xB0
    virtual void VFuncB4(); virtual void VFuncB8(); virtual void VFuncBC(); virtual void VFuncC0();
    virtual void VFuncC4(); virtual void VFuncC8();
    virtual CModel* GetModel();         // +0xCC

    unsigned int m_nFlags;              // +0x04
    CObjectId m_oid;                    // +0x08
    unsigned char m_pad0C[0x38];        // +0x0C..+0x43
    Vector3 m_vPosition;                // +0x44..+0x4F
    Vector3 m_vOrientation;             // +0x50..+0x5B
    unsigned char m_pad5C[0x2FC];       // +0x5C..+0x357
    CCreatureAI* m_pAI;                 // +0x358
    unsigned char m_pad35C[0x2C4];      // +0x35C..+0x61F
    CCombatController* m_pCombat;       // +0x620
    unsigned char m_pad624[0x116];      // +0x624..+0x739
    unsigned short m_nAnimState;        // +0x73A
    unsigned char m_pad73C[0x64];       // +0x73C..+0x79F
    int m_bNeedsFadeIn;                 // +0x7A0

    int HasState(int nState);
    void RemoveCombatModeEffect(int nEffectId, int nP1, int nP2, int nFlags);
    void ClearCombatFlag(int nFlag);
};

class CEffectList {
public:
    void RemoveEffectsByCreator(unsigned int oidCreator);
};

void __cdecl StopVisualEffectsByOwner(CObjectId oidOwner, int nEffectId, int bImmediate);

struct SHenchmanSlot {
    unsigned char m_pad00[0x28];
    float m_fCombatTime;                // +0x28
    int m_nCombatMode;                  // +0x2C
    unsigned char m_pad30[0x5C];        // total 0x8C (140 bytes)
};

#pragma pack(push, 4)
class CPlayerCreature {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68(); virtual void VFunc6C();
    virtual void VFunc70(); virtual void VFunc74(); virtual void VFunc78(); virtual void VFunc7C();
    virtual CEffectList* GetEffectList(); // +0x80

    unsigned char m_pad004[0xA24];
    SHenchmanSlot m_aHenchmen[13];      // +0xA28..+0x1143
    unsigned char m_nSelectedHenchman;  // +0x1144
    unsigned char m_pad1145[0x23];      // +0x1145..+0x1167
    unsigned __int64 m_nCombatStartTime; // +0x1168..+0x116F
    unsigned char m_pad1170[4];         // +0x1170..+0x1173
    unsigned char m_nPendingHenchman;   // +0x1174
    unsigned char m_pad1175[3];         // +0x1175..+0x1177
    int m_nPendingSubtype;              // +0x1178

    CCreature* GetHenchmanObject(int nIndex);
    void PlayHenchmanSupportTransitionAnimation(int bFlag, CCreature* pCreature);
    void RestoreHenchmanStats(int nIndex);
    void ActivateHenchman(int nIndex, int nSubtype, Vector3* pPos, Vector3* pOrient, int nP5, CObjectId oid, int nP7, int nP8);
    int IsInCutscene();

    void CleanHenchmenCombatMode(int nHenchIndex, int bPlayTransition);
};
#pragma pack(pop)

void CPlayerCreature::CleanHenchmenCombatMode(int nHenchIndex, int bPlayTransition)
{
    if (nHenchIndex < 0 || nHenchIndex >= 13) {
        return;
    }

    CCreature* pCreature = GetHenchmanObject(nHenchIndex);
    if (!pCreature) {
        return;
    }

    CCombatController* pCombat = pCreature->m_pCombat;
    pCombat->EndCombat();

    if (pCreature->HasState(0x35) && bPlayTransition) {
        PlayHenchmanSupportTransitionAnimation(0, pCreature);
    }

    GetEffectList()->RemoveEffectsByCreator(pCreature->m_oid);
    StopVisualEffectsByOwner(pCreature->m_oid, 0x0A, 1);

    int nEffectId = -1;
    C2DATableList* pTables = g_pRules->m_pTables;
    C2DA* pTable = pTables->GetTable(0x50);
    pTable->GetINTEntry(m_aHenchmen[nHenchIndex].m_nCombatMode, 6, &nEffectId);
    if (nEffectId != -1) {
        pCreature->RemoveCombatModeEffect(nEffectId, 0, -1, 0x40000000);
    }

    if (m_nPendingHenchman != 0xFF && !bPlayTransition) {
        CCreature* pSelected = GetHenchmanObject(m_nSelectedHenchman);
        if (pSelected && pSelected == pCreature) {
            Vector3 vPos = pSelected->m_vPosition;
            Vector3 vOrient = pSelected->m_vOrientation;
            RestoreHenchmanStats(nHenchIndex);
            pSelected->m_nAnimState = 0xFFFF;
            pSelected->SetVisible(0);
            ActivateHenchman(m_nPendingHenchman, m_nPendingSubtype, &vPos, &vOrient, 0, g_InvalidObjectId, 1, 1);
            CCreature* pNewFollower = GetHenchmanObject(m_nPendingHenchman);
            if (pNewFollower) {
                if (!pNewFollower->IsInScene() && !IsInCutscene()) {
                    pNewFollower->AddToScene();
                }
                if (pNewFollower->GetModel()) {
                    pNewFollower->GetVfxTarget()->AttachEffect(0x1FA8, 1, 3, 0, 0, -1, "HeadBone", "Root", Vector3(0.0f, 0.0f, 0.0f));
                    pNewFollower->GetModel()->GetAnimController(0xFF)->Reset(0);
                    if (pNewFollower->GetModel()->GetAnimController(0xFE)) {
                        pNewFollower->GetModel()->GetAnimController(0xFE)->Reset(0);
                    }
                    pNewFollower->GetModel()->FadeIn(1.0f, 0.5f);
                } else {
                    pNewFollower->m_bNeedsFadeIn = 1;
                }
                pNewFollower->ClearCombatFlag(0);
                m_nSelectedHenchman = m_nPendingHenchman;
                m_nPendingHenchman = 0xFF;
                nHenchIndex = m_nSelectedHenchman;
                pCreature = pNewFollower;
            }
        }
    }

    unsigned __int64 nNow = g_pClientApp->m_pTimer->GetMicroseconds();
    m_aHenchmen[nHenchIndex].m_fCombatTime += (float)(nNow - m_nCombatStartTime) * 1e-6f;

    if (pCreature) {
        pCreature->m_nFlags |= 0x40;
        if (pCreature->m_pAI) {
            pCreature->m_pAI->m_nLastTarget = -1;
        }
    }
}
