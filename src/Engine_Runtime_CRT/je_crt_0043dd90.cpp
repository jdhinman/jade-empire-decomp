// Function: je_crt_0043dd90
// Address:  0x0043dd90 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:30:35.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043dd90
/*
 * Notes:
 * CGameController::ResetWithTarget (VA 0x0043DD90) resets a game/UI controller's internal state, binds a new primary target reference alongside a default-initialized empty secondary reference, and executes four sequential refresh/UI-synchronization passes.
 * 
 * Types & ABI:
 * - CObjectRef (4 bytes): lightweight handle/reference wrapper containing a single pointer/ID field (m_pObject at +0x00), a default constructor that zeroes m_pObject, and a copy constructor that guards assignment with a self-copy check (if (this != &rhs) m_pObject = rhs.m_pObject).
 * - CGameController::ResetWithTarget(CObjectRef hTarget): __thiscall (ECX = this, callee cleans 4 bytes via ret 0x4).
 * 
 * Call sequence & side effects:
 * 1. ResetState() (0x00439670): zeroes controller tracking fields (+0x0C, +0x10, +0x90, +0x94, +0xD8, +0xE8..+0xF8).
 * 2. BindTarget(hTarget, CObjectRef(), 0) (0x00436A60): passes hTarget and a default-constructed CObjectRef by value plus flag 0.
 * 3. RefreshBindings() (0x00436B50), UpdateMetrics() (0x00439880), SyncUiElements() (0x00438A00), and FinalizeLayout() (0x0043DA60) invoked in order on this (esi).
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) reserves stack slots for the two by-value CObjectRef arguments using push ecx, inlines the default constructor (mov DWORD PTR [eax], 0) and the copy constructor's this != &rhs check (lea ecx, [esp+0x14]; cmp eax, ecx; je), and reloads ecx from esi before each subsequent __thiscall.
 */

#include "je_common.h"

struct CObjectRef {
    void* m_pObject;

    CObjectRef() : m_pObject(0) {}
    CObjectRef(const CObjectRef& rhs) {
        if (this != &rhs) {
            m_pObject = rhs.m_pObject;
        }
    }
};

class CGameController {
public:
    void ResetState();
    void BindTarget(CObjectRef hPrimary, CObjectRef hSecondary, int nFlags);
    void RefreshBindings();
    void UpdateMetrics();
    void SyncUiElements();
    void FinalizeLayout();

    void ResetWithTarget(CObjectRef hTarget);
};

void CGameController::ResetWithTarget(CObjectRef hTarget) {
    ResetState();
    BindTarget(hTarget, CObjectRef(), 0);
    RefreshBindings();
    UpdateMetrics();
    SyncUiElements();
    FinalizeLayout();
}
