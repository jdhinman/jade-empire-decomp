// Function: je_game_00509160
// Address:  0x00509160 (452 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:52:46.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509160
/*
 * Notes:
 * Effect-list handler callback that spawns and applies a secondary triggered effect from 2DA table `0x62` (`CGameEffectListHandler::OnApplyTriggeredEffect`, `__thiscall`, args `CGameObject* pTarget`, `CGameEffect* pEffect`, `int bLoading`).
 * 
 * Algorithm & struct offsets:
 * - Validates `pTarget != 0`, `pTarget->AsCreature() != 0` (vtable `+0x18`), and `pEffect != 0`; otherwise skips directly to returning `g_nEffectAppliedReturnValue` (`0x6f4e74`, value `1`).
 * - Retrieves 2DA table `0x62` via `g_pRules->m_p2DAManager->Get2DA(0x62)` (`0x65e030`) and reads `nRow = pEffect->m_nTableRow` (`+0xd8`).
 * - Queries `"Effect"` (`nEffectId`, `0x658620`, SEH state `0`), `"EffectParam"` (`nEffectParam`, `0x658620`, SEH state `1`), and `"Delay"` (`fDelay`, `0x658480`, SEH state `2`), each using an implicit `CExoString` column-name temporary.
 * - Creates `pNewEffect` via `g_pGameApp->m_pServer->CreateEffect(nEffectId, nEffectParam)` (`0x424c30`).
 * - Propagates metadata from `pEffect` to `pNewEffect`: `CopySourceInfo(&pEffect->m_sourceInfo)` (`+0x18`, `0x50fe80`), `m_nSubType` (`+0x1c`), `m_nEffectTag` (`+0xec`), `m_fDelay` (`+0xe0` = `fDelay`), `m_nCreatorId` (`+0x0c`), flag bit `0x20` on `m_nFlags` (`unsigned short` at `+0x0a`), and integer slots `0` and `1` (`GetInteger` `0x50f970`, `SetInteger` `0x50f9b0`).
 * - Applies `pNewEffect` to `pCreature` via `ApplyEffect(pNewEffect, 0, 0)` (`0x4c4eb0`).
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* pszText);
    ~CExoString();
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
    int GetFLOATEntry(int nRow, const CExoString& sColumn, float* pOut);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
};

struct SEffectSourceInfo {
    int m_nData;
};

class CGameEffect {
public:
    unsigned char m_pad00[0x0a];            // +0x00
    unsigned short m_nFlags;                // +0x0a
    int m_nCreatorId;                       // +0x0c
    unsigned char m_pad10[0x08];            // +0x10
    SEffectSourceInfo m_sourceInfo;         // +0x18
    int m_nSubType;                         // +0x1c
    unsigned char m_pad20[0xb8];            // +0x20
    int m_nTableRow;                        // +0xd8
    unsigned char m_padDc[0x04];            // +0xdc
    float m_fDelay;                         // +0xe0
    unsigned char m_padE4[0x08];            // +0xe4
    int m_nEffectTag;                       // +0xec

    void CopySourceInfo(const SEffectSourceInfo* pSrc);
    int GetInteger(int nIndex);
    void SetInteger(int nIndex, int nValue);
};

class CGameCreature {
public:
    void ApplyEffect(CGameEffect* pEffect, int bLoading, int bImmediate);
};

class CGameObject {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual CGameCreature* AsCreature(); // vtable +0x18
};

class CServerExoApp {
public:
    CGameEffect* CreateEffect(int nEffectId, int nEffectParam);
};

class CGameApp {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServer;
};

extern CGameApp* g_pGameApp;
extern CRules* g_pRules;
extern int g_nEffectAppliedReturnValue;

class CGameEffectListHandler {
public:
    int OnApplyTriggeredEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoading);
};

int CGameEffectListHandler::OnApplyTriggeredEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoading) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CGameCreature* pCreature = pTarget->AsCreature();
        C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(0x62);
        int nRow = pEffect->m_nTableRow;

        int nEffectId = 0;
        p2DA->GetINTEntry(nRow, "Effect", &nEffectId);

        int nEffectParam = 0;
        p2DA->GetINTEntry(nRow, "EffectParam", &nEffectParam);

        float fDelay = 0.0f;
        p2DA->GetFLOATEntry(nRow, "Delay", &fDelay);

        CServerExoApp* pServer = g_pGameApp->m_pServer;
        CGameEffect* pNewEffect = pServer->CreateEffect(nEffectId, nEffectParam);
        pNewEffect->CopySourceInfo(&pEffect->m_sourceInfo);
        pNewEffect->m_nSubType = pEffect->m_nSubType;
        pNewEffect->m_nEffectTag = pEffect->m_nEffectTag;
        pNewEffect->m_fDelay = fDelay;
        pNewEffect->m_nCreatorId = pEffect->m_nCreatorId;

        if (pEffect->m_nFlags & 0x20) {
            pNewEffect->m_nFlags |= 0x20;
        } else {
            pNewEffect->m_nFlags &= ~0x20;
        }

        pNewEffect->SetInteger(0, pEffect->GetInteger(0));
        pNewEffect->SetInteger(1, pEffect->GetInteger(1));
        pCreature->ApplyEffect(pNewEffect, 0, 0);
    }

    return g_nEffectAppliedReturnValue;
}
