// Function: je_crt_004f0b80
// Address:  0x004f0b80 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:21:12.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f0b80
/*
 * Notes:
 * CSWSCreature::AddExperience awards experience points to a creature with unsigned 32-bit saturation, updates pending HUD/display experience counters, logs a formatted feedback message, and refreshes level-up eligibility.
 * 
 * Parameters & Key Offsets:
 * - this (ECX / ESI): CSWSCreature* instance.
 *   - +0x808: unsigned int m_nExperience (total accumulated XP, saturates at 0xffffffff).
 *   - +0x11e0: int m_nRecentExperience (pending XP accumulator; negative sentinel means uninitialized).
 *   - +0x11e8: int m_nDisplayExperience (display XP accumulator; negative sentinel means uninitialized).
 * - nExperience ([esp+4]): unsigned int XP amount to add.
 * - bShowFeedback ([esp+8]): int flag/channel forwarded to CFeedbackManager::AddMessage.
 * - g_pAppManager->m_pFeedbackManager (+0xc8): feedback manager accessed via GetFeedbackManager().
 * 
 * Behavior & Side Effects:
 * 1. Saturating unsigned addition: if m_nExperience >= 0xffffffff - nExperience, clamps m_nExperience to 0xffffffff; otherwise adds nExperience.
 * 2. If nExperience != 0, initializes or adds nExperience to both m_nRecentExperience and m_nDisplayExperience (replacing negative sentinel values rather than adding to them), then calls NotifyExperienceGain(0x50, 1, -1, 2.0f).
 * 3. Formats "Add Experience %d" into a local CExoString via variadic __cdecl CExoString::Format, posts it to GetFeedbackManager()->AddMessage(bShowFeedback, sMessage, "", "", ""), and invokes UpdateLevelUpState().
 * 
 * Compiler Codegen Notes:
 * - Four 12-byte CExoString slots (sMessage plus three "" temporaries) form the 0x30-byte local frame with /EHsc unwind states 0..3.
 * - Calling g_pAppManager->GetFeedbackManager()->AddMessage(...) evaluates mov eax, g_pAppManager; mov ecx, [eax+0xc8] right after the three CExoString("") temporaries and before pushing AddMessage's arguments.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString();
    CExoString(const char* sSource);
    ~CExoString();

    void Format(const char* sFormat, ...);
};

class CFeedbackManager {
public:
    void AddMessage(int bShowFeedback, const CExoString& sMessage, const CExoString& sArg1, const CExoString& sArg2, const CExoString& sArg3);
};

class CAppManager {
public:
    unsigned char m_pad00[0xc8];
    CFeedbackManager* m_pFeedbackManager;

    CFeedbackManager* GetFeedbackManager() {
        return m_pFeedbackManager;
    }
};

extern CAppManager* g_pAppManager;

class CSWSCreature {
public:
    unsigned char m_pad00[0x808];
    unsigned int m_nExperience;
    unsigned char m_pad80C[0x9d4];
    int m_nRecentExperience;
    int m_nPad11E4;
    int m_nDisplayExperience;

    void NotifyExperienceGain(int nEventType, int nParam1, int nParam2, float fDuration);
    void UpdateLevelUpState();

    void AddExperience(unsigned int nExperience, int bShowFeedback);
};

void CSWSCreature::AddExperience(unsigned int nExperience, int bShowFeedback) {
    if (m_nExperience >= 0xffffffff - nExperience) {
        m_nExperience = 0xffffffff;
    } else {
        m_nExperience += nExperience;
    }

    if (nExperience != 0) {
        if (m_nRecentExperience < 0) {
            m_nRecentExperience = nExperience;
        } else {
            m_nRecentExperience += nExperience;
        }

        if (m_nDisplayExperience < 0) {
            m_nDisplayExperience = nExperience;
        } else {
            m_nDisplayExperience += nExperience;
        }

        NotifyExperienceGain(0x50, 1, -1, 2.0f);
    }

    CExoString sMessage;
    sMessage.Format("Add Experience %d", nExperience);

    g_pAppManager->GetFeedbackManager()->AddMessage(bShowFeedback, sMessage, "", "", "");
    UpdateLevelUpState();
}
