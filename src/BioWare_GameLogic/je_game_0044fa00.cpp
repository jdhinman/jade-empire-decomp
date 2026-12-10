// Function: je_game_0044fa00
// Address:  0x0044fa00 (871 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:07:39.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044fa00
/*
 * Notes:
 * CNWSDialog::ClearDialog() (0x0044fa00, 871 bytes, __thiscall) tears down an active BioWare Aurora Engine dialog session, stops active voice-over playback, restores HUD/input state, notifies listeners, and frees all dynamically allocated dialog graph arrays.
 * 
 * Struct layout and key fields on CNWSDialog:
 * - +0x04/+0x08: m_nEntryCount / m_pEntries (CDialogEntry[], each with m_pLinks at +0x1c and m_pSubData at +0x7c)
 * - +0x0c/+0x10: m_nReplyCount / m_pReplies (CDialogReply[], each with m_pLinks at +0x14)
 * - +0x14/+0x18: m_nStartCount / m_pStarts (CDialogLink[])
 * - +0x2c: m_oidCurrentSpeaker (INVALID_OBJECT_ID = 0xffffffff when inactive)
 * - +0x34/+0x38: dialog runtime state counters reset to 0
 * - +0x3c: m_bFlag3C (uint8_t flag forwarded to SendDialogEvent)
 * - +0x40/+0x44: m_oidOwner / m_oidListener
 * - +0x48/+0x4c: m_pParticipants (CDialogParticipant[], m_oidParticipant at +0x0c) / m_nParticipantCount
 * - +0x50: m_nField50 (dialog event context flag)
 * - +0x64: m_oidExtraSpeaker
 * 
 * Algorithm and side effects:
 * 1. Resolves m_oidListener via g_pClientExoApp->m_pInternal->GetObjectById(&oidListener); if it is a creature (virtual AsCreature() at vtable +0x7c), stops its voice-over via g_pSoundManager->StopVoiceOver(&creature->m_soundHandle).
 * 2. Calls RemoveSpeakerFromDialog for m_oidListener and m_oidExtraSpeaker.
 * 3. If m_oidCurrentSpeaker == 0xffffffff, removes m_oidOwner; otherwise clears active dialog state (SetDialogActive(1, 0, 1)), resets input delay to 500 ms (0x1f4), clears bit 1 of panel 0x16 flags (+0x10c) and hides it, resets HUD panel 0x17, and removes m_oidCurrentSpeaker.
 * 4. When m_oidCurrentSpeaker != 0xffffffff, dispatches a closing blank SendDialogEvent using stack-constructed CExoString("") and CExoLocString(strRef=-1, count=1) and fires TriggerDialogEndEvent(0x156).
 * 5. Iterates and deletes m_pParticipants, m_pEntries (with inner m_pLinks and m_pSubData arrays), m_pReplies (with inner m_pLinks), and m_pStarts, zeroing all pointers/counts and resetting object IDs to 0xffffffff.
 * 
 * Compiler codegen notes:
 * Caching g_pClientExoApp->m_pInternal in a local pointer before GetObjectById(&oidListener) matches MSVC 7.1's exact ecx/edx register allocation, while the scoped CExoString/CExoLocString block matches the 0x28-byte SEH frame and destructor ordering.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szText);
    ~CExoStringLocal();
};

class CExoLocStringLocal {
public:
    CExoStringLocal m_sText;
    int m_nStrRef;
    int m_nCount;

    CExoLocStringLocal() : m_sText(), m_nStrRef(-1), m_nCount(1) {}
};

class CSoundHandle {
public:
    int m_nData;
};

class CCreatureObject {
public:
    int m_nPad00[70];
    CSoundHandle m_soundHandle;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CCreatureObject* AsCreature();
};

class CSoundManager {
public:
    void StopVoiceOver(CSoundHandle* pHandle);
};

extern CSoundManager* g_pSoundManager;

class CGuiPanelDialog {
public:
    int m_nPad00[67];
    uint32_t m_nFlags10C;

    void HidePanel(int bImmediate);
    void ResetHud(int a, int b, int c, int d, int e, int f, int g);
};

class CGuiPanelManager {
public:
    CGuiPanelDialog* GetPanel(int nPanelId);
};

class CInputManager {
public:
    void ResetInputDelay(int nMillis);
};

class CClientExoAppInternal {
public:
    CGameObject* GetObjectById(uint32_t* pOid);
    void SetDialogActive(int a, int b, int c);
    void TriggerDialogEndEvent(int nEventId);
};

class CClientExoApp {
public:
    int m_nPad00[40];
    CClientExoAppInternal* m_pInternal;
    int m_nPadA4;
    CInputManager* m_pInputManager;
    int m_nPadAC[2];
    CGuiPanelManager* m_pPanelManager;
};

extern CClientExoApp* g_pClientExoApp;

class CDialogLink {
public:
    int m_nPad00[6];
    ~CDialogLink();
};

class CDialogParticipant {
public:
    int m_nPad00[3];
    uint32_t m_oidParticipant;
    ~CDialogParticipant();
};

class CDialogEntry {
public:
    int m_nPad00[7];
    CDialogLink* m_pLinks;
    int m_nPad20[23];
    int* m_pSubData;
    int m_nPad80;
    ~CDialogEntry();
};

class CDialogReply {
public:
    int m_nPad00[5];
    CDialogLink* m_pLinks;
    int m_nPad18[5];
    ~CDialogReply();
};

class CNWSDialog {
public:
    int m_nPad00;
    uint32_t m_nEntryCount;
    CDialogEntry* m_pEntries;
    uint32_t m_nReplyCount;
    CDialogReply* m_pReplies;
    uint32_t m_nStartCount;
    CDialogLink* m_pStarts;
    int m_nPad1C[4];
    uint32_t m_oidCurrentSpeaker;
    int m_nPad30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint8_t m_bFlag3C;
    uint8_t m_nPad3D[3];
    uint32_t m_oidOwner;
    uint32_t m_oidListener;
    CDialogParticipant* m_pParticipants;
    uint32_t m_nParticipantCount;
    uint32_t m_nField50;
    int m_nPad54[4];
    uint32_t m_oidExtraSpeaker;

    void RemoveSpeakerFromDialog(uint32_t oidSpeaker);
    void SendDialogEvent(
        uint32_t oidOwner1,
        CExoLocStringLocal* pText,
        uint32_t oidOwner2,
        uint8_t bFlag,
        CExoStringLocal* pSound,
        int nParam6,
        uint32_t nField50,
        int* pOutParam,
        int nParam9,
        int nParam10,
        int nParam11);

    void ClearDialog();
};

void CNWSDialog::ClearDialog() {
    uint32_t oidListener = m_oidListener;
    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    CGameObject* pObj = pInternal->GetObjectById(&oidListener);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        g_pSoundManager->StopVoiceOver(&pObj->AsCreature()->m_soundHandle);
    }

    RemoveSpeakerFromDialog(m_oidListener);
    RemoveSpeakerFromDialog(m_oidExtraSpeaker);

    if (m_oidCurrentSpeaker == 0xffffffff) {
        RemoveSpeakerFromDialog(m_oidOwner);
    } else {
        g_pClientExoApp->m_pInternal->SetDialogActive(1, 0, 1);
        g_pClientExoApp->m_pInputManager->ResetInputDelay(0x1f4);

        if (g_pClientExoApp->m_pPanelManager->GetPanel(0x16) != 0) {
            CGuiPanelDialog* pPanel16 = g_pClientExoApp->m_pPanelManager->GetPanel(0x16);
            pPanel16->m_nFlags10C &= ~2u;
            pPanel16->HidePanel(0);
        }

        if (g_pClientExoApp->m_pPanelManager->GetPanel(0x17) != 0) {
            g_pClientExoApp->m_pPanelManager->GetPanel(0x17)->ResetHud(0, 0, 0, -1, -1, 0, 0);
        }

        RemoveSpeakerFromDialog(m_oidCurrentSpeaker);
    }

    if (m_oidCurrentSpeaker != 0xffffffff) {
        {
            int nOutParam;
            CExoStringLocal sEmpty("");
            CExoLocStringLocal sBlank;
            SendDialogEvent(
                m_oidOwner,
                &sBlank,
                m_oidOwner,
                m_bFlag3C,
                &sEmpty,
                0,
                m_nField50,
                &nOutParam,
                1,
                1,
                0);
        }
        g_pClientExoApp->m_pInternal->TriggerDialogEndEvent(0x156);
    }

    if (m_pParticipants != 0) {
        for (uint32_t i = 0; i < m_nParticipantCount; ++i) {
            RemoveSpeakerFromDialog(m_pParticipants[i].m_oidParticipant);
        }
        delete[] m_pParticipants;
        m_pParticipants = 0;
        m_nParticipantCount = 0;
    }

    if (m_pEntries != 0) {
        for (uint32_t i = 0; i < m_nEntryCount; ++i) {
            delete[] m_pEntries[i].m_pLinks;
            delete[] m_pEntries[i].m_pSubData;
        }
        delete[] m_pEntries;
        m_pEntries = 0;
        m_nEntryCount = 0;
    }

    if (m_pReplies != 0) {
        for (uint32_t i = 0; i < m_nReplyCount; ++i) {
            delete[] m_pReplies[i].m_pLinks;
        }
        delete[] m_pReplies;
        m_pReplies = 0;
        m_nReplyCount = 0;
    }

    if (m_pStarts != 0) {
        delete[] m_pStarts;
        m_pStarts = 0;
        m_nStartCount = 0;
    }

    m_nField34 = 0;
    m_nField38 = 0;
    m_oidListener = 0xffffffff;
    m_oidOwner = 0xffffffff;
    m_bFlag3C = 0;
}
