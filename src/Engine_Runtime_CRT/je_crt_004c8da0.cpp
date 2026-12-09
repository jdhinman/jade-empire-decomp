// Function: je_crt_004c8da0
// Address:  0x004c8da0 (658 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:43:17.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c8da0
/*
 * Notes:
 * CCreatureNode::SetCurrentHitPoints updates a creature's hit points subject to invulnerability, minimum/maximum bounds, player god-mode/debug floors, low-health voice feedback, and lethal-damage death event dispatch (658 bytes, __thiscall with `this` in ECX, 2 stack parameters cleaned via `ret 0x8`, zero local stack frame).
 * 
 * Key Subsystem & Parameters:
 * - `fNewHP` (`[esp+0x10]`): requested hit point value.
 * - `bForceOverride` (`[esp+0x14]`): when non-zero, bypasses `IsInvulnerable(0)` (`0x4bb8d0`).
 * - Clamping & floor checks: snapshots `bWasLowHP = IsLowHealth()` (`0x404fb0`), clamps `fNewHP` against `(float)m_nMinHitPoints` (`+0x4c8`) into `m_fCurrentHitPoints` (`+0x470`), enforces a minimum of `1.0f` for player creatures when debug flag `0x2c` (`g_pGameEngine->m_pDebugFlags->IsFlagSet(0x2c)`) or `g_bGodModeCheat` (`0x76c5b4`) is enabled, and caps against `(float)GetMaxHitPoints()` (virtual slot `0xe0`, returning `uint32_t`).
 * - Low-health feedback: if transitioning into low health (`!bWasLowHP && IsLowHealth()`), checks whether `AsPlayer()` (virtual slot `0x28`) has an active follower (`+0x1144`) who is non-incapacitated, able to speak (virtual slot `0x94`), and passes a 50% `rand() % 2` roll; if so triggers `PlayFollowerVoice(0x16)`, otherwise calls `PlayLowHealthVoice(0xb)`. Always notifies `pPlayer->NotifyHealthChanged()` when `pPlayer != NULL`.
 * - Death event dispatch: when `m_fCurrentHitPoints < 1.0f` and neither modifier `9` nor `8` is present in `m_modifierList` (`+0x678`), reads `nDeathStyle = m_nLastDamageStyle` (`+0x778`). If `nDeathStyle != -1`, looks up the 188-byte (`0xbc`) `CDeathStyleRecord` in `g_pGameEngine->m_pRules->m_pStyleTable->m_pRecords` (`[+0xac]->[+0xc]->[+0x4c]`) for custom death event type (`+0x90`) and subtype (`+0x94`), falling back to `(0x20, 1)` when `<= 0` or when type `2` lacks modifier `0x5f` (triggering event `0x5f` first). Creates the event via `CEventManager::CreateEvent`, sets flag `0x20` (`+0x0a`), stores `nDeathStyle` (`+0x1c`), binds `m_oidLastAttacker` (`+0x30`) as source and object param `1`, and dispatches via `DispatchEvent`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) requires zero local stack frame (reusing the `fNewHP` argument slot for `uint32_t`-to-`float` conversion and `CObjectId` temporaries), computes `0xbc * nDeathStyle` via `lea eax, [ebx+ebx*2]; shl eax, 4; sub eax, ebx; *4`, and folds both default `nEventType = 0x20` fallbacks into a shared tail block (`0x4c902b`).
 */

#include "je_common.h"
#include <stdlib.h>

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

struct CModifierList {
    int32_t HasModifier(int32_t nModifierId);
};

struct CGameEvent {
    uint8_t m_pad00[0xa];
    uint8_t m_bFlags;                // 0x0a
    uint8_t m_pad0b[0x11];
    int32_t m_nStyleId;              // 0x1c

    void SetSourceId(const CObjectId& oid);
    void SetObjectParam(int32_t nIndex, const CObjectId& oid);
};

struct CEventManager {
    CGameEvent* CreateEvent(int32_t nEventType, int32_t nSubType);
};

struct CDebugFlags {
    int32_t IsFlagSet(int32_t nFlagId);
};

struct CDeathStyleRecord {
    uint8_t m_pad00[0x90];
    int32_t m_nDeathEventType;       // 0x90
    int32_t m_nDeathEventSubType;    // 0x94
    uint8_t m_pad98[0x24];           // total size 0xbc (188 bytes)
};

struct CStyleTable {
    uint8_t m_pad00[0x4c];
    CDeathStyleRecord* m_pRecords;   // 0x4c
};

struct CRulesManager {
    uint8_t m_pad00[0xc];
    CStyleTable* m_pStyleTable;      // 0x0c
};

struct CGameEngine {
    uint8_t m_pad00[0xa0];
    CEventManager* m_pEventManager;  // 0xa0
    uint8_t m_padA4[0x8];
    CRulesManager* m_pRules;         // 0xac
    uint8_t m_padB0[0x4];
    CDebugFlags* m_pDebugFlags;      // 0xb4
};

