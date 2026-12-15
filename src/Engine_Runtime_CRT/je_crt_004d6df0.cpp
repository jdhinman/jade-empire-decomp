// Function: je_crt_004d6df0
// Address:  0x004d6df0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:33:31.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d6df0
/*
 * Notes:
 * CCreatureStateManager::Shutdown (VA 0x004D6DF0) tears down a controller's owned polymorphic effect controller and auxiliary state object, ensuring both pointers are safely stopped, destroyed, and cleared to null.
 * 
 * Struct layout (CCreatureStateManager, __thiscall):
 * - +0x64 (m_pEffectController): pointer to a polymorphic CEffectController whose vtable exposes its scalar deleting destructor at +0x04 (slot index 1) and virtual StopEffect(int) at +0x4C (slot index 19).
 * - +0x70 (m_pAuxiliaryData): pointer to a non-polymorphic CAuxiliaryStateData whose destructor is at VA 0x004B61D0, freed with operator delete (VA 0x006B2306).
 * 
 * Algorithm & side effects:
 * 1. If m_pEffectController (+0x64) is non-null, invokes virtual StopEffect(0xFE) (+0x4C) to halt active effects before destruction.
 * 2. Reloads m_pEffectController (+0x64); if non-null, invokes its virtual deleting destructor (+0x04) with flag 1 (delete memory).
 * 3. Sets m_pEffectController (+0x64) to nullptr.
 * 4. Loads m_pAuxiliaryData (+0x70) into edi; if non-null, invokes ~CAuxiliaryStateData() (0x004B61D0) followed by operator delete(edi) (0x006B2306).
 * 5. Sets m_pAuxiliaryData (+0x70) to nullptr and returns.
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) preserves esi (this) and edi (m_pAuxiliaryData), interleaves the null write to [esi+0x64] between test edi, edi and je, and clears [esi+0x70] after pop edi.
 */

#include "je_common.h"

class CEffectController {
public:
    virtual void VSlot00();
    virtual ~CEffectController();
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
    virtual void StopEffect(int nEffectCode);
};

class CAuxiliaryStateData {
public:
    ~CAuxiliaryStateData();
};

class CCreatureStateManager {
public:
    uint8_t m_pad00[0x64];
    CEffectController* m_pEffectController;
    uint8_t m_pad68[0x8];
    CAuxiliaryStateData* m_pAuxiliaryData;

    void Shutdown();
};

void CCreatureStateManager::Shutdown() {
    if (m_pEffectController != 0) {
        m_pEffectController->StopEffect(0xFE);
    }
    if (m_pEffectController != 0) {
        delete m_pEffectController;
    }
    m_pEffectController = 0;
    if (m_pAuxiliaryData != 0) {
        delete m_pAuxiliaryData;
    }
    m_pAuxiliaryData = 0;
}
