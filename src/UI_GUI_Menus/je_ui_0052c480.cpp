// Function: je_ui_0052c480
// Address:  0x0052c480 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:42:25.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c480
/*
 * Notes:
 * CGuiStylePanel::SetLocked updates the panel's locked flag and toggles the enabled/visible bitfield on every combat-style slot UI control when the panel is currently shown.
 * 
 * Parameters: int bLocked, stored into m_bLocked (offset +0xE0 on CGuiStylePanel).
 * 
 * Algorithm: after assigning m_bLocked = bLocked, if m_bHidden (offset +0xF4) is zero, it caches the slot count from g_nSlotCount into a local loop bound nCount and iterates over the global 48-byte-stride slot descriptor table g_aSlots[0 .. nCount - 1]. For each slot, if bLocked is non-zero and i equals g_nSelectedSlot, it sets bit 1 (m_bEnabled, offset +0x38 bitfield) on g_aSlots[i].m_pControl to 1; otherwise it sets m_bEnabled to (bLocked == 0).
 * 
 * Under MSVC 7.1 /O2, caching g_nSlotCount in a local integer places the loop bound in ebp (preventing pointer-aliasing reloads after bitfield writes), enables constant-hoisting of bitmask 0x2 into edx and ebx bit-masking via sete/add/xor/and/xor, and matches all 39 instructions including loop alignment with zero stack delta.
 */

struct CGuiControl {
    int m_nPad0[14];
    unsigned int m_bFlag0 : 1;
    unsigned int m_bEnabled : 1;
};

struct SSlotDescriptor {
    CGuiControl* m_pControl;
    int m_nPad4[11];
};

extern int g_nSlotCount;
extern SSlotDescriptor g_aSlots[];
extern int g_nSelectedSlot;

class CGuiStylePanel {
public:
    int m_nPad0[56];
    int m_bLocked;
    int m_nPadE4[4];
    int m_bHidden;

    void SetLocked(int bLocked);
};

void CGuiStylePanel::SetLocked(int bLocked) {
    m_bLocked = bLocked;
    if (m_bHidden == 0) {
        int nCount = g_nSlotCount;
        for (int i = 0; i < nCount; ++i) {
            if (bLocked && i == g_nSelectedSlot) {
                g_aSlots[i].m_pControl->m_bEnabled = 1;
            } else {
                g_aSlots[i].m_pControl->m_bEnabled = (bLocked == 0);
            }
        }
    }
}
