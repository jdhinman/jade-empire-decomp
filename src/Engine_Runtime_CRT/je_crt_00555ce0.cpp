// Function: je_crt_00555ce0
// Address:  0x00555ce0 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:40:44.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555ce0
/*
 * Notes:
 * Updates the GUI manager's bottom help-bar string reference when focus moves among buttons on a character/game menu panel (Engine_Runtime_CRT.cpp / UI_GUI_Menus).
 * 
 * Parameters and Struct Layout (CCharacterMenuPanel::OnButtonFocus, __thiscall, ret 0x8):
 * - this (+0x28): CGuiOwner* m_pGuiOwner (vtable slot 0 returns CGuiManager* with int m_bAltHelpMode at +0x88 and SetHelpTextStrRef(int) at 0x00560520).
 * - Embedded 0x2c4-byte CGuiButton controls at +0x170c, +0x19d4, +0x1c98, +0x1f5c, and +0x2220.
 * - pWidget (void*, [esp+0x4]): newly focused widget pointer.
 * - pUnused (void*, [esp+0x8]): unused event parameter.
 * 
 * Algorithm and Side Effects:
 * - Compares pWidget sequentially against five embedded button members:
 *   - +0x19d4: sets help strref 0x1fc26.
 *   - +0x1f5c: sets help strref 0x1fc27.
 *   - +0x1c98: checks m_pGuiOwner->GetGuiManager()->m_bAltHelpMode; sets 0x15a2a when non-zero, or 0x1fc28 when zero.
 *   - +0x2220: sets help strref 0x1fccf.
 *   - +0x170c: sets help strref 0x1fe6a.
 *   - Fallback (any other widget): sets help strref 0x1fc18.
 * 
 * Compiler Codegen Notes:
 * - Writing separate early-return if blocks for the first four button checks followed by a final if/else for +0x170c causes MSVC 7.1 (/O2) to keep each SetHelpTextStrRef + pop esi; ret 0x8 epilogue inline without tail-merging and to hoist mov ecx, [esi+0x28] across the final conditional branch.
 */

struct CGuiManager {
    unsigned char m_pad00[0x88];
    int m_bAltHelpMode; // +0x88

    void SetHelpTextStrRef(int nStrRef);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager();
};

struct CGuiButton {
    unsigned char m_pad00[0x2c4];
};

struct CCharacterMenuPanel {
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pGuiOwner;        // +0x28
    unsigned char m_pad2C[0x16e0];
    CGuiButton m_btnSlot170C;      // +0x170c
    unsigned char m_pad19D0[0x4];
    CGuiButton m_btnSlot19D4;      // +0x19d4
    CGuiButton m_btnSlot1C98;      // +0x1c98
    CGuiButton m_btnSlot1F5C;      // +0x1f5c
    CGuiButton m_btnSlot2220;      // +0x2220

    void OnButtonFocus(void* pWidget, void* pUnused);
};

void CCharacterMenuPanel::OnButtonFocus(void* pWidget, void* pUnused)
{
    if (pWidget == &m_btnSlot19D4) {
        m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x1fc26);
        return;
    }
    if (pWidget == &m_btnSlot1F5C) {
        m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x1fc27);
        return;
    }
    if (pWidget == &m_btnSlot1C98) {
        if (m_pGuiOwner->GetGuiManager()->m_bAltHelpMode != 0) {
            m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x15a2a);
        } else {
            m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x1fc28);
        }
        return;
    }
    if (pWidget == &m_btnSlot2220) {
        m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x1fccf);
        return;
    }
    if (pWidget == &m_btnSlot170C) {
        m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x1fe6a);
    } else {
        m_pGuiOwner->GetGuiManager()->SetHelpTextStrRef(0x1fc18);
    }
}
