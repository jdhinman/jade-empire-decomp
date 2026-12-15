// Function: je_game_0050a060
// Address:  0x0050a060 (480 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:13:41.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050a060
/*
 * Notes:
 * CNWSEffectListHandler::OnApplyPetrify (BioWare_GameLogic.cpp, VA 0x0050a060, 480 bytes, __thiscall, ret 0xc) applies a petrify/freeze crust status effect to a target creature, configuring periodic ticking, duration crust VFX, and animation freeze.
 * 
 * Parameters & Key Offsets:
 * - pObject (arg0, esi): Target CNWSObject*; cast to CNWSCreature* via virtual AsCreature() (vtable +0x18). CNWSCreature holds CObjectHandle m_Handle at +0x08, CAnimController* m_pAnimController at +0x358, and int m_bFrozenLock at +0x684.
 * - pEffect (arg1, ebp): CGameEffect* with float m_fPeriod at +0xc8, int m_nRowIndex at +0xd8, and int m_bPeriodic at +0xf4.
 * - bLoadingGame (arg2): Unused in this handler.
 * - Return value: g_nEffectRetOk (0x006f4e70, value 0) on success, or g_nEffectRetError (0x006f4e74, value 1) on rejection.
 * 
 * Algorithm & Side Effects:
 * 1. Validates pObject, pObject->AsCreature(), and pEffect are non-null, then rejects creatures with status flags 9 or 8 (HasStatusFlag 0x004b81f0), negative m_nRowIndex, or already having flag 0x20.
 * 2. Enables status flag 0x20 via SetStatusFlag(0x20, 1, nRow, 2.0f) (0x004be030).
 * 3. Fetches 2DA table 0x31 via g_pRules->m_p2DAManager->Get2DA(0x31) (0x0065e030). Reads float column "Period" (0x00658480) into pEffect->m_fPeriod (+0xc8) and sets pEffect->m_bPeriodic = 1 (+0xf4).
 * 4. Reads int column "DurationVFXCrust" (0x00658620) into nVfxId and invokes __cdecl ApplyCrustVFX(nVfxId, pCreature->m_Handle, 1, -2, 1, 0, 1) (0x00504c20), passing CObjectHandle by value via its copy constructor.
 * 5. Clears m_bFrozenLock (+0x684), calls SetStatusFlag(1, 1, -1, 2.0f), sets m_bFrozenLock = 1, then freezes the animation controller via SetFrozen(1, 0) (0x004430f0) and SetAnimSpeed(-1.0f) (0x00440730).
 * 
 * Compiler Codegen Notes:
 * Caching g_nEffectRetError in a local variable hoists the load into ebx at function entry. Using named block-scoped CExoString locals reproduces lea edx + push edx and immediate destructor calls, and scoping nVfxId with ApplyCrustVFX aligns MSVC 7.1 stack-slot reuse so nVfxId reuses pEffect's slot (+0x0c) while the by-value CObjectHandle copy-ctor temporary occupies -0x28.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* szText);
    ~CExoString();
};

struct CObjectHandle {
    unsigned int m_nId;

    CObjectHandle(const CObjectHandle& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CAnimController {
    void SetFrozen(int bFrozen, int nParam);
    void SetAnimSpeed(float fSpeed);
};

struct CNWSCreature {
    unsigned char m_pad00[0x08];
    CObjectHandle m_Handle;
    unsigned char m_pad0c[0x34c];
    CAnimController* m_pAnimController;
    unsigned char m_pad35c[0x328];
    int m_bFrozenLock;

    int HasStatusFlag(int nFlag);
    void SetStatusFlag(int nFlag, int bEnable, int nRow, float fParam);
};

struct CNWSObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature();
};

struct CGameEffect {
    unsigned char m_pad00[0xc8];
    float m_fPeriod;
    unsigned char m_padcc[0x0c];
    int m_nRowIndex;
    unsigned char m_paddc[0x18];
    int m_bPeriodic;
};

struct C2DA {
    int GetFLOATEntry(int nRow, const CExoString& sColumn, float* pOut);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
};

struct C2DAManager {
    C2DA* Get2DA(int nTableId);
};

struct CRulesHolder {
    C2DAManager* m_p2DAManager;
};

extern CRulesHolder* g_pRules;
extern int g_nEffectRetOk;
extern int g_nEffectRetError;

extern "C" void __cdecl ApplyCrustVFX(int nVfxId, CObjectHandle handle, int nA, int nB, int nC, int nD, int nE);

struct CNWSEffectListHandler {
    int OnApplyPetrify(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame);
};

int CNWSEffectListHandler::OnApplyPetrify(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    int nRet = g_nEffectRetError;
    if (pObject == 0 || pObject->AsCreature() == 0 || pEffect == 0) {
        return nRet;
    }

    CNWSCreature* pCreature = pObject->AsCreature();
    if (pCreature->HasStatusFlag(9) || pCreature->HasStatusFlag(8)) {
        return nRet;
    }

    int nRow = pEffect->m_nRowIndex;
    if (nRow < 0) {
        return nRet;
    }

    if (pCreature->HasStatusFlag(0x20)) {
        return nRet;
    }

    pCreature->SetStatusFlag(0x20, 1, nRow, 2.0f);

    C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(0x31);

    float fPeriod = 0.0f;
    {
        CExoString sCol("Period");
        p2DA->GetFLOATEntry(nRow, sCol, &fPeriod);
    }
    pEffect->m_fPeriod = fPeriod;
    pEffect->m_bPeriodic = 1;

    {
        int nVfxId = 0;
        {
            CExoString sCol("DurationVFXCrust");
            p2DA->GetINTEntry(nRow, sCol, &nVfxId);
        }
        ApplyCrustVFX(nVfxId, pCreature->m_Handle, 1, -2, 1, 0, 1);
    }

    pCreature->m_bFrozenLock = 0;
    pCreature->SetStatusFlag(1, 1, -1, 2.0f);
    pCreature->m_bFrozenLock = 1;

    pCreature->m_pAnimController->SetFrozen(1, 0);
    pCreature->m_pAnimController->SetAnimSpeed(-1.0f);

    return g_nEffectRetOk;
}
