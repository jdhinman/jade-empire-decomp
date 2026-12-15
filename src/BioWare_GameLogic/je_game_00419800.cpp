// Function: je_game_00419800
// Address:  0x00419800 (385 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:44:44.298Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419800
/*
 * Notes:
 * Initializes and resets a CCombatState controller instance for a creature/actor in BioWare_GameLogic.cpp.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CCombatState* instance.
 * - `pProvider` ([esp+0x18]): CCombatOwnerProvider* queried via vtable +0x04 to obtain `m_pOwner` (+0x38), whose vtable +0x58 returns `m_fOwnerRadius` (+0x1A4) on x87 ST(0).
 * - `nStyleId` ([esp+0x1C]): combat style identifier passed by address to `g_pAppManager->m_pCombatTableManager->LookupStyleEntry(&nStyleId)` (+0xA0), storing the result in `m_nStyleEntryIndex` (+0x1F8).
 * - Object IDs (`+0x3C`, `+0x40`, `+0x44`, `+0x1C4`, `+0x1C8`, `+0x214`) are reset to `g_oidInvalid` (`0xFFFFFFFF`).
 * - Cooldown floats (`+0x158`, `+0x174`, `+0x18C`) are set to `-1.0f`, priority slots (`+0x200..+0x202`) to `99` (`0x63`), default style token (`+0x1EC`) to `0x3B75`, and all timer/state flags (`+0x98..+0x230`) to `0`.
 * 
 * Algorithm & Codegen:
 * - If `m_pHistory` (+0x1FC) is non-null, destroys and reallocates a fresh 0x28-byte `CCombatHistory(this)` under an SEH frame (state 0).
 * - Caching `CCombatTableManager* pMgr` shifts the MSVC 7.1 scratch register phase (`eax/ecx/edx`) to match all 90 instructions exactly.
 */

#include "je_common.h"

extern uint32_t g_oidInvalid;

class CCombatOwner {
public:
    virtual void Unused00() = 0;
    virtual void Unused04() = 0;
    virtual void Unused08() = 0;
    virtual void Unused0C() = 0;
    virtual void Unused10() = 0;
    virtual void Unused14() = 0;
    virtual void Unused18() = 0;
    virtual void Unused1C() = 0;
    virtual void Unused20() = 0;
    virtual void Unused24() = 0;
    virtual void Unused28() = 0;
    virtual void Unused2C() = 0;
    virtual void Unused30() = 0;
    virtual void Unused34() = 0;
    virtual void Unused38() = 0;
    virtual void Unused3C() = 0;
    virtual void Unused40() = 0;
    virtual void Unused44() = 0;
    virtual void Unused48() = 0;
    virtual void Unused4C() = 0;
    virtual void Unused50() = 0;
    virtual void Unused54() = 0;
    virtual float GetCombatRadius() = 0;
};

class CCombatOwnerProvider {
public:
    virtual void Unused00() = 0;
    virtual CCombatOwner* GetCombatOwner() = 0;
};

class CCombatTableManager {
public:
    int LookupStyleEntry(int* pStyleId);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CCombatTableManager* m_pCombatTableManager;
};

extern CAppManager* g_pAppManager;

class CCombatState;

class CCombatHistory {
public:
    CCombatHistory(CCombatState* pOwner);
    ~CCombatHistory();

    unsigned char m_pad00[0x28];
};

class CCombatState {
public:
    void Initialize(CCombatOwnerProvider* pProvider, int nStyleId);

    unsigned char m_pad000[0x38];
    CCombatOwner* m_pOwner;
    uint32_t m_oidTargetPrimary;
    uint32_t m_oidTargetSecondary;
    uint32_t m_oidTargetTertiary;
    unsigned char m_pad048[0x50];
    int m_nStateFlag98;
    int m_nStateFlag9C;
    unsigned char m_pad0A0[0x2c];
    int m_nTimerCCLow;
    int m_nTimerCCHigh;
    int m_nStateFlagD4;
    unsigned char m_pad0D8[0x28];
    int m_nStateFlag100;
    unsigned char m_pad104[0x28];
    int m_nStateFlag12C;
    unsigned char m_pad130[0x28];
    float m_fTimer158;
    unsigned char m_pad15C[0x8];
    int m_nStateFlag164;
    unsigned char m_pad168[0xc];
    float m_fTimer174;
    unsigned char m_pad178[0x4];
    int m_nStateFlag17C;
    unsigned char m_pad180[0xc];
    float m_fTimer18C;
    unsigned char m_pad190[0x4];
    int m_nStateFlag194;
    unsigned char m_pad198[0xc];
    float m_fOwnerRadius;
    unsigned char m_pad1A8[0x18];
    int m_nActiveMode;
    uint32_t m_oidLastAttacker;
    uint32_t m_oidLastTarget;
    unsigned char m_pad1CC[0x20];
    int m_nDefaultStyleToken;
    int m_nTimer1F0Low;
    int m_nTimer1F0High;
    int m_nStyleEntryIndex;
    CCombatHistory* m_pHistory;
    uint8_t m_nPrioritySlot0;
    uint8_t m_nPrioritySlot1;
    uint8_t m_nPrioritySlot2;
    uint8_t m_pad203;
    int m_nPendingCount;
    int m_nCounter208;
    int m_nCounter20C;
    int m_nCounter210;
    uint32_t m_oidFocusTarget;
    unsigned char m_pad218[0x18];
    int m_nStateFlag230;
};

void CCombatState::Initialize(CCombatOwnerProvider* pProvider, int nStyleId) {
    m_pOwner = pProvider->GetCombatOwner();
    m_fOwnerRadius = m_pOwner->GetCombatRadius();
    m_oidTargetPrimary = g_oidInvalid;
    m_oidTargetSecondary = g_oidInvalid;
    m_oidTargetTertiary = g_oidInvalid;
    m_nTimerCCHigh = 0;
    m_nTimerCCLow = 0;
    m_nTimer1F0High = 0;
    m_nTimer1F0Low = 0;
    CCombatTableManager* pMgr = g_pAppManager->m_pCombatTableManager;
    m_nStyleEntryIndex = pMgr->LookupStyleEntry(&nStyleId);
    m_nActiveMode = 0;
    m_nDefaultStyleToken = 0x3b75;

    if (m_pHistory != 0) {
        delete m_pHistory;
        m_pHistory = new CCombatHistory(this);
    }

    m_fTimer18C = -1.0f;
    m_fTimer158 = -1.0f;
    m_fTimer174 = -1.0f;
    m_nPrioritySlot0 = 99;
    m_nPrioritySlot1 = 99;
    m_nPrioritySlot2 = 99;
    m_nPendingCount = 0;
    m_oidLastAttacker = g_oidInvalid;
    m_oidLastTarget = g_oidInvalid;
    m_nCounter208 = 0;
    m_nCounter20C = 0;
    m_nCounter210 = 0;
    m_oidFocusTarget = g_oidInvalid;
    m_nStateFlag98 = 0;
    m_nStateFlag9C = 0;
    m_nStateFlagD4 = 0;
    m_nStateFlag100 = 0;
    m_nStateFlag12C = 0;
    m_nStateFlag164 = 0;
    m_nStateFlag17C = 0;
    m_nStateFlag194 = 0;
    m_nStateFlag230 = 0;
}
