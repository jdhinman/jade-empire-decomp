// Function: je_crt_00560e70
// Address:  0x00560e70 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:18.631Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560e70
/*
 * Notes:
 * Subsystem & Role:
 * UI panel event callback CPanelMap::OnResetSelection in the Jade Empire UI menu subsystem. Clears the panel's active selection by invoking SelectEntry(-1) (0x0055F7D0) and resets the panel's floating-point cooldown/debounce timer at offset +0x460C to 0.3 seconds (IEEE-754 0x3E99999A).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelMap* panel instance with float m_fCooldownTimer at +0x460C.
 * - pSender, nEventType: Standard unused __thiscall UI event callback parameters (8 bytes cleaned via ret 0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and calls SelectEntry(-1) to clear any highlighted map entry.
 * 2. Stores the immediate 32-bit float constant 0.3f (0x3E99999A) into m_fCooldownTimer (+0x460C) and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits a direct dword immediate store (mov DWORD PTR [esi+0x460c], 0x3e99999a) without touching the x87 FPU stack, matching all 7 instructions and ret 0x8 cleanly.
 */

class CPanelMap {
public:
    unsigned char m_pad00[0x460c];
    float m_fCooldownTimer;

    void SelectEntry(int nIndex);
    void OnResetSelection(void* pSender, int nEventType);
};

void CPanelMap::OnResetSelection(void* pSender, int nEventType) {
    SelectEntry(-1);
    m_fCooldownTimer = 0.3f;
}
