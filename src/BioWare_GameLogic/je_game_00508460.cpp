// Function: je_game_00508460
// Address:  0x00508460 (431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:32:05.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508460
/*
 * Notes:
 * CGameEffectHandler::OnApplyHostEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame) handles applying a style's secondary "HostEffect" when an effect is applied to a creature in BioWare_GameLogic. It uses __thiscall (ECX unused, 3 stack args, ret 0xC) and returns g_nEffectResultSuccess (0) or g_nEffectResultFail (1).
 * 
 * Key offsets and globals:
 * - CGameObject vtable +0x18: AsCreature() returning CCreature*.
 * - CGameEffect +0xD8: int m_nStyleId (row index into 2DA table 0x45 via (*g_pRules)->Get2DA(0x45)).
 * - CCreature +0x08: int m_nObjectId (passed to CGameEffect::SetCreator).
 * - g_pAppManager +0xA0: CEffectFactory* m_pEffectFactory.
 * 
 * Algorithm:
 * 1. Validates pTarget != 0, pTarget->AsCreature() != 0, and pEffect != 0; otherwise returns g_nEffectResultFail.
 * 2. Reads nStyleId from pEffect->m_nStyleId and fetches 2DA table 0x45. If nStyleId > 0 and !pCreature->HasEffectFlag(0x2B, nStyleId), reads "HostEffect" from the 2DA row.
 * 3. If nHostEffect > 0, reads "HostParameter" from the same row, creates a new CGameEffect via m_pEffectFactory->CreateEffect(nHostEffect, nHostParam), sets its creator to &pCreature->m_nObjectId, applies it with pCreature->ApplyEffect(pNewEffect, 0, 0), marks flag 0x2B via pCreature->AddEffectFlag(0x2B, 1, nStyleId, 0x40000000), and returns g_nEffectResultSuccess.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) reuses the dead stack parameter slots for pTarget and pEffect as nHostEffect and nHostParam, pushes EBX only after the pTarget/AsCreature checks, and emits four distinct SEH epilogues corresponding to the nested return paths.
 */

class CExoString {
public:
    CExoString(const char* szText);
    ~CExoString();

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class C2DA {
public:
    void GetINTEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

class CRules {
public:
    C2DA* Get2DA(int nTableId);
};

extern CRules** g_pRules;

class CGameEffect {
public:
    unsigned char m_pad00[0xd8];
    int m_nStyleId;

    void SetCreator(void* pCreatorId);
};

class CEffectFactory {
public:
    CGameEffect* CreateEffect(int nEffectId, int nParameter);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CEffectFactory* m_pEffectFactory;
    CEffectFactory* GetEffectFactory() { return m_pEffectFactory; }
};

extern CAppManager* g_pAppManager;
extern int g_nEffectResultSuccess;
extern int g_nEffectResultFail;

class CCreature {
public:
    unsigned char m_pad00[0x8];
    int m_nObjectId;

    int HasEffectFlag(int nFlagType, int nStyleId);
    void ApplyEffect(CGameEffect* pEffect, int bLoading, int bIgnoreImmunity);
    void AddEffectFlag(int nFlagType, int nValue, int nStyleId, int nFlags);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* AsCreature();
};

class CGameEffectHandler {
public:
    int OnApplyHostEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame);
};

int CGameEffectHandler::OnApplyHostEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame) {
    int nResult = g_nEffectResultFail;
    if (pTarget != 0 && pTarget->AsCreature() != 0) {
        if (pEffect != 0) {
            CCreature* pCreature = pTarget->AsCreature();
            int nStyleId = pEffect->m_nStyleId;
            C2DA* p2DA = (*g_pRules)->Get2DA(0x45);
            if (nStyleId > 0 && !pCreature->HasEffectFlag(0x2b, nStyleId)) {
                int nHostEffect = 0;
                p2DA->GetINTEntry(nStyleId, "HostEffect", &nHostEffect);
                if (nHostEffect > 0) {
                    int nHostParam = 0;
                    p2DA->GetINTEntry(nStyleId, "HostParameter", &nHostParam);
                    CGameEffect* pNewEffect = g_pAppManager->GetEffectFactory()->CreateEffect(nHostEffect, nHostParam);
                    pNewEffect->SetCreator(&pCreature->m_nObjectId);
                    pCreature->ApplyEffect(pNewEffect, 0, 0);
                    pCreature->AddEffectFlag(0x2b, 1, nStyleId, 0x40000000);
                    return g_nEffectResultSuccess;
                }
            }
            return nResult;
        }
        return nResult;
    }
    return nResult;
}
