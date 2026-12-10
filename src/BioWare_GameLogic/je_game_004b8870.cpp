// Function: je_game_004b8870
// Address:  0x004b8870 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:30:01.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8870
/*
 * Notes:
 * CCreature::CancelCombatActions clears queued combat actions and resets the selected combat target whenever the creature's current state is outside the protected state range [0..8] or equals state 5.
 * 
 * Key fields on CCreature: m_animController (offset +0x1A0), m_pCombatStats (+0x358, holding m_nSelectedTarget at +0x338), and m_pActionQueue (+0x620).
 * 
 * Algorithm: queries virtual GetCurrentState() (vtable offset +0x7C) and reads m_nStateType (+0x08). If nState == 5 || nState < 0 || nState > 8, checks m_pActionQueue->HasAction(5); when present, retrieves its parameter via m_pActionQueue->GetActionParam(5) and forwards it to m_animController.QueueAction(param, 0, 0). It then calls m_pActionQueue->ClearActions() and sets m_pCombatStats->m_nSelectedTarget to -1.
 * 
 * Under MSVC 7.1 /O2, short-circuiting nState == 5 || nState < 0 || nState > 8 emits cmp 5 / je, test / jl, cmp 8 / jle in exact order and matches all 31 instructions with zero stack delta.
 */

struct CCreatureState {
    int m_nPad0[2];
    int m_nStateType;
};

class CActionQueue {
public:
    int HasAction(int nType);
    int GetActionParam(int nType);
    void ClearActions();
};

class CAnimationController {
public:
    void QueueAction(int nParam, int nArg1, int nArg2);
};

struct CCombatStats {
    int m_nPad0[206];
    int m_nSelectedTarget;
};

class CCreature {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78();
    virtual CCreatureState* GetCurrentState();

    int m_nPad4[103];
    CAnimationController m_animController;
    int m_nPad1A4[109];
    CCombatStats* m_pCombatStats;
    int m_nPad35C[177];
    CActionQueue* m_pActionQueue;

    void CancelCombatActions();
};

void CCreature::CancelCombatActions() {
    int nState = GetCurrentState()->m_nStateType;
    if (nState == 5 || nState < 0 || nState > 8) {
        if (m_pActionQueue->HasAction(5) != 0) {
            int nParam = m_pActionQueue->GetActionParam(5);
            m_animController.QueueAction(nParam, 0, 0);
        }
        m_pActionQueue->ClearActions();
        m_pCombatStats->m_nSelectedTarget = -1;
    }
}
