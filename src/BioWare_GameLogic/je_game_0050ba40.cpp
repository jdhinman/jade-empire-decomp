// Function: je_game_0050ba40
// Address:  0x0050ba40 (532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:58:06.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050ba40
/*
 * Notes:
 * CGameEffectHandler::OnApplyCombatEffect handles applying a creature combat visual effect and optional follow-up status effect when triggered on a target `CNWSObject`. It initializes `nResult` to `g_nEffectStatusError` (`1`) at entry and validates that `pTarget`, `pTarget->AsCreature()` (vtable `+0x18`), and `pEffect` are all non-null, returning `nResult` on validation failure.
 * 
 * If `pTarget->AsCreature()->m_bCombatActive` (`+0x588`) is non-zero, it resolves the effect creator creature from `pEffect->m_oidCreator` (`+0x18`) via `g_pClientApp->GetServerApp()->GetObjectById(...)`, fetches 2DA table `0x5a` from `g_pRules->Get2DATables()->Get2DA(0x5a)`, and reads `pEffect->m_nVfxTableRow` (`+0xd8`). When `pCreator` is valid, it reads column `3` of that 2DA row into `nVfxId`, allocates a `0x88`-byte `CVisualEffectInstance`, offsets a copy of `pCreator->m_vPosition` (`+0x44`) forward by `pCreator->m_vOrientation * 1.5f` (`+0x50`) using value-returning `CVector::operator*` and `operator+`, configures the VFX via `Setup(nVfxId, 1, &vPos, &vDir, 0, -1)`, and calls `Start()`.
 * 
 * It then updates `pCreator->m_pSub358` (`+0x358`) with `-1.0f` (`0xbf800000`) and checks `pCreator->IsEffectConditionMet()`. If met and `HasActiveSubEffect(pCreator->m_oidSelf, 10, 1)` returns `0`, it applies the secondary effect via `ApplySubEffect(10, pCreator->m_oidSelf, 3, -2, 1, 0, 1)`. Finally, it returns `g_nEffectStatusOk` (`0`).
 * 
 * Key MSVC 7.1 codegen details: storing `int nResult = g_nEffectStatusError` before the virtual `AsCreature()` calls forces `mov ebx, ds:g_nEffectStatusError` in the prologue; value-returning `CVector::operator+` creates the 12-byte stack temporary matching `sub esp, 0x24`; `CObjectId`'s self-assignment-guarded copy constructor emits the inline `cmp eax, esi` pass-by-value copy; and inline `GetServerApp()`/`Get2DATables()` match the exact scratch-register phase.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector operator*(float fScale) const {
        return CVector(x * fScale, y * fScale, z * fScale);
    }
    CVector operator+(const CVector& rhs) const {
        return CVector(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

extern int g_nEffectStatusOk;
extern int g_nEffectStatusError;

class C2DA {
public:
    int GetIntEntry(int nRow, int nCol, int* pOutValue);
};

class C2DATableList {
public:
    C2DA* Get2DA(int nTableId);
};

struct CNWRules {
    C2DATableList* m_p2DATables;
    inline C2DATableList* Get2DATables() { return m_p2DATables; }
};

class CVisualEffectInstance {
public:
    int m_nPad00[34]; // 0x88 bytes
    CVisualEffectInstance();
    void Setup(int nVfxId, int nFlag, const CVector* pPos, const CVector* pDir, int nArg4, int nArg5);
    void Start();
};

class CCreatureSub358 {
public:
    void SetParam(float fVal);
};

class CNWSCreature {
public:
    int m_nPad00[2];
    CObjectId m_oidSelf;           // +0x08
    int m_nPad0c[14];
    CVector m_vPosition;           // +0x44
    CVector m_vOrientation;        // +0x50
    int m_nPad5c[191];
    CCreatureSub358* m_pSub358;    // +0x358
    int m_nPad35c[139];
    int m_bCombatActive;           // +0x588

    int IsEffectConditionMet();
};

class CNWSObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CGameEffect {
public:
    int m_nPad00[6];
    CObjectId m_oidCreator;        // +0x18
    int m_nPad1c[47];
    int m_nVfxTableRow;            // +0xd8
};

class CServerExoAppInternal {
public:
    CNWSCreature* GetObjectById(const CObjectId* pId);
};

struct CClientExoAppInternal {
    int m_nPad00[40];
    CServerExoAppInternal* m_pServerApp; // +0xa0
    inline CServerExoAppInternal* GetServerApp() { return m_pServerApp; }
};

extern CClientExoAppInternal* g_pClientApp;
extern CNWRules* g_pRules;

extern "C" {
    int __cdecl HasActiveSubEffect(CObjectId oidTarget, int nEffectType, int bFlag);
    void __cdecl ApplySubEffect(int nEffectType, CObjectId oidTarget, int nA, int nB, int nC, int nD, int nE);
}

class CGameEffectHandler {
public:
    int OnApplyCombatEffect(CNWSObject* pTarget, CGameEffect* pEffect);
};

int CGameEffectHandler::OnApplyCombatEffect(CNWSObject* pTarget, CGameEffect* pEffect) {
    int nResult = g_nEffectStatusError;
    if (!pTarget || !pTarget->AsCreature() || !pEffect) {
        return nResult;
    }

    if (pTarget->AsCreature()->m_bCombatActive) {
        CNWSCreature* pCreator = g_pClientApp->GetServerApp()->GetObjectById(&pEffect->m_oidCreator);
        C2DA* p2DA = g_pRules->Get2DATables()->Get2DA(0x5a);
        int nRow = pEffect->m_nVfxTableRow;
        if (pCreator) {
            int nVfxId = 0;
            p2DA->GetIntEntry(nRow, 3, &nVfxId);

            CVisualEffectInstance* pVfx = new CVisualEffectInstance();
            CVector vPos = pCreator->m_vPosition;
            CVector vDir = pCreator->m_vOrientation;
            vPos = vPos + vDir * 1.5f;
            pVfx->Setup(nVfxId, 1, &vPos, &vDir, 0, -1);
            pVfx->Start();

            pCreator->m_pSub358->SetParam(-1.0f);
            if (pCreator->IsEffectConditionMet()) {
                if (!HasActiveSubEffect(pCreator->m_oidSelf, 10, 1)) {
                    ApplySubEffect(10, pCreator->m_oidSelf, 3, -2, 1, 0, 1);
                }
            }
        }
    }

    return g_nEffectStatusOk;
}
