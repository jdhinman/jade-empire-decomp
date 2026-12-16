// Function: je_game_00504c20
// Address:  0x00504c20 (1638 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:43:10.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00504c20
/*
 * Notes:
 * CCrustEffect::Create (VA 0x00504c20, 1,638 bytes, BioWare_GameLogic.cpp, original source ccrusteffect.cpp, Android signature CCrustEffect::Create(int, CObjectId, EffectLodability, int, int, int, int)) is the static factory that attaches or restarts a visual crust effect (from visualcrusts.2da) on a target game object/creature. Calling convention: __cdecl static method (plain ret, 0 callee-popped args) taking 7 stack parameters (nVisualCrustId, 4-byte CObjectHandle/CObjectId hTarget, nLodability/nDuration, nArg4, bFlag5, bFlag6, bArg7) with a 0x9c-byte SEH-protected stack frame (10 unwind states for CExoString temporaries and new CCrustEffect), returning CCrustEffect* in EAX or NULL on failure/cap. Key struct offsets & globals: g_bCrustEffectsEnabled (master toggle), g_nActiveCrustEffects (hard cap 500), g_lstCrustEffects (CExoArrayList<CCrustEffect*>), g_pRules->m_p2DAManager (+0x00), g_pEngine->m_pSub (+0xb8, flag m_bFlagD4 at +0xd4), g_nCrustModelCol. CCrustEffect (size 0xc8) stores m_nVisualCrustId (+0x0c), m_nArg4 (+0x10), m_nTargetId (+0x18), m_bPostponeable (+0x28), m_bHasPositionEffect (+0x2c), m_nDuration/m_eLodability (+0x34), CExoString m_sAnimName (+0x44), m_nState50 (+0x50), m_nFlags (+0x54), and CExoString m_sSoundName (+0x58). Algorithm & edge cases: Encodes bFlag5/bFlag6 into bitmask nFlags (bit 1 = bFlag5, bit 0 = bFlag6), rejects disabled/capped (>=500)/nVisualCrustId < 2 or missing visualcrusts.2da (warning line 0x7ae). If FindEffect finds an existing crust on hTarget, validates target (destroying on failure), resets it, updates lodability, flags, arg4, sets m_sAnimName = "cessation", clears m_nState50, and restarts. Otherwise allocates a new CCrustEffect (warning line 0x7e3 on OOM), registers it in g_lstCrustEffects, validates target, reads Sound, Postponeable, and pairs of (nodeName, crustId, subId) columns from visualcrusts.2da (resolving "WildCard" prefixes and falling back to positional effects when PositionMdl or model-based crusts apply), and calls StartEffect. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Defining CExoArrayList<CCrustEffect*>::Add(CCrustEffect* const&) as a same-TU __declspec(noinline) template method (mirroring exobase.h template instantiation) lets MSVC 7.1's intra-TU mod-ref analysis spill pEffect directly into [esp+0x1c] before the null check at L100 while keeping pEffect live in ESI across Add, and ordering m_nFlags = nFlags before m_nArg4 = nArg4 in both paths matches all 429/429 instructions (100%, stack_delta=0).
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nHash;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    CExoString Left(int nCount) const;
    int CompareNoCase(const CExoString& sOther) const;
    int IsEmpty() const;
};

struct CExoDebug {
    void Warning(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CVector {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;
};

struct CModelNode {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFunca0();
    virtual void VFunca4();
    virtual void VFunca8();
    virtual void VFuncac();
    virtual CQuaternion GetOrientation(); // +0xb0
};

struct CModel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CModelNode* GetNode(int nNodeId); // +0x0c
};

struct CGameObject {
    unsigned char m_pad04[0x40];
    CVector m_vPosition;                // +0x44

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual int IsValidTarget();        // +0x90
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFunca0();
    virtual void VFunca4();
    virtual void VFunca8();
    virtual void VFuncac();
    virtual void VFuncb0();
    virtual void VFuncb4();
    virtual void VFuncb8();
    virtual void VFuncbc();
    virtual void VFuncc0();
    virtual void VFuncc4();
    virtual void VFuncc8();
    virtual CModel* GetModel();         // +0xcc
};

struct CObjectHandle {
    unsigned long m_nId;

    CObjectHandle(const CObjectHandle& r) {
        if (this != &r) {
            m_nId = r.m_nId;
        }
    }
};

struct C2DATableBase {
    virtual void VFunc00();
    virtual int GetNumColumns();        // +0x04
    virtual void VFunc08();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut); // +0x0c
};

struct C2DA {
    unsigned char m_pad00[0x1c];
    C2DATableBase m_Table;              // +0x1c

    int GetColumnIndex(const CExoString& sColName);
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct C2DAManager {
    C2DA* GetVisualCrusts2DA();
    C2DA* Get2DA(int nTableId);
};

struct CRulesManager {
    C2DAManager* m_p2DAManager;         // +0x00

    int GetCrustRow(int nCrustId);
};

extern CRulesManager* g_pRules;

struct CEngineSub {
    unsigned char m_pad00[0xd4];
    int m_bFlagD4;                      // +0xd4
};

struct CGameEngine {
    unsigned char m_pad00[0xb8];
    CEngineSub* m_pSub;                 // +0xb8
};

extern CGameEngine* g_pEngine;

struct CCrustEffect;

struct CCrustEffectArray {
    CCrustEffect** m_pElements;
    int m_nNum;
    int m_nAlloc;
    void Allocate(int nSize);
    __declspec(noinline) void Add(CCrustEffect* const& pEffect) {
        if (m_nNum == m_nAlloc) Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        m_pElements[m_nNum++] = pEffect;
    }
};

extern int g_bCrustEffectsEnabled;
extern int g_nActiveCrustEffects;
extern CCrustEffectArray g_lstCrustEffects;
extern int g_nCrustModelCol;

struct CCrustEffect {
    unsigned char m_pad00[0x0c];
    int m_nVisualCrustId;               // +0x0c
    int m_nArg4;                        // +0x10
    unsigned char m_pad14[0x04];
    unsigned long m_nTargetId;          // +0x18
    unsigned char m_pad1c[0x0c];
    int m_bPostponeable;                // +0x28
    int m_bHasPositionEffect;           // +0x2c
    unsigned char m_pad30[0x04];
    int m_nDuration;                    // +0x34
    unsigned char m_pad38[0x0c];
    CExoString m_sAnimName;             // +0x44
    int m_nState50;                     // +0x50
    unsigned long m_nFlags;             // +0x54
    CExoString m_sSoundName;            // +0x58
    unsigned char m_pad64[0x64];        // total size = 0xc8

    CCrustEffect();

    static CCrustEffect* FindEffect(CObjectHandle hTarget, int nVisualCrustId, int bFlag);
    static void DestroyEffect(CCrustEffect* pEffect);
    static CCrustEffect* Create(int nVisualCrustId, CObjectHandle hTarget, int nDuration,
                                int nArg4, int bFlag5, int bFlag6, int bArg7);

    CGameObject* GetTargetObject();
    void ResetEffect();
    void ApplyAnimState();
    void StartEffect(int bArg7);
    int ResolveWildCard(CGameObject* pTarget, const CExoString& sNodeName, CExoString* pOut);
    void AddPositionEffect(int nCrustId, int nSubId, const CVector& vPos, const CQuaternion& qRot, int bFlag);
    void AddNodeEffect(CGameObject* pTarget, int nCrustId, int nSubId, const CExoString& sNodeName);
};

CCrustEffect* CCrustEffect::Create(int nVisualCrustId, CObjectHandle hTarget, int nDuration,
                                   int nArg4, int bFlag5, int bFlag6, int bArg7) {
    unsigned long nFlags = 3;
    if (!bFlag5) {
        nFlags = 1;
    }
    if (!bFlag6) {
        nFlags &= ~1;
    }

    if (!g_bCrustEffectsEnabled) {
        return 0;
    }
    if (g_nActiveCrustEffects >= 500) {
        return 0;
    }
    if (nVisualCrustId < 2) {
        return 0;
    }

    C2DA* p2DA = g_pRules->m_p2DAManager->GetVisualCrusts2DA();
    if (!p2DA) {
        g_pExoBase->m_pDebug->Warning(0x7ae, ".\\ccrusteffect.cpp",
                                      "CCrustEffect::Create(): Could Not load visualcrusts.2da");
        return 0;
    }

    CExoString sCessation("cessation");
    CCrustEffect* pEffect = FindEffect(hTarget, nVisualCrustId, 0);
    if (pEffect) {
        CGameObject* pTarget = pEffect->GetTargetObject();
        if (!pTarget || !pTarget->IsValidTarget()) {
            DestroyEffect(pEffect);
            return 0;
        }
        pEffect->ResetEffect();
        pEffect->m_nDuration = nDuration;
        pEffect->m_nFlags = nFlags;
        pEffect->m_nArg4 = nArg4;
        pEffect->m_sAnimName = sCessation;
        pEffect->m_nState50 = 0;
        pEffect->ApplyAnimState();
        pEffect->StartEffect(bArg7);
        return pEffect;
    }

    pEffect = new CCrustEffect();
    if (!pEffect) {
        g_pExoBase->m_pDebug->Warning(0x7e3, ".\\ccrusteffect.cpp",
                                      "CCrustEffect::Create(): Could not allocate effect.");
        return 0;
    }

    pEffect->m_nDuration = nDuration;
    g_lstCrustEffects.Add(pEffect);
    pEffect->m_nTargetId = hTarget.m_nId;
    pEffect->m_nVisualCrustId = nVisualCrustId;

    CGameObject* pTarget = pEffect->GetTargetObject();
    if (!pTarget) {
        DestroyEffect(pEffect);
        return 0;
    }
    if (!pTarget->IsValidTarget()) {
        DestroyEffect(pEffect);
        return 0;
    }

    pEffect->m_nFlags = nFlags;
    pEffect->m_nArg4 = nArg4;

    CExoString sNodeName;
    int nCol = 1;
    int nNumCols = p2DA->m_Table.GetNumColumns();
    int nPosMdlCol = p2DA->GetColumnIndex("PositionMdl");
    int nSoundCol = p2DA->GetColumnIndex("Sound");
    int nPostponeableCol = p2DA->GetColumnIndex("Postponeable");

    p2DA->m_Table.GetCExoStringEntry(nVisualCrustId, nSoundCol, &pEffect->m_sSoundName);

    while (nCol < nNumCols) {
        int nSubId = -1;
        int nCrustId = 0;

        if (nCol == nSoundCol) {
            nCol++;
        }
        if (nCol == nPostponeableCol) {
            if (!p2DA->GetINTEntry(nVisualCrustId, nCol, &pEffect->m_bPostponeable)) {
                pEffect->m_bPostponeable = 1;
            }
            nCol++;
        }

        if (p2DA->m_Table.GetCExoStringEntry(0, nCol, &sNodeName)) {
            if (p2DA->GetINTEntry(nVisualCrustId, nCol, &nCrustId)) {
                if (!p2DA->GetINTEntry(nVisualCrustId, nCol + 1, &nSubId)) {
                    nSubId = -1;
                }

                if (sNodeName.Left(8).CompareNoCase("WildCard")) {
                    CExoString sResolved;
                    if (pEffect->ResolveWildCard(pTarget, sNodeName, &sResolved)) {
                        sNodeName = sResolved;
                    }
                }

                if (nCol == nPosMdlCol) {
                    if (pTarget->GetModel() && pTarget->GetModel()->GetNode(0xff)) {
                        pEffect->m_bHasPositionEffect = 1;
                        CVector vPos = pTarget->m_vPosition;
                        CQuaternion qRot = pTarget->GetModel()->GetNode(0xff)->GetOrientation();
                        pEffect->AddPositionEffect(nCrustId, nSubId, vPos, qRot, 0);
                    }
                } else {
                    CExoString sModelName;
                    C2DA* pCrusts2DA = g_pRules->m_p2DAManager->Get2DA(7);
                    int nCrustRow = g_pRules->GetCrustRow(nCrustId);
                    pCrusts2DA->m_Table.GetCExoStringEntry(nCrustRow, g_nCrustModelCol, &sModelName);

                    CEngineSub* pSub = g_pEngine->m_pSub;
                    if (!pSub->m_bFlagD4 && !sModelName.IsEmpty()) {
                        pEffect->m_bHasPositionEffect = 1;
                        CVector vPos = pTarget->m_vPosition;
                        CQuaternion qRot = pTarget->GetModel()->GetNode(0xff)->GetOrientation();
                        pEffect->AddPositionEffect(nCrustId, nSubId, vPos, qRot, 0);
                    } else {
                        pEffect->AddNodeEffect(pTarget, nCrustId, nSubId, sNodeName);
                    }
                }
            }
            nCol += 2;
        }
    }

    pEffect->StartEffect(bArg7);
    return pEffect;
}
