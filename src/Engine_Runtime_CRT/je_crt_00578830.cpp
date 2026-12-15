// Function: je_crt_00578830
// Address:  0x00578830 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:35:45.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578830
/*
 * Notes:
 * Confirms a slot selection on a panel/controller, optionally swapping a 32-bit value between the active slot and an embedded default slot before refreshing and notifying a sub-handler (`CSlotPanel::OnConfirmSelection`, `Engine_Runtime_CRT.cpp`, VA 0x00578830, 69 bytes, __thiscall void).
 * 
 * Parameters & layout:
 * - `this` (ECX): `CSlotPanel` instance containing `CSubHandler* m_pSubHandler` (+0x28), `CSlotRecord* m_pActiveSlot` (+0x2c), embedded `CSlotRecord m_defaultSlot` (+0x1294, with 32-bit `m_nValue` at +0x4c), `uint32_t m_nSwapEnabled` (+0x4f8c), and `uint32_t m_nHandlerParam` (+0x4f94).
 * - `nArg1`, `nArg2` ([esp+4], [esp+8]): Unused callback parameters cleaned via `ret 8`.
 * 
 * Algorithm & side effects:
 * - If `m_nSwapEnabled != 0` and `m_pActiveSlot != &m_defaultSlot`, compares `m_pActiveSlot->m_nValue` against `m_defaultSlot.m_nValue`.
 * - When the two values differ, swaps them in place and invokes `this->RefreshSlots()` (VA 0x005784b0).
 * - Unconditionally forwards `m_nHandlerParam` to `m_pSubHandler->UpdateState(m_nHandlerParam)` (VA 0x0051da10).
 * 
 * Codegen details:
 * - MSVC 7.1 `/O2` defers `push esi` until inside the `pActive != &m_defaultSlot` guard (shrink-wrapping the `esi` save around the swap check), holding `nDefaultVal` in `edx` and `nActiveVal` in `esi`.
 */

#include "je_common.h"

struct CSlotRecord {
    unsigned char m_pad00[0x4c];
    uint32_t m_nValue;
};

class CSubHandler {
public:
    void UpdateState(uint32_t nParam);
};

class CSlotPanel {
public:
    unsigned char m_pad0000[0x28];
    CSubHandler* m_pSubHandler;
    CSlotRecord* m_pActiveSlot;
    unsigned char m_pad0030[0x1264];
    CSlotRecord m_defaultSlot;
    unsigned char m_pad12E4[0x3ca8];
    uint32_t m_nSwapEnabled;
    uint32_t m_nUnused4F90;
    uint32_t m_nHandlerParam;

    void RefreshSlots();
    void OnConfirmSelection(int nArg1, int nArg2);
};

void CSlotPanel::OnConfirmSelection(int nArg1, int nArg2) {
    if (m_nSwapEnabled) {
        CSlotRecord* pActive = m_pActiveSlot;
        CSlotRecord* pDefault = &m_defaultSlot;
        if (pActive != pDefault) {
            uint32_t nDefaultVal = pDefault->m_nValue;
            uint32_t nActiveVal = pActive->m_nValue;
            if (nActiveVal != nDefaultVal) {
                pActive->m_nValue = nDefaultVal;
                pDefault->m_nValue = nActiveVal;
                RefreshSlots();
            }
        }
    }
    m_pSubHandler->UpdateState(m_nHandlerParam);
}
