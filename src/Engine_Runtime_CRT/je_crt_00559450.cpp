// Function: je_crt_00559450
// Address:  0x00559450 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:13:38.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00559450
/*
 * Notes:
 * CGuiSaveLoadScreen::OnDeleteConfirm (VA 0x00559450, Engine_Runtime_CRT.cpp) handles confirmation callbacks for deleting a saved game from the save/load UI panel, refreshing the save list, clamping selection, and restoring the default logo preview when no saves remain.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiSaveLoadScreen panel instance.
 * - nEventId ([esp+4]): UI callback event code (unused).
 * - pSender ([esp+8]): originating CGuiControl* or sentinel confirmation token (1 or &g_DeleteConfirmControl at 0x0075b528).
 * - +0x0D4 (CGuiListBox m_listMainSaves, size 0x54C) and +0x620 (CGuiListBox m_listAltSaves, size 0x54C): dual save-slot list boxes, each containing flags byte at +0x38 (bit 0x02 = active/visible), int32_t m_nItemCount at +0x4F0, and int16_t m_nSelectedIndex at +0x51E.
 * - +0x160C (CGuiImage m_imgPreview): save screenshot preview control.
 * - +0x1FB0 (CGuiLabel m_lblEmptySlot): empty-list status label.
 * - +0x2ACC (uint32_t m_nSelectedSaveId): identifier of the save slot queued for deletion.
 * 
 * Algorithm & Side Effects:
 * 1. Guards execution on pSender == (CGuiControl*)1 || pSender == &g_DeleteConfirmControl.
 * 2. Plays UI sound ID 7 via g_pGameApp->m_pAudioSystem->PlayUISound (0x005613a0).
 * 3. Computes the target post-deletion index from whichever list box is active (m_listAltSaves when flags & 2 else m_listMainSaves), clamping it to at most m_nItemCount - 2.
 * 4. Deletes m_nSelectedSaveId via CSaveGameManager::DeleteSaveSlot (0x004244c0), rebuilds the list via RefreshSaveList(&m_listMainSaves, 0) (0x005589c0), and calls SetSelectedIndex(nIndex, 0) (0x00523a40) on the active list box.
 * 5. If m_listMainSaves.m_nItemCount <= 0, updates m_lblEmptySlot color to (1.0f, 0.3f, 1.0f) via 0x0052a640 and loads the "jadelogo" CExoResRef (0x00656c00) into m_imgPreview (0x00526b70).
 * 
 * Compiler Codegen Notes:
 * Using an explicit if/else calling SetSelectedIndex(nIndex, 0) on both list boxes reproduces MSVC 7.1's argument hoisting (push 0; push edi before the branch) and tail-merge. Defining CExoResRef with uint32_t[4] preserves the 16-byte stack frame (sub esp, 0x10) without triggering /GS security cookies.
 */

#include "je_common.h"

struct CExoResRef {
    uint32_t m_aData[4];
    CExoResRef(const char* szResRef);
};

class CAudioSystem {
public:
    void PlayUISound(int32_t nSoundId);
};

class CSaveGameManager {
public:
    void DeleteSaveSlot(uint32_t nSlotId);
};

class CGameApp {
public:
    uint8_t m_pad00[0xA0];
    CSaveGameManager* m_pSaveGameManager;
    uint8_t m_padA4[0x10];
    CAudioSystem* m_pAudioSystem;
};

extern CGameApp* g_pGameApp;

class CGuiControl {
public:
    uint8_t m_pad00[0x38];
    uint8_t m_nFlags;
};

extern CGuiControl g_DeleteConfirmControl;

class CGuiListBox {
public:
    uint8_t m_pad00[0x38];
    uint8_t m_nFlags;
    uint8_t m_pad39[0x4B7];
    int32_t m_nItemCount;
    uint8_t m_pad4F4[0x2A];
    int16_t m_nSelectedIndex;
    uint8_t m_pad520[0x2C];

    void SetSelectedIndex(int32_t nIndex, int32_t bNotify);
};

class CGuiImage {
public:
    void SetTexture(const CExoResRef* pResRef, int32_t nFlags);
};

class CGuiLabel {
public:
    void SetHighlightColor(float fRed, float fGreen, float fBlue, int32_t nArg4, int32_t nArg5, int32_t bFlag);
};

class CGuiSaveLoadScreen {
public:
    uint8_t m_pad00[0xD4];
    CGuiListBox m_listMainSaves;
    CGuiListBox m_listAltSaves;
    uint8_t m_padB6C[0xAA0];
    CGuiImage m_imgPreview;
    uint8_t m_pad160D[0x9A3];
    CGuiLabel m_lblEmptySlot;
    uint8_t m_pad1FB1[0xB1B];
    uint32_t m_nSelectedSaveId;

    void RefreshSaveList(CGuiListBox* pListBox, int32_t bResetSelection);
    void OnDeleteConfirm(int32_t nEventId, CGuiControl* pSender);
};

void CGuiSaveLoadScreen::OnDeleteConfirm(int32_t nEventId, CGuiControl* pSender) {
    if (pSender == (CGuiControl*)1 || pSender == &g_DeleteConfirmControl) {
        g_pGameApp->m_pAudioSystem->PlayUISound(7);

        int32_t nIndex;
        int32_t nCount;
        if (m_listAltSaves.m_nFlags & 2) {
            nIndex = m_listAltSaves.m_nSelectedIndex;
            nCount = m_listAltSaves.m_nItemCount;
        } else {
            nIndex = m_listMainSaves.m_nSelectedIndex;
            nCount = m_listMainSaves.m_nItemCount;
        }

        int32_t nMaxIndex = nCount - 2;
        if (nIndex >= nMaxIndex) {
            nIndex = nMaxIndex;
        }

        g_pGameApp->m_pSaveGameManager->DeleteSaveSlot(m_nSelectedSaveId);
        RefreshSaveList(&m_listMainSaves, 0);

        if (m_listAltSaves.m_nFlags & 2) {
            m_listAltSaves.SetSelectedIndex(nIndex, 0);
        } else {
            m_listMainSaves.SetSelectedIndex(nIndex, 0);
        }

        if (m_listMainSaves.m_nItemCount <= 0) {
            m_lblEmptySlot.SetHighlightColor(1.0f, 0.3f, 1.0f, 0, 0, 1);
            CExoResRef resLogo("jadelogo");
            m_imgPreview.SetTexture(&resLogo, 0);
        }
    }
}
