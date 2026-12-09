// Function: je_game_004d7f70
// Address:  0x004d7f70 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:53:54.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d7f70
/*
 * Notes:
 * CCharacterObject::ResetCharacter (0x004d7f70, 182 B, BioWare_GameLogic.cpp) resets a character/game object's subsystems while preserving the object-type bitfield inside its CObjectID, then notifies every active 0x74-byte slot listener with the active module's parameter at +0x1C8.
 * 
 * Parameters and layout:
 * - this (ecx): CCharacterObject* with CObjectID m_oidSelf at +0x08, inline array of 0x74-byte CSlotRecord entries starting at +0x458 (each holding CSlotListener* at +0x00, virtual OnReset at vtable +0x08 / slot 2), and int32 m_nNumSlots at +0x1F24.
 * - Global g_pGameApp (0x0076c924) -> m_pServer (+0xA0) -> GetModule() (0x004246d0), returning CModule* with uint32_t m_nResetParam at +0x1C8.
 * - Globals for CObjectID type encoding: g_nObjectTypeMask (0x006e8340 = 0x07f80000), g_nObjectTypeShift (0x006e8344 = 19), and g_nInvalidObjectId (0x006e832c = 0xffffffff).
 * - Callees: ClearBaseState (0x004d8a20), ResetCombatState (0x004d7a60), ResetInventoryState (0x004d6840), and ResetEffectState (0x004d5fc0).
 * 
 * Algorithm and edge cases:
 * - Fetches pModule, calls ClearBaseState(), extracts nType = m_oidSelf.GetType() and reapplies it via m_oidSelf.SetType(nType) (clearing m_nId to 0 first when equal to g_nInvalidObjectId), then invokes the three subsystem reset methods.
 * - If pModule != NULL, loops i = 0 .. m_nNumSlots - 1 and calls m_aSlots[i].m_pListener->OnReset(pModule->m_nResetParam) for every non-null listener.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/G7) inlines GetType()/SetType(), strength-reduces &m_aSlots[i] into edi (+= 0x74), and emits all 58 instructions with zero stack frame.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;
extern uint32_t g_nInvalidObjectId;

struct CObjectID {
    uint32_t m_nId;

    uint32_t GetType() const {
        return (m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift;
    }

    void SetType(uint32_t nType) {
        if (m_nId == g_nInvalidObjectId) {
            m_nId = 0;
        }
        m_nId &= ~g_nObjectTypeMask;
        m_nId |= (nType << g_nObjectTypeShift) & g_nObjectTypeMask;
    }
};

struct CSlotListener {
    virtual void V0();
    virtual void V1();
    virtual void OnReset(uint32_t nModuleParam); // +0x08
};

struct CSlotRecord {
    CSlotListener* m_pListener; // +0x00
    uint8_t m_pad04[0x70];
}; // size 0x74

struct CModule {
    uint8_t m_pad00[0x1C8];
    uint32_t m_nResetParam; // +0x1C8
};

struct CServerExoApp {
    CModule* GetModule();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServer; // +0xA0
};

extern CGameApp* g_pGameApp;

struct CCharacterObject {
    uint8_t m_pad00[0x8];
    CObjectID m_oidSelf;           // +0x08
    uint8_t m_pad0C[0x44C];
    CSlotRecord m_aSlots[1];       // +0x458
    uint8_t m_pad4CC[0x1A58];
    int m_nNumSlots;               // +0x1F24

    void ClearBaseState();
    void ResetCombatState();
    void ResetInventoryState();
    void ResetEffectState();
    void ResetCharacter();
};

void CCharacterObject::ResetCharacter() {
    CModule* pModule = g_pGameApp->m_pServer->GetModule();
    ClearBaseState();
    uint32_t nType = m_oidSelf.GetType();
    m_oidSelf.SetType(nType);
    ResetCombatState();
    ResetInventoryState();
    ResetEffectState();

    if (pModule != 0) {
        for (int i = 0; i < m_nNumSlots; ++i) {
            if (m_aSlots[i].m_pListener != 0) {
                m_aSlots[i].m_pListener->OnReset(pModule->m_nResetParam);
            }
        }
    }
}
