// Function: je_crt_004d8b90
// Address:  0x004d8b90 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:10:47.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8b90
/*
 * Notes:
 * CGameObject::ClearTemporaryEffects iterates backwards over an object active effect list and removes all non-permanent, non-innate, non-persistent effects while preserving self-applied protection/aura effect types and triggering creature cleanup events.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CGameObject*`, in `ecx`/`edi`): holds `m_bRemovingEffects` at `+0x3c` and exposes virtual accessors `AsCreature()` (vtable `+0x18`), `AsIdentifiable()` (`+0x28`), `GetStats()` (`+0x7c`), and `GetEffectList()` (`+0x80`).
 * - `CGameEffectList`: holds `CExoArrayList<CGameEffect*> m_aEffects` at `+0x10` and `RemoveEffect(CGameEffect*)`.
 * - `CGameEffect` (`esi`): stores `m_nType` (`unsigned short`) at `+0x08`, `m_nSubType` (`unsigned short`, lower 3 bits = duration type) at `+0x0a`, `m_oidCreator` at `+0x18`, and `m_bPersistent` at `+0xc4`.
 * - `CObjectStats`: stores `m_bDirty` at `+0xa8`.
 * 
 * Algorithm & Side Effects:
 * Sets `m_bRemovingEffects = 1` and returns early if the effect list is empty. If `AsCreature()` is non-null and has combat state `72` (`0x48`), dispatches combat events `42` and `74` with duration `2.0f`. Loops `i = aEffects.m_nNum - 1` down to `0` (with bounds assertion at `exobase.h:1835`), skipping null entries, permanent/innate duration types (`g_nEffectDurationPermanent`/`g_nEffectDurationInnate`), self-created effects of types `34`, `30`, or `33`, and persistent effects (`m_bPersistent != 0`). For removable effects, calls `GetEffectList()->RemoveEffect(pEffect)` and resets `i = aEffects.m_nNum` before decrementing. Finally marks `GetStats()->m_bDirty = 1` and clears `m_bRemovingEffects = 0`.
 * 
 * Codegen Notes:
 * Evaluating `(unsigned short)(pEffect->m_nSubType & 7)` directly in the `if` condition preserves 16-bit `mov ax, [esi+0xa]; and ax, 0x7`, matching all 121 instructions at 100%.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;
extern unsigned short g_nEffectDurationPermanent;
extern unsigned short g_nEffectDurationInnate;

struct CObjectId {
    unsigned long m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& rhs) { m_nId = rhs.m_nId; }
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGameEffect {
public:
    int m_nPad0[2];
    unsigned short m_nType;
    unsigned short m_nSubType;
    int m_nPadC[3];
    unsigned long m_oidCreator;
    int m_nPad1C[42];
    int m_bPersistent;
};

class CGameEffectList {
public:
    int m_nPad0[4];
    CExoArrayList<CGameEffect*> m_aEffects;

    void RemoveEffect(CGameEffect* pEffect);
};

class CGameCreature {
public:
    int HasCombatState(int nState);
    void TriggerCombatEvent(int nEvent, int nArg2, int nArg3, float fDuration);
};

class CGameObjectWithId {
public:
    CObjectId GetObjectId();
};

class CObjectStats {
public:
    int m_nPad0[42];
    int m_bDirty;
};

class CGameObject {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual CGameCreature* AsCreature();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual CGameObjectWithId* AsIdentifiable();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CObjectStats* GetStats();
    virtual CGameEffectList* GetEffectList();

    int m_nPad4[14];
    int m_bRemovingEffects;

    void ClearTemporaryEffects();
};

void CGameObject::ClearTemporaryEffects() {
    m_bRemovingEffects = 1;
    CExoArrayList<CGameEffect*>& aEffects = GetEffectList()->m_aEffects;
    if (aEffects.m_nNum == 0) {
        return;
    }

    if (AsCreature() != 0 && AsCreature()->HasCombatState(72)) {
        AsCreature()->TriggerCombatEvent(42, 1, 1, 2.0f);
        AsCreature()->TriggerCombatEvent(74, 1, -1, 2.0f);
    }

    for (int i = aEffects.m_nNum - 1; i >= 0; --i) {
        CGameEffect* pEffect = aEffects[i];
        if (!pEffect) {
            continue;
        }
        if ((unsigned short)(pEffect->m_nSubType & 7) == g_nEffectDurationPermanent || (unsigned short)(pEffect->m_nSubType & 7) == g_nEffectDurationInnate) {
            continue;
        }
        if (AsIdentifiable() != 0) {
            if (pEffect->m_oidCreator == AsIdentifiable()->GetObjectId().m_nId) {
                unsigned short nType = pEffect->m_nType;
                if (nType == 34 || nType == 30 || nType == 33) {
                    continue;
                }
            }
        }
        if (pEffect->m_bPersistent == 0) {
            if (GetEffectList() != 0) {
                GetEffectList()->RemoveEffect(pEffect);
            }
            i = aEffects.m_nNum;
        }
    }

    if (GetStats() != 0) {
        GetStats()->m_bDirty = 1;
    }
    m_bRemovingEffects = 0;
}
