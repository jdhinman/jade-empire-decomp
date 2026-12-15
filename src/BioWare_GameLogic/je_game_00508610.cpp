// Function: je_game_00508610
// Address:  0x00508610 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:12:51.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508610
/*
 * Notes:
 * Role & Subsystem:
 * CCombatStateHandler::OnCombatEvent is a combat/AI state callback in BioWare_GameLogic.cpp. When invoked with a valid creature object and combat event context, it queues a timed response action (type 0x2b, duration 2.0f) targeting the object ID stored in the event context.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to CCombatStateHandler (unused).
 * - pObject (CGameObject*, [esp+0x4]): Candidate game object; virtual slot +0x18 (AsCreature) downcasts to CGameCreature*.
 * - pContext (CCombatEventContext*, [esp+0x8]): Event payload containing unsigned int m_nTargetObjectId at offset +0xd8.
 * - g_nCombatHandlerResult (int, VA 0x006f4e74): Global status constant (1) returned in EAX.
 * 
 * Algorithm & Side Effects:
 * Validates that pObject is non-null, pObject->AsCreature() returns a non-null CGameCreature*, and pContext is non-null. If all checks pass, retrieves pContext->GetTargetObjectId() (+0xd8), re-fetches pObject->AsCreature(), and calls CGameCreature::QueueCombatResponse(0x2b, 0, nTargetId, 2.0f) (VA 0x004be030). Always returns g_nCombatHandlerResult.
 * 
 * Edge Cases & Codegen:
 * Safely no-ops when pObject is NULL, not a creature, or pContext is NULL. Compiled under MSVC 2003 (/O2) as __thiscall (ret 0x8) preserving ESI; using the inline GetTargetObjectId accessor allocates EAX for [eax+0xd8] while pushing 2.0f as raw IEEE-754 immediate 0x40000000.
 */

class CGameCreature {
public:
    void QueueCombatResponse(int nActionType, int nSubType, unsigned int nTargetId, float fDuration);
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
};

struct CCombatEventContext {
    unsigned char m_pad00[0xd8];
    unsigned int m_nTargetObjectId;

    unsigned int GetTargetObjectId() const { return m_nTargetObjectId; }
};

extern int g_nCombatHandlerResult;

class CCombatStateHandler {
public:
    int OnCombatEvent(CGameObject* pObject, CCombatEventContext* pContext);
};

int CCombatStateHandler::OnCombatEvent(CGameObject* pObject, CCombatEventContext* pContext) {
    if (pObject != 0 && pObject->AsCreature() != 0 && pContext != 0) {
        pObject->AsCreature()->QueueCombatResponse(0x2b, 0, pContext->GetTargetObjectId(), 2.0f);
    }
    return g_nCombatHandlerResult;
}
