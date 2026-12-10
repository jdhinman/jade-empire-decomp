// Function: je_game_00592a90
// Address:  0x00592a90 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:56:10.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592a90
/*
 * Notes:
 * Subsystem: GUI Dialog / Popup Panel Configuration (`CGuiDialogPanel::Configure`, BioWare_GameLogic.cpp).
 * Role: Configures a GUI dialog panel's display mode, primary and secondary localized/string labels, option flags, and numeric parameter, clears style bit 1 when `bOptionB` is false, and triggers layout refresh, state notification, and finalization.
 * 
 * Parameters & Key Struct Offsets (`CGuiDialogPanel*` in `ecx`):
 * - `+0x00`: vtable (`+0x08` = `OnUpdateState(void*, int)`).
 * - `+0x3d0`: `unsigned int m_nStyleFlags` (bit 1 cleared via `and ..., ~2` when `bOptionB == 0`).
 * - `+0xd00`: embedded state block passed by address (`&m_nStateData`) to virtual `OnUpdateState(&m_nStateData, 0)`.
 * - `+0x2ad4`: `int m_nMode` (from arg 1).
 * - `+0x2ad8`: `CExoString m_sPrimaryText` (assigned via `CExoString::operator=` at `0x653700`).
 * - `+0x2ae4`: `CExoString m_sSecondaryText` (assigned via `CExoString::operator=` at `0x653700`).
 * - `+0x2af0`: `unsigned char m_bOptionA`, `+0x2af4`: `int m_nOptionValue`, `+0x2af8`: `unsigned char m_bOptionB`.
 * - Stack args (`ret 0x18`, 24 bytes): `(int nMode, const CExoString& sPrimary, const CExoString& sSecondary, unsigned char bOptionA, int nOptionValue, unsigned char bOptionB)`.
 * 
 * Algorithm & Modding Hooks:
 * Stores all six configuration arguments into the panel, clears flag bit `0x2` on `m_nStyleFlags` if `bOptionB == 0`, calls `RefreshLayout()` (`0x592190`), invokes virtual `+0x08` with `(&m_nStateData, 0)`, and finishes with `FinalizeSetup()` (`0x5918f0`). Modders overriding dialog text or forcing optional buttons visible can hook `Configure` (`0x592a90`) to rewrite `sPrimary`/`sSecondary` or force `bOptionB = 1`.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    CExoString& operator=(const CExoString& rhs);
};

class CGuiDialogPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void OnUpdateState(void* pState, int nFlag); // +0x08

    unsigned char m_pad04[0x3cc];
    unsigned int m_nStyleFlags;       // +0x3d0
    unsigned char m_pad3d4[0x92c];
    int m_nStateData;                 // +0xd00
    unsigned char m_padd04[0x1dd0];
    int m_nMode;                      // +0x2ad4
    CExoString m_sPrimaryText;        // +0x2ad8
    unsigned char m_pad2ae0[0x4];
    CExoString m_sSecondaryText;      // +0x2ae4
    unsigned char m_pad2aec[0x4];
    unsigned char m_bOptionA;         // +0x2af0
    unsigned char m_pad2af1[0x3];
    int m_nOptionValue;               // +0x2af4
    unsigned char m_bOptionB;         // +0x2af8

    void RefreshLayout();
    void FinalizeSetup();
    void Configure(int nMode, const CExoString& sPrimary, const CExoString& sSecondary, unsigned char bOptionA, int nOptionValue, unsigned char bOptionB);
};

void CGuiDialogPanel::Configure(int nMode, const CExoString& sPrimary, const CExoString& sSecondary, unsigned char bOptionA, int nOptionValue, unsigned char bOptionB) {
    m_nMode = nMode;
    m_sPrimaryText = sPrimary;
    m_sSecondaryText = sSecondary;
    m_bOptionA = bOptionA;
    m_nOptionValue = nOptionValue;
    m_bOptionB = bOptionB;
    if (!bOptionB) {
        m_nStyleFlags &= ~2u;
    }
    RefreshLayout();
    OnUpdateState(&m_nStateData, 0);
    FinalizeSetup();
}
