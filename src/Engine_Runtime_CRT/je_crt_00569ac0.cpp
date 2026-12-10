// Function: je_crt_00569ac0
// Address:  0x00569ac0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:52.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569ac0
/*
 * Notes:
 * CGuiDialogGroup::SetGroupControlsEnabled (Engine_Runtime_CRT.cpp, 0x00569ac0, 97 bytes) toggles the enabled bitfield flag across five embedded GUI control state slots within a dialog panel group.
 * 
 * Parameters (thiscall, ret 0x4):
 * - bEnabled (uint32_t): Bit 0 controls the new enabled state; shifted left by 1 into bit 1 of each control slot's flag word.
 * 
 * Key struct layout (CGuiDialogGroup):
 * - m_cPrimarySlot (+0x10C), m_cTabSlotA (+0x848), m_cTabSlotB (+0xA38), m_cTabSlotC (+0xC28), m_cTabSlotD (+0xE18): 32-bit bitfield words where bit 1 stores the control enabled flag.
 * 
 * Algorithm and side effects:
 * Masks bEnabled to bit 0, shifts it to bit 1 via add eax, eax, and performs read-modify-write (and 0xfffffffd; or eax) on the five slot flag words in the exact order +0x10C, +0xC28, +0x848, +0xA38, +0xE18 without altering any other status bits.
 * 
 * Compiler codegen notes:
 * Declaring m_bEnabled as the second 1-bit field in a 32-bit bitfield struct causes MSVC 7.1 /O2 to emit the exact shared (bEnabled & 1) << 1 computation (and eax, 1; add eax, eax) and five consecutive bit-clear/or/store sequences.
 */

struct SGuiControlSlot {
    uint32_t m_bVisible : 1;
    uint32_t m_bEnabled : 1;
    uint32_t m_nOther : 30;
    void SetEnabled(int b) { m_bEnabled = b; }
};

class CGuiDialogGroup {
public:
    uint32_t m_pad00[0x10C / 4];
    SGuiControlSlot m_cPrimarySlot;   // +0x10C
    uint32_t m_pad110[(0x848 - 0x110) / 4];
    SGuiControlSlot m_cTabSlotA;      // +0x848
    uint32_t m_pad84C[(0xA38 - 0x84C) / 4];
    SGuiControlSlot m_cTabSlotB;      // +0xA38
    uint32_t m_padA3C[(0xC28 - 0xA3C) / 4];
    SGuiControlSlot m_cTabSlotC;      // +0xC28
    uint32_t m_padC2C[(0xE18 - 0xC2C) / 4];
    SGuiControlSlot m_cTabSlotD;      // +0xE18

    void SetGroupControlsEnabled(uint32_t bEnabled);
};

void CGuiDialogGroup::SetGroupControlsEnabled(uint32_t bEnabled)
{
    m_cPrimarySlot.SetEnabled((int)bEnabled);
    m_cTabSlotC.SetEnabled((int)bEnabled);
    m_cTabSlotA.SetEnabled((int)bEnabled);
    m_cTabSlotB.SetEnabled((int)bEnabled);
    m_cTabSlotD.SetEnabled((int)bEnabled);
}
