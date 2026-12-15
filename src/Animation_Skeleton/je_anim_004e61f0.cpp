// Function: je_anim_004e61f0
// Address:  0x004e61f0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:06:45.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e61f0
/*
 * Notes:
 * CNWSCreature::ResetCreatureState (VA 0x004e61f0, 186 B, Animation_Skeleton.cpp) resets base object state, lazily allocates the creature's combat/animation subobject if missing, and reinitializes combat, timer, and style fields to their default values.
 * 
 * Parameters & Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): creature instance.
 * - `+0x7e8`: `CObjectId m_oidTarget` (4-byte object ID struct assigned from `g_oidInvalid` at `0x6e832c`).
 * - `+0x7f0`: `CCreatureCombatState* m_pCombatState` (28-byte `0x1c` heap object constructed by `0x45a5d0` under SEH `fs:[0]`).
 * - `+0x848`: `uint8_t m_bStateFlag` (zeroed).
 * - `+0x97c..+0x98c`: five timer dwords (`+0x97c` zeroed, then `+0x98c..+0x980` zeroed in reverse chained order).
 * - `+0x1180`: `uint32_t m_nActionCounter` (`0`), `+0x1214`: `int m_nActiveStyle` (`-1`), `+0x1218`: `float m_fBlendWeight` (`-1.0f` / `0xbf800000`), `+0x124c`: `int m_nPendingState` (`-1`), `+0x1250`: `int m_nMaxSlots` (`8`).
 * 
 * Algorithm & Codegen:
 * Calls `ResetObjectBase()` (`0x4b64e0`), assigns `m_oidTarget = g_oidInvalid`, lazily allocates `m_pCombatState = new CCreatureCombatState(this)` when null, and clears the state fields. Modeling `m_oidTarget` as a `CObjectId` struct with an inline `operator=` keeps `mov [esi+0x7e8], eax` scheduled immediately before `cmp [esi+0x7f0], ebx` for an exact 46/46 match.
 */

struct CNWSCreature;

struct CCreatureCombatState {
    unsigned char m_aData[0x1c];
    CCreatureCombatState(CNWSCreature* pOwner);
};

struct CObjectId {
    unsigned int m_nId;
    CObjectId& operator=(const CObjectId& rhs) {
        m_nId = rhs.m_nId;
        return *this;
    }
};

extern const CObjectId g_oidInvalid;

struct CNWSCreature {
    unsigned char m_pad0000[0x7e8];
    CObjectId m_oidTarget;
    unsigned int m_pad07EC;
    CCreatureCombatState* m_pCombatState;
    unsigned char m_pad07F4[0x54];
    unsigned char m_bStateFlag;
    unsigned char m_pad0849[0x133];
    unsigned int m_nTimer0;
    unsigned int m_nTimer1;
    unsigned int m_nTimer2;
    unsigned int m_nTimer3;
    unsigned int m_nTimer4;
    unsigned char m_pad0990[0x7f0];
    unsigned int m_nActionCounter;
    unsigned char m_pad1184[0x90];
    int m_nActiveStyle;
    float m_fBlendWeight;
    unsigned char m_pad121C[0x30];
    int m_nPendingState;
    int m_nMaxSlots;

    void ResetObjectBase();
    void ResetCreatureState();
};

void CNWSCreature::ResetCreatureState() {
    ResetObjectBase();
    m_oidTarget = g_oidInvalid;
    if (m_pCombatState == 0) {
        m_pCombatState = new CCreatureCombatState(this);
    }
    m_bStateFlag = 0;
    m_nActionCounter = 0;
    m_nTimer0 = 0;
    m_nTimer1 = m_nTimer2 = m_nTimer3 = m_nTimer4 = 0;
    m_nActiveStyle = -1;
    m_fBlendWeight = -1.0f;
    m_nPendingState = -1;
    m_nMaxSlots = 8;
}
