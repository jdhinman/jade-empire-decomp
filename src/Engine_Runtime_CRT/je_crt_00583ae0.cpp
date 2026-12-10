// Function: je_crt_00583ae0
// Address:  0x00583ae0 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:24:19.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583ae0
/*
 * Notes:
 * CGuiLevelUpPanel::OpenForCreature (0x00583AE0, 293 bytes, Engine_Runtime_CRT.cpp) plays the panel-open UI sound, scans the main player's combat styles for two special style-preview unlock conditions, and binds the panel to the target creature's preview state.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiLevelUpPanel*, ecx -> ebp): level-up/style-upgrade UI panel.
 *   - +0x3FF0 m_pTargetCreature (CNWSCreature*): creature currently being inspected.
 *   - +0x3FF8 m_pPlayerPreview (CStylePreviewState*): main player's preview state from vtable +0x78.
 *   - +0x3FFC m_pTargetPreview (CStylePreviewState*): target creature's preview state from vtable +0x78 (EnablePreviewOption at 0x004E1C40).
 * - pCreature (CNWSCreature*, [esp+4]): target creature passed to the panel (+0x464 m_aStyles CStyleInfoArray with debug-asserting operator[] against "../commoninclude\\exobase.h" line 0x72B).
 * - SStyleInfo: +0x00 m_nStyleId (int32_t, valid when bit 31 is clear), +0x78 m_nNameStrRef (int32_t).
 * - Globals: g_pAudioManager (0x0076C928 -> PlayGuiSound(0x2B) at 0x0065E030), g_pAppManager (0x0076C924 -> +0xA0 CServerExoApp::GetMainPlayer at 0x00424700), g_pExoBase (0x0076C588).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes two local flags (bHasStyleA, bHasStyleB) to 0 and plays UI sound 0x2B.
 * 2. Fetches the main player creature; if non-null, loops over m_aStyles checking valid entries for (m_nStyleId == 0x1D && m_nNameStrRef == 0x1FAA4) and (m_nStyleId == 0x31 && m_nNameStrRef == 0x1FAB8).
 * 3. If pCreature is non-null, stores m_pTargetCreature, queries both pCreature->GetPreviewState() and player->GetPreviewState(), and enables preview option 0x16F and/or 0x171 on m_pTargetPreview accordingly.
 * 
 * Codegen Details:
 * - MSVC 7.1 spills both boolean flags into an 8-byte stack frame, shrink-wraps ebx for the style count inside the player loop, and compiles SStyleInfo::IsValid() into shr edx, 31; not edx; test dl, 1.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, int32_t nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SStyleInfo {
    int32_t m_nStyleId;
    unsigned char m_pad04[0x74];
    int32_t m_nNameStrRef;

    int32_t IsValid() const {
        return (~((uint32_t)m_nStyleId >> 31)) & 1;
    }
};

class CStyleInfoArray {
public:
    int32_t m_nLength;
    int32_t m_nCapacity;
    SStyleInfo** m_pElements;

    SStyleInfo*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CStylePreviewState {
public:
    void EnablePreviewOption(int32_t nOptionId, int32_t bEnable);
};

class CNWSCreature {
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
    virtual CStylePreviewState* GetPreviewState();

    unsigned char m_pad04[0x460];
    CStyleInfoArray m_aStyles;
};

class CServerExoApp {
public:
    CNWSCreature* GetMainPlayer();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

class CAudioEngine {
public:
    void PlayGuiSound(int32_t nSoundId);
};

class CAudioManagerHolder {
public:
    CAudioEngine* m_pAudioEngine;
};

extern CAppManager* g_pAppManager;
extern CAudioManagerHolder* g_pAudioManager;

class CGuiLevelUpPanel {
public:
    unsigned char m_pad00[0x3FF0];
    CNWSCreature* m_pTargetCreature;
    unsigned char m_pad3FF4[0x04];
    CStylePreviewState* m_pPlayerPreview;
    CStylePreviewState* m_pTargetPreview;

    void OpenForCreature(CNWSCreature* pCreature);
};

void CGuiLevelUpPanel::OpenForCreature(CNWSCreature* pCreature) {
    int32_t bHasStyleA = 0;
    int32_t bHasStyleB = 0;

    g_pAudioManager->m_pAudioEngine->PlayGuiSound(0x2B);

    CNWSCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetMainPlayer();
    if (pPlayer) {
        int32_t nCount = pPlayer->m_aStyles.m_nLength;
        for (int32_t i = 0; i < nCount; i++) {
            SStyleInfo* pStyle = pPlayer->m_aStyles[i];
            if (pStyle->IsValid()) {
                if (pStyle->m_nStyleId == 0x1D && pStyle->m_nNameStrRef == 0x1FAA4) {
                    bHasStyleA = 1;
                }
                if (pStyle->m_nStyleId == 0x31 && pStyle->m_nNameStrRef == 0x1FAB8) {
                    bHasStyleB = 1;
                }
            }
        }
    }

    if (pCreature) {
        m_pTargetCreature = pCreature;
        m_pTargetPreview = pCreature->GetPreviewState();
        m_pPlayerPreview = g_pAppManager->m_pServerExoApp->GetMainPlayer()->GetPreviewState();

        if (bHasStyleA) {
            m_pTargetPreview->EnablePreviewOption(0x16F, 1);
        }
        if (bHasStyleB) {
            m_pTargetPreview->EnablePreviewOption(0x171, 1);
        }
    }
}
