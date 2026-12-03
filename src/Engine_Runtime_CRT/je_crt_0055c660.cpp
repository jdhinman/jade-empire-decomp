// Function: je_crt_0055c660
// Address:  0x0055c660 (623 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:39.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c660
/*
 * Notes:
 * Purpose: Displays a spoken dialogue/subtitle line on a UI subtitle panel (SubtitlePanel::sub_0055c660). It queries the panel virtual check at vtable+0x40 (ShouldDisplay). When enabled, it looks up the speaker object via g_pAppManager->GetObjectArray()->FindObject(nSpeakerId) (je_game_00461950); if the speaker exists and bShowSpeaker is nonzero, it retrieves the speaker first name via virtual vtable+0x48 -> GetString(0) (je_game_00654960) and appends a separator string literal (": ") when non-empty. Next it resolves the dialogue localized string with pLocString->GetString(nGender) and prepends the speaker prefix if the body text is non-empty. It then resolves the listener object by nListenerId, configures the token parser at g_pAppManager+0xbc (m_pObject at +0x50, m_bFlag at +0x0c via je_crt_004734c0, m_nField54=+0x54 set to 1, m_nField58=+0x58 set to 1), runs ParseTokens (je_res_00659d80) on the text, sets the UI text field at this+0x28c (je_crt_00529280), and refreshes layout (je_crt_0055c450). When display is disabled, it clears the text field to an empty string. Finally, regardless of branch, it stores nSpeakerId at this+0x6b0, starts the fade/timer component at this+0x80 with (0.8f, 0.8f, 0.05f, 0.0f, 0.0f, 0.0f), and zeroes this+0x74.
 * 
 * ABI & Codegen Rationale: __thiscall member function with 5 stack args (ret 0x14) and a 0x34-byte local frame under MSVC 2003 /EHsc. The string class is 12 bytes (char* m_sString at +0x00 plus length/capacity fields), giving four 12-byte stack slots (0x0c, 0x18, 0x24, 0x30) plus a 4-byte temporary ObjectId slot at 0x08; the second temporary ObjectId reuses the dead bShowSpeaker parameter slot (+0x18). Using implicit const char* conversion for string literals matches all 8 EH trylevels (0..7) and the exact lea-after-ctor sequence. Routing object array access through inline AppManager::GetObjectArray() with an implicit ObjectId(uint32_t) wrapper passed by const reference reproduces exact register allocation (edx/eax at Call 1, ecx/edx at Call 2) and instruction scheduling around the shrink-wrapped esi save/restore.
 * 
 * Edge Cases: Null speaker objects or bShowSpeaker==0 skip the speaker prefix cleanly; empty speaker or body strings skip concatenation; null pLocString or g_pAppManager is not checked by this function.
 */

#include "je_common.h"

struct GameString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    GameString();
    GameString(const char* szText);
    ~GameString();
    GameString& operator=(const GameString& rhs);
    GameString operator+(const GameString& rhs) const;
};

struct LocString {
    GameString GetString(int32_t nGender);
};

struct GameObject {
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
    virtual LocString* GetFirstName();
};

struct TokenParser {
    uint8_t m_pad00[0x0c];
    uint8_t m_bFlag;
    uint8_t m_pad0d[0x43];
    GameObject* m_pObject;
    uint32_t m_nField54;
    uint32_t m_nField58;

    uint8_t GetFlag();
    void ParseTokens(GameString& sText);
};

struct TextField {
    void SetText(const GameString& sText);
};

struct FadeWidget {
    void StartFade(float a, float b, float c, float d, float e, float f);
};

struct SubtitlePanel {
    uint8_t m_pad04[0x70];
    uint32_t m_nField74;
    uint8_t m_pad78[0x08];
    FadeWidget m_fadeWidget;
    uint8_t m_pad81[0x20b];
    TextField m_textField;
    uint8_t m_pad28d[0x423];
    uint32_t m_nSpeakerId;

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
    virtual int32_t ShouldDisplay();

    void UpdateLayout();
    void sub_0055c660(uint32_t nSpeakerId, LocString* pLocString, uint32_t nListenerId, int32_t nGender, int32_t bShowSpeaker);
};

struct ObjectId {
    uint32_t m_nId;
    ObjectId(uint32_t nId) : m_nId(nId) {}
};
struct ObjectArray {
    GameObject* FindObject(const ObjectId& rId);
};
struct AppManager {
    uint8_t m_pad00[0xa0];
    ObjectArray* m_pObjectArray;
    uint8_t m_padA4[0x18];
    TokenParser* m_pTokenParser;
    ObjectArray* GetObjectArray() { return m_pObjectArray; }
};
extern AppManager* g_pAppManager;

void SubtitlePanel::sub_0055c660(uint32_t nSpeakerId, LocString* pLocString, uint32_t nListenerId, int32_t nGender, int32_t bShowSpeaker) {
    GameString sSpeaker;
    GameString sText;

    if (ShouldDisplay()) {
        GameObject* pSpeaker = g_pAppManager->GetObjectArray()->FindObject(nSpeakerId);
        if (pSpeaker != 0 && bShowSpeaker != 0) {
            sSpeaker = pSpeaker->GetFirstName()->GetString(0);
            if (sSpeaker.m_sString != 0 && sSpeaker.m_sString[0] != 0) {
                sSpeaker = sSpeaker + ": ";
            }
        }
        sText = pLocString->GetString(nGender);
        if (sText.m_sString != 0 && sText.m_sString[0] != 0) {
            sText = sSpeaker + sText;
        }
        GameObject* pListener = g_pAppManager->GetObjectArray()->FindObject(nListenerId);
        TokenParser* pParser = g_pAppManager->m_pTokenParser;
        pParser->m_pObject = pListener;
        pParser->m_bFlag = pParser->GetFlag();
        pParser->m_nField54 = 1;
        pParser->m_nField58 = 1;
        pParser->ParseTokens(sText);
        m_textField.SetText(sText);
        UpdateLayout();
    } else {
        m_textField.SetText("");
    }

    m_nSpeakerId = nSpeakerId;
    m_fadeWidget.StartFade(0.8f, 0.8f, 0.05f, 0.0f, 0.0f, 0.0f);
    m_nField74 = 0;
}
