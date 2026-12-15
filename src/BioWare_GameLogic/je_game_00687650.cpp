// Function: je_game_00687650
// Address:  0x00687650 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:28:53.631Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687650
/*
 * Notes:
 * Subsystem & Role:
 * Controller shutdown and owned-subsystem teardown method in BioWare_GameLogic.cpp (CGameController::Shutdown, __thiscall, 0 stack arguments). Resets controller state, invokes internal cleanup, notifies the attached polymorphic subsystem of shutdown, and destroys it.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameController instance; offset +0xDC stores int m_nActiveState (cleared to 0), and offset +0x120 holds CManagedSubsystem* m_pSubsystem.
 * - CManagedSubsystem: vtable+0x00 (slot 0) is the scalar deleting destructor; vtable+0x8C (slot 35) is virtual void NotifyShutdown(int nFlags, int nReason).
 * 
 * Algorithm & Side Effects:
 * 1. Sets this->m_nActiveState (+0xDC) to 0 and calls CGameController::ResetInternal() (0x685B90).
 * 2. If this->m_pSubsystem (+0x120) is non-NULL, dispatches m_pSubsystem->NotifyShutdown(0, 3) via vtable+0x8C.
 * 3. Deletes m_pSubsystem via its virtual scalar deleting destructor (flag 1) and zeroes this->m_pSubsystem (+0x120).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves this in ESI across all calls. Because NotifyShutdown may theoretically mutate this->m_pSubsystem, the compiler reloads [esi+0x120] and emits the standard C++ delete null guard before calling the scalar deleting destructor at [edx] with push 1.
 */

#include "je_common.h"

class CManagedSubsystem {
public:
    virtual ~CManagedSubsystem();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void NotifyShutdown(int nFlags, int nReason);
};

class CGameController {
public:
    unsigned char m_pad00[0xdc];
    int m_nActiveState;
    unsigned char m_padE0[0x40];
    CManagedSubsystem* m_pSubsystem;

    void ResetInternal();
    void Shutdown();
};

void CGameController::Shutdown() {
    m_nActiveState = 0;
    ResetInternal();
    if (m_pSubsystem != 0) {
        m_pSubsystem->NotifyShutdown(0, 3);
        delete m_pSubsystem;
        m_pSubsystem = 0;
    }
}
