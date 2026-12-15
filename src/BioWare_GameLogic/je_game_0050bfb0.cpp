// Function: je_game_0050bfb0
// Address:  0x0050bfb0 (444 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:46:39.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050bfb0
/*
 * Notes:
 * CEffectHandler::OnRemoveFreezeEffect (444 B, __thiscall) handles removal of a freeze/petrify game effect from a creature target, restoring animation playback, clearing crust VFX, and re-enabling movement and AI.
 * 
 * Parameters: pTarget (CGameObject*, arg1) and pEffect (CGameEffect*, arg2). Returns g_nEffectResultSuccess (global at 0x6f4e74, value 1).
 * 
 * Algorithm & Offsets:
 * - Validates pTarget, pTarget->AsCreature() (vtable +0x18), and pEffect before proceeding.
 * - Via CGameCreature::GetAnimController() (vtable +0xcc), checks animation layer 0xff (vtable +0xc) and if present resets its time scale to 1.0f (vtable +0x114), does the same for layer 0xfe if present, and if GetVisualModel() (vtable +0x28) is non-null, sets m_pRenderState (+0x117c)->m_fAnimSpeed (+0x48) = 1.0f.
 * - Fetches 2DA table 0x5e via g_pServerExoApp->m_p2DAManager->GetTable(0x5e) and reads the "CrustEffect" integer column for row pEffect->m_nEffectRowId (+0xd8). If > 0, calls __cdecl RemoveCrustEffect(pCreature->m_objectId (+0x8), nCrustEffect, 0).
 * - Clears pCreature->m_bFrozen (+0x594) = 0, calls SetMovementState(0x44, 0, -1, 2.0f), and re-enables pCreature->m_pAIController (+0x550)->SetEnabled(1).
 * 
 * Codegen: 12-byte CExoString("CrustEffect") in a nested scope produces the 0xc local frame and SEH unwind right after GetIntEntry; CObjectId's user-defined copy constructor (self-check) reproduces the inline by-value argument copy.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoString(const char* szText);
    ~CExoString();
};

struct CObjectId {
    uint32_t m_id;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

class CAnimLayer {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void VE4();
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void SetTimeScale(float fScale);
};

class CAnimController {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAnimLayer* GetLayer(int32_t nLayerId);
};

class CRenderState {
public:
    unsigned char m_pad000[0x48];
    float m_fAnimSpeed;
};

class CVisualModel {
public:
    unsigned char m_pad000[0x117c];
    CRenderState* m_pRenderState;
};

class CCreatureAIController {
public:
    void SetEnabled(int32_t bEnabled);
};

class CGameCreature {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual CVisualModel* GetVisualModel();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CAnimController* GetAnimController();

    unsigned char m_pad004[0x4];
    CObjectId m_objectId;
    unsigned char m_pad00c[0x544];
    CCreatureAIController* m_pAIController;
    unsigned char m_pad554[0x40];
    int32_t m_bFrozen;

    void SetMovementState(int32_t nState, int32_t nParam1, int32_t nParam2, float fDuration);
};

class CGameObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CGameCreature* AsCreature();
};

class CGameEffect {
public:
    unsigned char m_pad000[0xd8];
    int32_t m_nEffectRowId;
};

class CTwoDimArray {
public:
    void GetIntEntry(int32_t nRow, const CExoString& sColumn, int32_t* pOutValue);
};

class CTwoDimArrayManager {
public:
    CTwoDimArray* GetTable(int32_t nTableId);
};

class CServerExoApp {
public:
    CTwoDimArrayManager* m_p2DAManager;
};

extern CServerExoApp* g_pServerExoApp;
extern int32_t g_nEffectResultSuccess;
extern "C" void RemoveCrustEffect(CObjectId objectId, int32_t nCrustEffectId, int32_t bImmediate);

class CEffectHandler {
public:
    int32_t OnRemoveFreezeEffect(CGameObject* pTarget, CGameEffect* pEffect);
};

int32_t CEffectHandler::OnRemoveFreezeEffect(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget && pTarget->AsCreature() && pEffect) {
        CGameCreature* pCreature = pTarget->AsCreature();
        if (pCreature->GetAnimController() && pCreature->GetAnimController()->GetLayer(0xff)) {
            pCreature->GetAnimController()->GetLayer(0xff)->SetTimeScale(1.0f);
            if (pCreature->GetAnimController()->GetLayer(0xfe)) {
                pCreature->GetAnimController()->GetLayer(0xfe)->SetTimeScale(1.0f);
            }
            if (pCreature->GetVisualModel()) {
                pCreature->GetVisualModel()->m_pRenderState->m_fAnimSpeed = 1.0f;
            }
        }

        CServerExoApp* pApp = g_pServerExoApp;
        CTwoDimArray* pTable = pApp->m_p2DAManager->GetTable(0x5e);
        int32_t nRow = pEffect->m_nEffectRowId;
        int32_t nCrustEffect = 0;
        {
            CExoString sColName("CrustEffect");
            pTable->GetIntEntry(nRow, sColName, &nCrustEffect);
        }

        if (nCrustEffect > 0) {
            RemoveCrustEffect(pCreature->m_objectId, nCrustEffect, 0);
        }

        pCreature->m_bFrozen = 0;
        pCreature->SetMovementState(0x44, 0, -1, 2.0f);
        pCreature->m_pAIController->SetEnabled(1);
    }

    return g_nEffectResultSuccess;
}
