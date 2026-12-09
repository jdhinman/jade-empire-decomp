// Function: je_game_004bdac0
// Address:  0x004bdac0 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:49:35.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bdac0
/*
 * Notes:
 * CCreature::SetActiveStyleState (0x004bdac0, 169 bytes, __thiscall, 1 stack arg, ret 0x4) updates the byte state flag (+0x05) on a creature's currently active martial-arts combat style and notifies the combat system when style notifications are enabled.
 * 
 * Parameters & object layout:
 * - nState (uint8_t, [esp+4]): new state byte written to m_aCombatStyles[m_nActiveStyleIndex]->m_nStyleState (+0x05).
 * - CCreature:
 *   - vtable slot 10 (+0x28): virtual int IsStyleUpdateSuppressed().
 *   - +0x08: CObjectID m_oidObject (4-byte ID with self-check copy constructor).
 *   - +0x464: CExoArrayList<CCombatStyle*> m_aCombatStyles (m_nNum at +0x464, m_pElement at +0x46C).
 *   - +0x584: int m_nActiveStyleIndex.
 *   - +0x588: int m_bStyleNotificationEnabled.
 *   - +0x620: CCombatSystem* m_pCombatSystem (NotifyStyleChanged(CObjectID) at 0x0043dd90).
 * 
 * Algorithm & side effects:
 * 1. Clamps m_nActiveStyleIndex to 0 if negative.
 * 2. Asserts via g_pExoBase->m_pDebug->Assert(0x29E8, ".\\ccreature.cpp", "This creature knows no styles.") if m_aCombatStyles.m_nNum <= 0.
 * 3. Indexes m_aCombatStyles[m_nActiveStyleIndex] (with bounds assertion at exobase.h:0x72B) and stores nState at byte offset +0x05.
 * 4. Calls virtual IsStyleUpdateSuppressed(); if 0 and m_bStyleNotificationEnabled != 0, passes m_oidObject by value to m_pCombatSystem->NotifyStyleChanged.
 * 
 * Compiler codegen:
 * - MSVC 7.1 reuses EAX (known 0 after `test eax, eax; jne`) for `cmp [esi+0x588], eax`, and inlines CObjectID's self-check copy constructor directly into the outgoing stack argument slot.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    uint32_t m_nID;

    CObjectID() : m_nID(0) {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CCombatStyle {
    uint8_t m_pad00[0x05];
    uint8_t m_nStyleState; // +0x05
};

struct CCombatSystem {
    void NotifyStyleChanged(CObjectID oidCreature);
};

struct CCreature {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual int IsStyleUpdateSuppressed(); // +0x28 (slot 10)

    uint8_t m_pad04[0x04];
    CObjectID m_oidObject;                         // +0x08
    uint8_t m_pad0C[0x458];
    CExoArrayList<CCombatStyle*> m_aCombatStyles;  // +0x464
    uint8_t m_pad470[0x114];
    int m_nActiveStyleIndex;                       // +0x584
    int m_bStyleNotificationEnabled;               // +0x588
    uint8_t m_pad58C[0x94];
    CCombatSystem* m_pCombatSystem;                // +0x620

    void SetActiveStyleState(uint8_t nState);
};

void CCreature::SetActiveStyleState(uint8_t nState) {
    if (m_nActiveStyleIndex < 0) {
        m_nActiveStyleIndex = 0;
    }

    if (m_aCombatStyles.m_nNum <= 0) {
        g_pExoBase->m_pDebug->Assert(0x29E8, ".\\ccreature.cpp", "This creature knows no styles.");
    }

    m_aCombatStyles[m_nActiveStyleIndex]->m_nStyleState = nState;

    if (!IsStyleUpdateSuppressed() && m_bStyleNotificationEnabled != 0) {
        m_pCombatSystem->NotifyStyleChanged(m_oidObject);
    }
}
