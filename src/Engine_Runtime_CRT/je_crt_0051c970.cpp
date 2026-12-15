// Function: je_crt_0051c970
// Address:  0x0051c970 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:26:13.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c970
/*
 * Notes:
 * CGuiPanel::SetFocusedControl (VA 0x0051C970) transfers UI focus within a GUI panel/screen to a new CGuiControl, dispatching focus-lost and focus-gained notifications and optionally triggering the target control's focus sound effect.
 * 
 * Struct layout:
 * - CGuiPanel (__thiscall):
 *   - +0x28 (m_pGuiSoundSet): pointer to CGuiSoundSet used to play indexed UI sound effects via PlayGuiSound(int8_t) (0x0051BF00).
 *   - +0x2C (m_pFocusedControl): pointer to the currently focused CGuiControl (may be null).
 * - CGuiControl:
 *   - vtable +0x18 (slot index 6): virtual HandleFocusEvent(int nEventId, int bActive).
 *   - +0x49 (m_nFocusSoundId): signed 8-bit sound table index played when the control gains focus.
 * 
 * Parameters & ABI:
 * - __thiscall (ECX = this, callee cleans 8 bytes via ret 0x8).
 * - pControl ([esp+0x8] after push esi): new CGuiControl to focus (or nullptr to clear focus).
 * - bPlaySound ([esp+0x10] after push esi/edi): non-zero to play the new control's focus sound.
 * 
 * Algorithm & edge cases:
 * 1. If m_pFocusedControl == pControl, returns immediately with no side effects.
 * 2. If the previous m_pFocusedControl is non-null, notifies it with HandleFocusEvent(0x1E, 1) (focus lost).
 * 3. Stores m_pFocusedControl = pControl. If pControl is non-null, notifies it with HandleFocusEvent(0x1D, 1) (focus gained).
 * 4. If both bPlaySound and m_pGuiSoundSet are non-zero, calls m_pGuiSoundSet->PlayGuiSound(pControl->m_nFocusSoundId).
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) keeps this in edi and pControl in esi, interleaves test esi, esi with storing m_pFocusedControl, and loads m_nFocusSoundId into al before pushing eax.
 */

#include "je_common.h"

class CGuiSoundSet {
public:
    void PlayGuiSound(int8_t nSoundId);
};

class CGuiControl {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void HandleFocusEvent(int nEventId, int bActive);

    uint8_t m_pad04[0x45];
    int8_t m_nFocusSoundId;
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiSoundSet* m_pGuiSoundSet;
    CGuiControl* m_pFocusedControl;

    void SetFocusedControl(CGuiControl* pControl, int bPlaySound);
};

void CGuiPanel::SetFocusedControl(CGuiControl* pControl, int bPlaySound) {
    if (m_pFocusedControl != pControl) {
        if (m_pFocusedControl != 0) {
            m_pFocusedControl->HandleFocusEvent(0x1E, 1);
        }
        m_pFocusedControl = pControl;
        if (pControl != 0) {
            pControl->HandleFocusEvent(0x1D, 1);
            if (bPlaySound != 0 && m_pGuiSoundSet != 0) {
                m_pGuiSoundSet->PlayGuiSound(pControl->m_nFocusSoundId);
            }
        }
    }
}
