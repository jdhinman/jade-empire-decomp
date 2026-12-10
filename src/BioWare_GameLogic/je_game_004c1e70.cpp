// Function: je_game_004c1e70
// Address:  0x004c1e70 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:23:05.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c1e70
/*
 * Notes:
 * CCreature::ClearStanceVisual clears the active martial-style stance visual effect from a creature, optionally broadcasting a combat event notification first.
 * 
 * Parameters: int bBroadcast (when non-zero, invokes TriggerCombatEvent(17, 0, -1, 2.0f), where 2.0f is encoded as 0x40000000).
 * 
 * Key fields on CCreature: m_nObjectId (4-byte CObjectId at offset +0x08 with a user-defined copy constructor performing a self-assignment check).
 * 
 * Algorithm: if bBroadcast is non-zero, triggers combat event 17 with arguments (0, -1, 2.0f). Next, selects the stance visual effect ID: defaults to 141 (0x8D), or switches to 190 (0xBE) when IsAlternateStyle() returns non-zero. Calls CheckObjectEffect(m_nObjectId, nEffectId, 1) passing m_nObjectId by value; if the effect is active, removes it via RemoveObjectEffect(m_nObjectId, nEffectId, 0).
 * 
 * Under MSVC 7.1 /O2, defining CObjectId(const CObjectId&) with a this != &other check emits push ecx / mov eax, esp / cmp eax, esi / je / mov reg, [esi] / mov [eax], reg for both by-value calls, matching all 42 instructions with zero stack delta.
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

extern "C" int CheckObjectEffect(CObjectId nObjId, int nEffectId, int bFlag);
extern "C" void RemoveObjectEffect(CObjectId nObjId, int nEffectId, int bFlag);

class CCreature {
public:
    int m_nPad0[2];
    CObjectId m_nObjectId;

    void TriggerCombatEvent(int nType, int nArg1, int nArg2, float fDuration);
    int IsAlternateStyle();
    void ClearStanceVisual(int bBroadcast);
};

void CCreature::ClearStanceVisual(int bBroadcast) {
    if (bBroadcast != 0) {
        TriggerCombatEvent(17, 0, -1, 2.0f);
    }
    int nEffectId = 141;
    if (IsAlternateStyle() != 0) {
        nEffectId = 190;
    }
    if (CheckObjectEffect(m_nObjectId, nEffectId, 1) != 0) {
        RemoveObjectEffect(m_nObjectId, nEffectId, 0);
    }
}