extern CGameEngine* g_pGameEngine;
extern int32_t g_bGodModeCheat;

struct CCreatureNode;

struct CPlayerCreature {
    uint8_t m_pad000[0x1144];
    uint8_t m_nActiveFollowerIndex;  // 0x1144

    CCreatureNode* GetFollower(int32_t nIndex);
    void PlayFollowerVoice(int32_t nVoiceId);
    void NotifyHealthChanged();
};

struct CCreatureNode {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual CPlayerCreature* AsPlayer(); // 0x28 (slot 10)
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
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual int32_t CanSpeak();          // 0x94 (slot 37)
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual uint32_t GetMaxHitPoints();  // 0xe0 (slot 56)

    uint8_t m_pad004[0x2c];
    uint32_t m_oidLastAttacker;          // 0x030
    uint8_t m_pad034[0x43c];
    float m_fCurrentHitPoints;           // 0x470
    uint8_t m_pad474[0x54];
    int32_t m_nMinHitPoints;             // 0x4c8
    uint8_t m_pad4cc[0x1ac];
    CModifierList m_modifierList;        // 0x678
    uint8_t m_pad679[0xff];
    int32_t m_nLastDamageStyle;          // 0x778

    int32_t IsInvulnerable(int32_t nFlag);
    int32_t IsLowHealth();
    int32_t IsIncapacitated();
    void PlayLowHealthVoice(int32_t nVoiceId);
    void TriggerEvent(int32_t nEvent, int32_t nFlag, int32_t nParam, uint32_t nMask);
    void DispatchEvent(CGameEvent* pEvent, int32_t nArgA, int32_t nArgB);

    void SetCurrentHitPoints(float fNewHP, int32_t bForceOverride);
};

void CCreatureNode::SetCurrentHitPoints(float fNewHP, int32_t bForceOverride) {
    if (!IsInvulnerable(0) || bForceOverride != 0) {
        int32_t bWasLowHP = IsLowHealth();

        if (fNewHP < (float)m_nMinHitPoints) {
            m_fCurrentHitPoints = (float)m_nMinHitPoints;
        } else {
            m_fCurrentHitPoints = fNewHP;
        }

        if (AsPlayer() != NULL && g_pGameEngine->m_pDebugFlags->IsFlagSet(0x2c)) {
            if (m_fCurrentHitPoints < 1.0f) {
                m_fCurrentHitPoints = 1.0f;
            }
        }

        if (AsPlayer() != NULL && g_bGodModeCheat != 0) {
            if (m_fCurrentHitPoints < 1.0f) {
                m_fCurrentHitPoints = 1.0f;
            }
        }

        if ((float)GetMaxHitPoints() < m_fCurrentHitPoints) {
            m_fCurrentHitPoints = (float)GetMaxHitPoints();
        }

        CPlayerCreature* pPlayer = AsPlayer();
        if (!bWasLowHP && IsLowHealth()) {
            CCreatureNode* pFollower;
            if (pPlayer != NULL &&
                (pFollower = pPlayer->GetFollower(pPlayer->m_nActiveFollowerIndex)) != NULL &&
                !pFollower->IsIncapacitated() &&
                pFollower->CanSpeak() &&
                (rand() % 2) != 0)
            {
                pPlayer->PlayFollowerVoice(0x16);
            } else {
                PlayLowHealthVoice(0xb);
            }
        }

        if (pPlayer != NULL) {
            pPlayer->NotifyHealthChanged();
        }
    }

    if (m_fCurrentHitPoints < 1.0f &&
        !m_modifierList.HasModifier(9) &&
        !m_modifierList.HasModifier(8))
    {
        int32_t nDeathStyle = m_nLastDamageStyle;
        int32_t nEventType = 0;
        int32_t nEventSubType = 1;

        if (nDeathStyle != -1) {
            CDeathStyleRecord* pRec = &g_pGameEngine->m_pRules->m_pStyleTable->m_pRecords[nDeathStyle];
            nEventType = pRec->m_nDeathEventType;
            if (nEventType > 0) {
                nEventSubType = pRec->m_nDeathEventSubType;
            }
        }
        if (nEventType <= 0) {
            nEventType = 0x20;
        } else if (nEventType == 2 && !m_modifierList.HasModifier(0x5f)) {
            nEventType = 0x20;
            nEventSubType = 1;
            TriggerEvent(0x5f, 0, -1, 0x40000000);
        }

        CGameEvent* pEvent = g_pGameEngine->m_pEventManager->CreateEvent(nEventType, nEventSubType);
        pEvent->m_bFlags |= 0x20;
        pEvent->m_nStyleId = nDeathStyle;
        pEvent->SetSourceId(CObjectId(m_oidLastAttacker));
        pEvent->SetObjectParam(1, CObjectId(m_oidLastAttacker));
        DispatchEvent(pEvent, 0, 0);
    }
}
