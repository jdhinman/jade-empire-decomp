// Function: je_game_005916d0
// Address:  0x005916d0 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:05:19.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005916d0
/*
 * Notes:
 * Finalizes character creation from the GUI summary panel by collecting three optional choice selections, saving them to the player profile, and submitting the full character creation payload to the client world manager.
 * 
 * Subsystem & Role:
 * Part of the Aurora character-creation GUI (`CGuiCharGenSummaryPanel::OnConfirmCreation`). Gathers up to three conditional option-box values (defaulting disabled entries to `-1`), persists them into `CPlayerProfileData`, commits the profile, and dispatches `SubmitCharacterCreation` (`0x429de0`).
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiCharGenSummaryPanel*` containing:
 *   - `+0x1b78`: `SCharGenOptionBox m_aOptions[3]` (stride `0x514`, `int m_nSelectedValue` at `+0x4c`, giving offsets `+0x1bc4`, `+0x20d8`, `+0x25ec`)
 *   - `+0x2ab4`: `int m_abOptionEnabled[3]`
 *   - `+0x2ad4`: `int m_nAppearanceId`, `+0x2ad8`: name field, `+0x2ae4`: portrait field, `+0x2af0`: `unsigned char m_bFlagA`, `+0x2af4`: `int m_nStyleId`, `+0x2af8`: `unsigned char m_bFlagB`
 * - `nUnused1`, `nUnused2`: unused GUI callback parameters (`ret 0x8`).
 * - Global `g_pClientExoApp` (`0x76c924`): `m_pWorldManager` (`+0xa0`), `m_pProfileData` (`+0xb8`, with `int m_aSelections[3]` at `+0x198` and `CommitProfileChanges()` at `0x457610`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i = 0..2`: populates `aSelected[i] = m_abOptionEnabled[i] ? m_aOptions[i].m_nSelectedValue : -1`.
 * 2. Copies `aSelected[0..2]` into `g_pClientExoApp->m_pProfileData->m_aSelections[0..2]` and calls `CommitProfileChanges()`.
 * 3. Calls `g_pClientExoApp->m_pWorldManager->SubmitCharacterCreation(...)` with all 9 fields including `aSelected[0..2]`.
 * 
 * Edge Cases & Invariants:
 * - Disabled option boxes always record and transmit `-1`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 fully unrolls both 3-iteration `for` loops, allocates `sub esp, 0xc` for `int aSelected[3]` without saving `ebp`, promotes elements 0 and 1 to `ebx`/`edi`, and spills element 2 to `[esp+0x14]` across `CommitProfileChanges()`.
 */

class CPlayerProfileData {
public:
    unsigned char m_pad00[0x198];
    int m_aSelections[3];

    void CommitProfileChanges();
};

class CClientWorldManager {
public:
    void SubmitCharacterCreation(
        int nAppearanceId,
        void* pNameData,
        void* pPortraitData,
        unsigned char bFlagA,
        int nStyleId,
        unsigned char bFlagB,
        int nSel0,
        int nSel1,
        int nSel2);
};

struct CClientExoAppStub {
    unsigned char m_pad00[0xa0];
    CClientWorldManager* m_pWorldManager;
    unsigned char m_padA4[0x14];
    CPlayerProfileData* m_pProfileData;
};

extern CClientExoAppStub* g_pClientExoApp;

struct SCharGenOptionBox {
    unsigned char m_pad00[0x4c];
    int m_nSelectedValue;
    unsigned char m_pad50[0x4c4];
};

class CGuiCharGenSummaryPanel {
public:
    unsigned char m_pad00[0x1b78];
    SCharGenOptionBox m_aOptions[3];
    int m_abOptionEnabled[3];
    unsigned char m_pad2AC0[0x14];
    int m_nAppearanceId;
    int m_nNameField;
    unsigned char m_pad2ADC[0x8];
    int m_nPortraitField;
    unsigned char m_pad2AE8[0x8];
    unsigned char m_bFlagA;
    unsigned char m_pad2AF1[0x3];
    int m_nStyleId;
    unsigned char m_bFlagB;

    void OnConfirmCreation(int nUnused1, int nUnused2);
};

void CGuiCharGenSummaryPanel::OnConfirmCreation(int nUnused1, int nUnused2) {
    int aSelected[3];
    for (int i = 0; i < 3; ++i) {
        if (m_abOptionEnabled[i]) {
            aSelected[i] = m_aOptions[i].m_nSelectedValue;
        } else {
            aSelected[i] = -1;
        }
    }

    CPlayerProfileData* pProfile = g_pClientExoApp->m_pProfileData;
    for (int j = 0; j < 3; ++j) {
        pProfile->m_aSelections[j] = aSelected[j];
    }
    g_pClientExoApp->m_pProfileData->CommitProfileChanges();

    g_pClientExoApp->m_pWorldManager->SubmitCharacterCreation(
        m_nAppearanceId,
        &m_nNameField,
        &m_nPortraitField,
        m_bFlagA,
        m_nStyleId,
        m_bFlagB,
        aSelected[0],
        aSelected[1],
        aSelected[2]);
}
