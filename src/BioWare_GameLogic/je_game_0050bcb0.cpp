// Function: je_game_0050bcb0
// Address:  0x0050bcb0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:49:16.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050bcb0
/*
 * Notes:
 * CCombatEventHandler::OnEntityTriggered (VA 0x0050bcb0, 76 bytes, BioWare_GameLogic.cpp) is a combat/interaction event callback that validates a target game entity and interaction context before posting a notification through PostCombatNotification (VA 0x00504c20).
 * 
 * Parameters (__thiscall, this in ECX, ret 0xC):
 * - pEntity (stack +0x4): pointer to a CGameEntity whose vtable slot +0x18 (IsActiveEntity) checks whether the entity is active/valid and whose handle sits at +0x08 (m_hEntity).
 * - pContext (stack +0x8): pointer to a CInteractionContext containing a 32-bit context identifier at offset +0xD8 (m_nContextId).
 * - pUserData (stack +0xC): unused third callback parameter required by the 3-argument handler signature (cleaned via ret 0xC).
 * 
 * Algorithm & Side Effects:
 * If pEntity is non-null, its virtual check at vtable +0x18 returns non-zero, and pContext is non-null, the method calls PostCombatNotification(__cdecl, 7 DWORD arguments, add esp 0x1C) with:
 *   (pContext->GetContextId(), pEntity->m_hEntity, 3, -1, 1, 0, 1).
 * Regardless of whether the notification is posted, the method returns the global status value stored at VA 0x006F4E74 (g_nEventContinueResult, value 1).
 * 
 * Compiler Codegen Notes:
 * Passing CObjectHandle by value invokes its inlined copy constructor with a self-copy guard (cmp ecx, eax; je) directly into the reserved stack slot (push ecx; mov ecx, esp). Retrieving pContext->m_nContextId via the inline getter GetContextId() causes MSVC 7.1 (/O2 /Oy) to allocate EAX rather than ECX for the [edx+0xD8] load and push immediately before the call, matching all 31 instructions with zero stack delta.
 */

#include "je_common.h"

class CObjectHandle {
public:
    uint32_t m_nId;

    CObjectHandle(const CObjectHandle& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CGameEntity {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual int IsActiveEntity() = 0;

    int m_nEntityFlags;
    CObjectHandle m_hEntity;
};

struct CInteractionContext {
    unsigned char m_pad00[0xD8];
    uint32_t m_nContextId;

    uint32_t GetContextId() const {
        return m_nContextId;
    }
};

extern int g_nEventContinueResult;

extern "C" void PostCombatNotification(
    uint32_t nContextId,
    CObjectHandle hEntity,
    int nNotifyType,
    int nSubType,
    int nFlagA,
    int nFlagB,
    int nFlagC);

class CCombatEventHandler {
public:
    int OnEntityTriggered(CGameEntity* pEntity, CInteractionContext* pContext, void* pUserData);
};

int CCombatEventHandler::OnEntityTriggered(CGameEntity* pEntity, CInteractionContext* pContext, void* pUserData) {
    (void)pUserData;
    if (pEntity != 0 && pEntity->IsActiveEntity() && pContext != 0) {
        PostCombatNotification(
            pContext->GetContextId(),
            pEntity->m_hEntity,
            3,
            -1,
            1,
            0,
            1);
    }
    return g_nEventContinueResult;
}
