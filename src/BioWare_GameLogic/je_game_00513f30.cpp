// Function: je_game_00513f30
// Address:  0x00513f30 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:50.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513f30
/*
 * Notes:
 * CGuiDialogState::ClearState (0x00513f30, 17 B) resets the dialog state's active flag at offset +0x14 to zero and invokes the __cdecl helper ResetDialogHelper (0x0051c0f0) with this.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiDialogState instance storing int m_nActiveFlag at offset +0x14.
 * - nUnused (int, [esp+0x04]): unused __thiscall stack parameter (cleaned via ret 0x4).
 * 
 * Behavior & Invariants:
 * 1. Clears this->m_nActiveFlag (+0x14) to 0.
 * 2. Passes this to ResetDialogHelper (0x0051c0f0) to perform secondary dialog state cleanup.
 * 3. Cleans the 4-byte __cdecl argument via pop ecx and returns with ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 schedules push ecx ahead of mov DWORD PTR [ecx+0x14], 0 and uses pop ecx instead of add esp, 4 to clean the single __cdecl argument, matching all 5 instructions in 17 bytes.
 */

struct CGuiDialogState;

extern void ResetDialogHelper(CGuiDialogState* pState);

struct CGuiDialogState {
    unsigned char m_pad00[0x14];
    int m_nActiveFlag;

    void ClearState(int nUnused);
};

void CGuiDialogState::ClearState(int nUnused) {
    m_nActiveFlag = 0;
    ResetDialogHelper(this);
}
