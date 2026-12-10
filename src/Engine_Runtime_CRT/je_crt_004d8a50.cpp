// Function: je_crt_004d8a50
// Address:  0x004d8a50 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:46:14.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8a50
/*
 * Notes:
 * Subsystem: Combat/gameplay unit lifecycle deactivation (Engine_Runtime_CRT / CCombatUnit).
 * Role: CCombatUnit::DeactivateComponents(int bKeepActiveFlag) optionally clears the unit's active bit flag and sequentially deactivates three optional subsystem components queried through virtual getters.
 * Parameters and struct layout:
 * - this (ecx): CCombatUnit instance with m_nFlags (+0x04) holding bit 0 (0x1) as the active state bit.
 * - bKeepActiveFlag ([esp+0x04]): if 0, bit 0 of m_nFlags is cleared via `m_nFlags &= ~1u`.
 * - Virtual component accessors: GetComponentC() at vtable +0x78, GetComponentA() at vtable +0x7C, GetComponentB() at vtable +0x88.
 * Algorithm and side effects:
 * When bKeepActiveFlag == 0, clears bit 0 of m_nFlags (+0x04). Then sequentially checks GetComponentA() (+0x7C), GetComponentB() (+0x88), and GetComponentC() (+0x78); for each non-null component pointer returned, re-queries the accessor and invokes that component's non-virtual Deactivate() method.
 * Modding hooks and codegen details:
 * Modders inspecting encounter reset, stun, or unit deactivation behavior can check bit 0 of m_nFlags (+0x04) and hook the three component Deactivate() calls. MSVC 7.1 preserves `this` in esi and tests bKeepActiveFlag before saving esi with a branchless `and DWORD PTR [esi+0x4], 0xfffffffe`.
 */

#include "je_common.h"

class CUnitComponentA {
public:
    void Deactivate();
};

class CUnitComponentB {
public:
    void Deactivate();
};

class CUnitComponentC {
public:
    void Deactivate();
};

class CCombatUnit {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74();
    virtual CUnitComponentC* GetComponentC();
    virtual CUnitComponentA* GetComponentA();
    virtual void v80(); virtual void v84();
    virtual CUnitComponentB* GetComponentB();

    unsigned int m_nFlags;

    void DeactivateComponents(int bKeepActiveFlag);
};

void CCombatUnit::DeactivateComponents(int bKeepActiveFlag) {
    if (bKeepActiveFlag == 0) {
        m_nFlags &= ~1u;
    }
    if (GetComponentA() != 0) {
        GetComponentA()->Deactivate();
    }
    if (GetComponentB() != 0) {
        GetComponentB()->Deactivate();
    }
    if (GetComponentC() != 0) {
        GetComponentC()->Deactivate();
    }
}
