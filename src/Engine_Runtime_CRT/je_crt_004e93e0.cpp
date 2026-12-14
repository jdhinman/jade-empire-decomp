// Function: je_crt_004e93e0
// Address:  0x004e93e0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:55:01.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e93e0
/*
 * Notes:
 * CClientController::SetActiveEntityValue (Engine_Runtime_CRT.cpp, 48 bytes, __thiscall) updates a 32-bit state field (+0xfc) on the currently active client entity obtained through the global application manager's client subsystem. Invoked by game-logic state management routines (caller at 0x004f3b30).
 * 
 * Parameters & Layout:
 * - this (ECX): Unused CClientController* receiver (immediately overwritten by the subsystem lookup).
 * - nValue ([esp+0x4]): 32-bit integer value written to the active entity's field at offset +0xfc.
 * - Globals & Offsets:
 *   - g_pAppManager (0x0076c924): Global application manager pointer.
 *   - g_pAppManager->m_pClientExoApp (+0xa0): Pointer to the client application internal object.
 *   - m_pClientExoApp->m_pSubsystem (+0x124): Polymorphic subsystem pointer with virtual method GetEntityByIndex(int32_t) at vtable offset +0x90 (slot 36).
 *   - CClientEntity::m_nActiveValue (+0xfc): Destination 32-bit field updated when an entity is returned.
 * 
 * Behavior & Invariants:
 * Safely guards both m_pSubsystem and the returned entity pointer against NULL before writing nValue, leaving state unchanged if either is absent. Assumes g_pAppManager and m_pClientExoApp are non-null.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 loads the subsystem pointer directly into ECX, dispatches vtable[+0x90] with push 0xffffffff (-1), and reuses ECX for [esp+0x4] without saving any callee-saved registers.
 */

#include "je_common.h"

struct CClientEntity {
    uint8_t m_pad00[0xfc];
    int32_t m_nActiveValue;
};

class CClientSubsystem {
public:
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
    virtual void VSlot10();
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
    virtual CClientEntity* GetEntityByIndex(int32_t nIndex);
};

struct CClientExoAppInternal {
    uint8_t m_pad00[0x124];
    CClientSubsystem* m_pSubsystem;
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CClientController {
public:
    void SetActiveEntityValue(int32_t nValue);
};

void CClientController::SetActiveEntityValue(int32_t nValue) {
    CClientSubsystem* pSub = g_pAppManager->m_pClientExoApp->m_pSubsystem;
    if (pSub != 0) {
        CClientEntity* pEntity = pSub->GetEntityByIndex(-1);
        if (pEntity != 0) {
            pEntity->m_nActiveValue = nValue;
        }
    }
}
