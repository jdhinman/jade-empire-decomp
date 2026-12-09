// Function: je_game_005061c0
// Address:  0x005061c0 (1341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:11.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005061c0
/*
 * Notes:
 * Exact clean-room match for je_game_005061c0.
 */

#include "je_common.h"

struct BioString {
    char* m_pData;
    uint32_t m_nCapacity;
    uint32_t m_nLength;

    void Construct(const char* szText);
    BioString(const char* szText) {
        Construct(szText);
    }
    ~BioString();
    int32_t Equals(const char* szText);
};

struct Vec3 {
    float x, y, z;
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct ObjectHandle {
    uint32_t m_nId;

    ObjectHandle(const ObjectHandle& other) {
        *this = other;
    }
    ObjectHandle& operator=(const ObjectHandle& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct TwoDATable {
    int32_t GetIntEntry(int32_t nRow, const BioString& sColumn, int32_t* pOutValue);
    int32_t GetFloatEntry(int32_t nRow, const BioString& sColumn, float* pOutValue);
};

struct TwoDAManager {
    TwoDATable* GetTable(int32_t nTableId);
};

struct RulesContext {
    TwoDAManager* m_pTwoDAManager;
};

struct AnimController {
    void GetAnimState(BioString* pName, float* pParam1, float* pParam2);
    void StopAnim(int32_t nMode, int32_t nFlags);
    void SetAnimBlend(float fBlend);
};

struct CombatStateHook {
    virtual void Vfn00();
    virtual void OnStyleApplied();
};

struct Creature {
    uint32_t m_nPad00;
    uint32_t m_nFlags;
    ObjectHandle m_hObjectId;
    uint8_t m_pad0C[0x34C];
    AnimController* m_pAnimController;
    uint8_t m_pad35C[0x20];
    CombatStateHook* m_pCombatHook;
    uint8_t m_pad380[0x2DC];
    int32_t m_nFlag65C;

    int32_t IsIncapacitated();
    int32_t HasState(int32_t nStateId, int32_t nRow);
    void ApplyState(int32_t nStateId, int32_t nCount, int32_t nRow, int32_t nFlags);
    void ApplyFloatStat(float fValue);
    void TriggerEffect(int32_t nEffectId, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, const BioString& sB, const BioString& sA, const Vec3& vPos);
    int32_t IsPlayerControlled();
    void ApplyIntStat(int32_t nValue);
    int32_t IsActivePlayer();
};

struct GameObject {
    virtual void Vfn00();
    virtual void Vfn04();
    virtual void Vfn08();
    virtual void Vfn0C();
    virtual void Vfn10();
    virtual void Vfn14();
    virtual Creature* AsCreature();
};

struct GameEffect {
    uint8_t m_pad00[0xD8];
    int32_t m_nRowIndex;
    uint8_t m_padDC[0x1C];
    int32_t m_nAppliedId;

    int32_t ShouldRegister(GameObject* pTarget);
};

struct ModeSubsystem {
    uint8_t m_pad00[0x1EC];
    uint32_t m_nActiveLockCount;
};

struct ActiveEffectList {
    void AddEntry(int32_t nId, int32_t nFlag);
};

struct SubsystemRegistry {
    ActiveEffectList* GetSubsystem(int32_t nId);
};

struct GameApp {
    uint8_t m_pad00[0xA0];
    ModeSubsystem* m_pModeSubsystem;
    uint8_t m_padA4[0x10];
    SubsystemRegistry* m_pRegistry;
};

struct EffectDispatcher {
    EffectDispatcher() {}
    virtual ~EffectDispatcher() {}
    int32_t Dispatch(Creature* pCreature, int32_t nType, int32_t nValue);
};

extern "C" void __cdecl ApplyGlobalEffect(int32_t nEffectId, ObjectHandle hTarget, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7);

extern RulesContext* g_pRulesContext;
extern GameApp* g_pGameApp;
extern uint32_t g_nFailResult;
extern uint32_t g_nSuccessResult;
extern const char g_szColStateId[];
extern const char g_szColForceApply[];
extern const char g_szEmpty[];
extern const char g_szAnimName[];
extern const char g_szColFloatStat[];
extern const char g_szColFlag65C[];
extern const char g_szColVisualId[];
extern const char g_szVisualTagA[];
extern const char g_szVisualTagB[];
extern const char g_szColPlayerFx[];
extern const char g_szColNpcFx[];
extern const char g_szColIntStat[];
extern const char g_szColRegId[];

struct EffectListHandler {
    uint32_t sub_005061c0(GameObject* pTarget, GameEffect* pEffect, int32_t nLoadingGame);
};

uint32_t EffectListHandler::sub_005061c0(GameObject* pTarget, GameEffect* pEffect, int32_t nLoadingGame) {
    uint32_t nResult = g_nFailResult;
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        Creature* pCreature = pTarget->AsCreature();
        if ((pCreature->m_nFlags & 0x20) == 0 && pCreature->IsIncapacitated() == 0) {
            TwoDATable* pTable = g_pRulesContext->m_pTwoDAManager->GetTable(0x3D);
            int32_t nRow = pEffect->m_nRowIndex;

            int32_t nStateId = 0;
            pTable->GetIntEntry(nRow, BioString(g_szColStateId), &nStateId);

            int32_t nForceApply = 0;
            pTable->GetIntEntry(nRow, BioString(g_szColForceApply), &nForceApply);
            int32_t bSkip = 0;
            if (nStateId == 0 || (nStateId > 0 && nForceApply == 0)) {
                if (pCreature->HasState(nStateId, nRow) != 0) {
                    bSkip = 1;
                }
            }
            if (!bSkip) {
                pCreature->ApplyState(nStateId, 1, nRow, 0x40000000);
                if (nStateId == 0x27) {
                    pCreature->ApplyState(1, 1, nRow, 0);
                }

                if (pCreature->m_pCombatHook != 0) {
                    pCreature->m_pCombatHook->OnStyleApplied();
                }

                BioString sAnim(g_szEmpty);
                AnimController* pAnim = pCreature->m_pAnimController;
                float fAnimParam2 = 0.0f;
                float fAnimParam1 = 0.0f;
                pAnim->GetAnimState(&sAnim, &fAnimParam1, &fAnimParam2);
                if (sAnim.Equals(g_szAnimName) != 0) {
                    pCreature->m_pAnimController->StopAnim(1, 0);
                    pCreature->m_pAnimController->SetAnimBlend(-1.0f);
                }

                float fStat = 0.0f;
                pTable->GetFloatEntry(nRow, BioString(g_szColFloatStat), &fStat);
                if (fStat > 0.0f) {
                    pCreature->ApplyFloatStat(fStat);
                }

                int32_t nSetFlag = 0;
                pTable->GetIntEntry(nRow, BioString(g_szColFlag65C), &nSetFlag);
                if (nSetFlag > 0) {
                    pCreature->m_nFlag65C = 1;
                }

                int32_t nVisualId = 0;
                pTable->GetIntEntry(nRow, BioString(g_szColVisualId), &nVisualId);
                if (nVisualId > 0) {
                    pCreature->TriggerEffect(nVisualId, 1, 1, 0, 0, -1, BioString(g_szVisualTagB), BioString(g_szVisualTagA), Vec3(0.0f, 0.0f, 0.0f));
                }

                int32_t nGlobalFx = 0;
                if (pCreature->IsPlayerControlled() != 0) {
                    pTable->GetIntEntry(nRow, BioString(g_szColPlayerFx), &nGlobalFx);
                } else {
                    pTable->GetIntEntry(nRow, BioString(g_szColNpcFx), &nGlobalFx);
                }
                if (nGlobalFx > 0) {
                    ApplyGlobalEffect(nGlobalFx, pCreature->m_hObjectId, 1, -2, 0, 0, 1);
                }

                int32_t nIntStat = 0;
                pTable->GetIntEntry(nRow, BioString(g_szColIntStat), &nIntStat);
                if (nIntStat > 0) {
                    pCreature->ApplyIntStat(nIntStat);
                }

                if (pEffect->ShouldRegister(pTarget) != 0) {
                    ModeSubsystem* pMode = g_pGameApp->m_pModeSubsystem;
                    if (pMode->m_nActiveLockCount <= 0) {
                        int32_t nRegId = 0;
                        pTable->GetIntEntry(nRow, BioString(g_szColRegId), &nRegId);
                        if (pCreature->IsActivePlayer() != 0) {
                            if (g_pGameApp->m_pRegistry->GetSubsystem(0x21) != 0) {
                                ActiveEffectList* pList = g_pGameApp->m_pRegistry->GetSubsystem(0x21);
                                pList->AddEntry(nRegId, 1);
                                pEffect->m_nAppliedId = nRegId;
                            }
                        } else {
                            int32_t nRes;
                            {
                                EffectDispatcher dispatcher;
                                nRes = dispatcher.Dispatch(pCreature, 0xC, nRegId);
                            }
                            pEffect->m_nAppliedId = nRes;
                        }
                    }
                }

                nResult = g_nSuccessResult;
            }
            }
    }
    return nResult;
}
