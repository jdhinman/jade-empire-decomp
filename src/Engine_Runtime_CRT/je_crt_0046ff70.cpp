// Function: je_crt_0046ff70
// Address:  0x0046ff70 (1189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:59:22.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046ff70
/*
 * Notes:
 * Implements CTargetTracker::SetTarget (0x0046ff70, 1,189 bytes), the combat/interaction target-switching controller responsible for updating an owner's active target ID, synchronizing player target indicator VFX and creature target highlights, and notifying AI state when non-player actors change targets.
 * 
 * Parameters & Key Struct Layout:
 * - this (CTargetTracker*): CGameObjectId m_oidTarget (+0x00), uint16_t m_nTargetFlag (+0x04), CGameObject* m_pOwner (+0x28).
 * - oidTarget (CGameObjectId, 4 bytes with self-checked copy ctor), bForce (int32_t): target ID and force flag (ret 0x8).
 * - CGameObject: uint32_t m_nBitArray (+0x04, bit 0x20 = plot/non-indicator placeable), CGameObjectId m_oidObjectId (+0x08), CAiState* m_pAiState (+0x620); virtuals AsCreature() (+0x18), AsPlayer() (+0x28), AsPlaceable() (+0x3c).
 * - CCreature: CCreatureAppearance* m_pAppearance (+0x524), CTargetHighlight m_highlight (+0x58c: m_bActive at +0x598, m_nState at +0x5a0), virtual GetTargetIndicatorType() (+0xe0).
 * - CPlayer: int32_t m_nTargetVfxId (+0x978).
 * - CVfxParams (0x38 bytes, embedded 12-byte CExoString at +0x20): m_fScaleX (+0x08 = 1.8f), m_fScaleY (+0x0c = 1.8f), m_pTarget (+0x18), m_nType (+0x34).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pOwner == 0.
 * 2. When g_pAppManager->m_pClient->m_nTargetMode (+0x1ec) > 0, clears the current target's visual effect (0x1f49) and player target indicator VFX if the owner is a player and the old target is a creature or placeable, returning early if !bForce.
 * 3. Saves the previous target ID into oidPrev (if different from oidTarget), updates m_oidTarget and sets m_nTargetFlag = 1.
 * 4. For player owners: resolves pTargetObj, attaches visual effect 0x1f49 ("HeadBone" -> "Root", offset 0) to creatures/placeables, resets/activates creature target highlight, cleans up visual effect 0x1f49 and highlight state on oidPrev (calling NotifyCleared when switching off a creature to a non-creature while m_nState == 0), removes the old player target indicator VFX, and spawns a new 1.8x-scaled CVfxParams indicator (with appearance highlight color and indicator type for creatures) unless pTargetObj is a placeable with bit 0x20 set.
 * 5. For AI owners: notifies m_pOwner->m_pAiState->OnTargetChanged(), clears m_bActive on the new creature target, and calls m_pOwner->NotifyTargetCreature(pNewTarget, 1, 0).
 * 6. If m_oidTarget != g_idInvalid, calls UpdateTargetTracking().
 * 
 * Compiler Codegen Notes:
 * - Matches all 7 C++ SEH unwind states (0..6) and 0x68 local frame exactly (310/310 insns, stack_delta=0): scoped CVfxManager locals in the top two branches reproduce the shared tail-merged RemoveEffect block; implicit const char* -> const CExoString& conversions and declared CVector copy ctor reproduce exact lea+push and direct stack sret construction for SetColor(pApp->GetHighlightColor()).
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString(const char* szStr);
    ~CExoString();
};

struct CVector {
    float x;
    float y;
    float z;

    inline CVector() {}
    inline CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector(const CVector& other);
};

struct CGameObjectId;
extern CGameObjectId g_idInvalid;
extern const uint32_t g_oidInvalid;

struct CGameObjectId {
    uint32_t m_nId;

    inline CGameObjectId() : m_nId(g_idInvalid.m_nId) {}
    inline CGameObjectId(uint32_t id) : m_nId(id) {}
    inline CGameObjectId(const CGameObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CGameObject;

struct CVfxParams {
    int32_t m_nField00;
    int32_t m_nField04;
    float m_fScaleX;         // +0x08
    float m_fScaleY;         // +0x0c
    int32_t m_nField10;
    int32_t m_nField14;
    CGameObject* m_pTarget;  // +0x18
    int32_t m_nField1c;
    CExoString m_sName;      // +0x20 (12 bytes: +0x20..+0x2b)
    int32_t m_nField2c;
    int32_t m_nField30;
    int32_t m_nType;         // +0x34 (total size = 0x38)

    CVfxParams();
    void SetColor(CVector vColor);
};

struct CVfxManager {
    inline CVfxManager() {}
    virtual ~CVfxManager() {}
    void RemoveEffect(int32_t nVfxId, CGameObjectId oid);
    int32_t AddEffect(CVfxParams* pParams);
};

struct CTargetHighlight {
    int32_t m_nField00;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_bActive; // +0x0c (+0x598 in CCreature)
    int32_t m_nField10;
    int32_t m_nState;  // +0x14 (+0x5a0 in CCreature)

    void Reset();
    void NotifyCleared(CGameObjectId oidOwner);
};

struct CCreatureAppearance {
    CVector GetHighlightColor();
};

struct CCreature {
    unsigned char m_pad04[0x520];
    CCreatureAppearance* m_pAppearance; // +0x524
    unsigned char m_pad528[0x64];
    CTargetHighlight m_highlight;       // +0x58c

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
    virtual void VFuncb0();
    virtual void VFuncb4();
    virtual void VFuncb8();
    virtual void VFuncbc();
    virtual void VFuncc0();
    virtual void VFuncc4();
    virtual void VFuncc8();
    virtual void VFunccc();
    virtual void VFuncd0();
    virtual void VFuncd4();
    virtual void VFuncd8();
    virtual void VFuncdc();
    virtual int32_t GetTargetIndicatorType(); // +0xe0

    void RemoveVisualEffect(int32_t nVfxId);
    inline CTargetHighlight* GetHighlight() { return &m_highlight; }
};

struct CPlayer {
    unsigned char m_pad00[0x978];
    int32_t m_nTargetVfxId; // +0x978

    inline int32_t GetTargetVfxId() { return m_nTargetVfxId; }
};

struct CPlaceable;

struct CAiState {
    void OnTargetChanged();
};

struct CGameObject {
    uint32_t m_nBitArray;        // +0x04
    CGameObjectId m_oidObjectId; // +0x08
    unsigned char m_pad0c[0x614];
    CAiState* m_pAiState;        // +0x620

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* AsCreature();   // +0x18
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CPlayer* AsPlayer();       // +0x28
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CPlaceable* AsPlaceable(); // +0x3c

    void RemoveVisualEffect(int32_t nVfxId);
    void ApplyVisualEffect(
        int32_t nVfxId,
        int32_t nParam2,
        int32_t nParam3,
        int32_t nParam4,
        int32_t nParam5,
        int32_t nParam6,
        const CExoString& sBone1,
        const CExoString& sBone2,
        const CVector& vOffset
    );
    void NotifyTargetCreature(CCreature* pTarget, int32_t nParam2, int32_t nParam3);
};

struct CClientExoApp {
    unsigned char m_pad00[0x1ec];
    uint32_t m_nTargetMode; // +0x1ec

    uint8_t GetGameObject(const CGameObjectId& oid, CGameObject** ppObj);
    CCreature* GetCreatureById(const CGameObjectId& oid);
    CGameObject* GetObjectById(const CGameObjectId& oid);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClient; // +0xa0

    inline CClientExoApp* GetClient() { return m_pClient; }
};

extern CAppManager* g_pAppManager;

struct CTargetTracker {
    CGameObjectId m_oidTarget; // +0x00
    uint16_t m_nTargetFlag;    // +0x04
    unsigned char m_pad06[0x22];
    CGameObject* m_pOwner;     // +0x28

    void UpdateTargetTracking();
    void SetTarget(CGameObjectId oidTarget, int32_t bForce);
};

void CTargetTracker::SetTarget(CGameObjectId oidTarget, int32_t bForce) {
    if (m_pOwner == 0) {
        return;
    }

    if (g_pAppManager->GetClient()->m_nTargetMode > 0) {
        if (m_pOwner->AsPlayer() != 0) {
            CCreature* pCurCreature = g_pAppManager->GetClient()->GetCreatureById(m_oidTarget);
            if (pCurCreature != 0) {
                pCurCreature->RemoveVisualEffect(0x1f49);
                {
                    CVfxManager vfx;
                    vfx.RemoveEffect(m_pOwner->AsPlayer()->GetTargetVfxId(), g_idInvalid);
                }
            } else {
                CAppManager* pAppMgr = g_pAppManager;
                CGameObject* pCurObj = pAppMgr->GetClient()->GetObjectById(m_oidTarget);
                if (pCurObj != 0 && pCurObj->AsPlaceable() != 0) {
                    pCurObj->RemoveVisualEffect(0x1f49);
                    {
                        CVfxManager vfx;
                        vfx.RemoveEffect(m_pOwner->AsPlayer()->GetTargetVfxId(), g_idInvalid);
                    }
                }
            }
        }
        if (!bForce) {
            return;
        }
    }

    CGameObjectId oidPrev(g_oidInvalid);
    if (m_oidTarget.m_nId != oidTarget.m_nId) {
        oidPrev.m_nId = m_oidTarget.m_nId;
    }

    m_oidTarget.m_nId = oidTarget.m_nId;
    m_nTargetFlag = 1;

    if (m_pOwner->AsPlayer() != 0) {
        CGameObject* pTargetObj = 0;
        g_pAppManager->GetClient()->GetGameObject(oidTarget, &pTargetObj);
        if (pTargetObj != 0) {
            if (pTargetObj->AsCreature() != 0 || pTargetObj->AsPlaceable() != 0) {
                pTargetObj->ApplyVisualEffect(
                    0x1f49,
                    0,
                    0,
                    0,
                    0,
                    -1,
                    "HeadBone",
                    "Root",
                    CVector(0.0f, 0.0f, 0.0f)
                );
            }
            if (pTargetObj->AsCreature() != 0) {
                CTargetHighlight* pHi = pTargetObj->AsCreature()->GetHighlight();
                pHi->Reset();
                pHi->m_nState = 0;
                pHi->m_bActive = 1;
            }
        }

        if (oidPrev.m_nId != g_oidInvalid) {
            CGameObject* pPrevObj = 0;
            g_pAppManager->GetClient()->GetGameObject(oidPrev, &pPrevObj);
            if (pPrevObj != 0 && (pPrevObj->AsCreature() != 0 || pPrevObj->AsPlaceable() != 0)) {
                pPrevObj->RemoveVisualEffect(0x1f49);
                if (pTargetObj != 0 && pTargetObj->AsCreature() == 0 && pPrevObj->AsCreature() != 0) {
                    if (pPrevObj->AsCreature()->GetHighlight()->m_nState == 0) {
                        pPrevObj->AsCreature()->GetHighlight()->NotifyCleared(m_pOwner->m_oidObjectId);
                    }
                    pPrevObj->AsCreature()->GetHighlight()->m_bActive = 0;
                }
            }
        }

        CVfxManager().RemoveEffect(m_pOwner->AsPlayer()->GetTargetVfxId(), g_idInvalid);

        if (pTargetObj != 0 && !(pTargetObj->AsPlaceable() != 0 && (pTargetObj->m_nBitArray & 0x20) != 0)) {
            CVfxParams params;
            params.m_pTarget = pTargetObj;
            params.m_fScaleX = 1.8f;
            params.m_fScaleY = 1.8f;
            if (pTargetObj->AsCreature() != 0) {
                CCreatureAppearance* pApp = pTargetObj->AsCreature()->m_pAppearance;
                params.SetColor(pApp->GetHighlightColor());
                params.m_nType = pTargetObj->AsCreature()->GetTargetIndicatorType();
            }
            int32_t nVfxId = CVfxManager().AddEffect(&params);
            m_pOwner->AsPlayer()->m_nTargetVfxId = nVfxId;
        }
    } else {
        m_pOwner->m_pAiState->OnTargetChanged();
        CCreature* pNewTarget = g_pAppManager->GetClient()->GetCreatureById(oidTarget);
        if (pNewTarget != 0) {
            pNewTarget->m_highlight.m_bActive = 0;
            m_pOwner->NotifyTargetCreature(pNewTarget, 1, 0);
        }
    }

    if (m_oidTarget.m_nId != g_idInvalid.m_nId) {
        UpdateTargetTracking();
    }
}
