// Function: je_crt_004cd300
// Address:  0x004cd300 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:39:41.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cd300
/*
 * Notes:
 * CCreatureObject::CancelCombat terminates active combat for a creature, logging `"AMF: %x CANCELLING COMBAT\n"`, notifying its current area, clearing client target or NPC combat flags when currently in combat, and resetting the embedded target tracker.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): polymorphic `CCreatureObject*` with:
 *   - vtable `+0x28` (slot 10): `IsPlayerControlled()`
 *   - vtable `+0x7C` (slot 31): `GetArea()` returning `CAreaObject*`
 *   - `+0x008`: `uint32_t m_nObjectID`
 *   - `+0x588`: `int m_bInCombat`
 *   - `+0x58C`: embedded `CTargetTracker m_TargetTrack`
 * - `bUnused` (stack arg 1): unused 4-byte parameter (`ret 0x4`).
 * - `CObjectID`: 4-byte handle wrapper whose copy constructor guards `if (this != &rhs)` and whose default constructor reads `g_nInvalidCombatTarget`.
 * 
 * Algorithm and Side Effects:
 * 1. Logs `"AMF: %x CANCELLING COMBAT\n"` with `m_nObjectID` via varargs `g_pExoBase->m_pDebug->WriteLog`.
 * 2. If `GetArea()` returns non-null, invokes `GetArea()->NotifyCombatCancelled()`.
 * 3. If `m_bInCombat != 0`: for player-controlled creatures calls `g_pClientApp->SetActiveTarget(CObjectID(g_nInvalidObjectID))`; for non-player creatures calls `SetCombatFlag(0)`.
 * 4. Resets `m_TargetTrack.ResetTarget(MakeInvalidID(), 0)`.
 * 
 * Compiler Notes:
 * Caching `CExoDebug* pDebug = g_pExoBase->m_pDebug` reproduces the prologue register sequence, while returning a local `CObjectID` from inline `MakeInvalidID()` evaluated inside the argument list after `push 0` forces the 4-byte stack slot (`push ecx`) and sinks the `g_nInvalidCombatTarget` load inside the `cmp eax, edx; je` copy-constructor guard.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteLog(const char* szFormat, ...);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_nInvalidCombatTarget;

struct CObjectID {
    uint32_t m_nID;
    CObjectID() : m_nID(g_nInvalidCombatTarget) {}
    CObjectID(uint32_t id) : m_nID(id) {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

extern uint32_t g_nInvalidObjectID;

inline CObjectID MakeInvalidID() {
    CObjectID id;
    return id;
}

struct CClientApp {
    void SetActiveTarget(CObjectID id);
};

extern CClientApp* g_pClientApp;

struct CAreaObject {
    void NotifyCombatCancelled();
};

struct CTargetTracker {
    void ResetTarget(CObjectID id, int bNotify);
};

struct CCreatureObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsPlayerControlled(); // +0x28
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CAreaObject* GetArea(); // +0x7C

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectID;         // +0x08
    uint8_t m_pad0C[0x57C];
    int m_bInCombat;              // +0x588
    CTargetTracker m_TargetTrack; // +0x58C

    void SetCombatFlag(int bEnabled);
    void CancelCombat(int bUnused);
};

void CCreatureObject::CancelCombat(int bUnused) {
    CExoDebug* pDebug = g_pExoBase->m_pDebug;
    pDebug->WriteLog("AMF: %x CANCELLING COMBAT\n", m_nObjectID);

    if (GetArea() != 0) {
        GetArea()->NotifyCombatCancelled();
    }

    if (m_bInCombat != 0) {
        if (IsPlayerControlled()) {
            g_pClientApp->SetActiveTarget(CObjectID(g_nInvalidObjectID));
        } else {
            SetCombatFlag(0);
        }
    }

    m_TargetTrack.ResetTarget(MakeInvalidID(), 0);
}
