// Function: je_crt_004735d0
// Address:  0x004735d0 (3563 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:00:50.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004735d0
/*
 * Notes:
 * CWarTlkTable::ProcessToken (.\cwartlktable.cpp) resolves a parsed StringTokens 2DA token descriptor (STlkToken) into its replacement text written to CExoString* pOutStr during dialogue and UI string expansion.
 * 
 * Parameters & Key Offsets:
 * - this (CWarTlkTable*): m_nGender (byte +0x0c) selects gendered StrRef variants and is temporarily cleared to 0 during gamepad button lookups; m_nColorSuppressed (+0x20), m_nNoColorFlag (+0x54), and m_nCustomColorFlag (+0x58) govern inline color tag emission; m_pTargetObject (+0x50) caches the active player object fetched via g_pClientExoApp->m_pObjectManager (+0xa0)->GetPlayerObject().
 * - STlkToken*: m_nActionCode (+0x10) dispatches a 44-entry jump table (0..43); m_nStrRef[4] (+0x14) stores per-gender/base StrRefs; m_nDefaultStrRef (+0x24) is the fallback when no speaker/player object is available.
 * - Global options & input: g_pExoBase->m_pOptions (+0x10)->m_nInputMode (+0x4c) determines gamepad (1) versus keyboard/mouse prompt formatting, querying CInputManager at g_pClientExoApp + 0x604.
 * 
 * Algorithm & Modding Hooks:
 * - Cases 0, 1, 18 fetch plain or gender-indexed StrRefs via FetchInternal.
 * - Cases 2..14 resolve speaker/protagonist name tokens via virtual getters (+0x28/+0x18 -> +0x48 -> CTlkString::GetString(0)), preserving m_nGender and falling back to m_nDefaultStrRef if null.
 * - Cases 19..22 emit inline RGB color tags (<c\x01\xfe\x01>, <c\xfe\x01\x01>, <c\x01\x01\xfe>, </c>) unless suppressed by m_nNoColorFlag or m_nCustomColorFlag.
 * - Cases 23..43 expand control prompt tokens into localized gamepad button StrRefs or bound keyboard key strings copied through a 32-byte stack buffer (triggering /GS).
 * - Out-of-range action codes log an assertion via g_pExoBase->m_pDebug (+0x08). Modders editing StringTokens.2da can map new tokens to any of these 44 action codes, or hook ProcessToken to inject custom dynamic dialogue tokens.
 */

#include <string.h>

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString& operator=(const char* sz);
    char* CStr();
};

struct SStrRef {
    CExoString m_sText;
    int m_nSoundLength;
};

struct CTlkString {
    int m_pad0[3];
    int m_nStrRef;
    int m_nExtra;
    CExoString GetString(unsigned char bGender);
};

struct CWarCreatureInfo {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual CTlkString* GetDisplayName(); // +0x48
};

struct CWarObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual CWarCreatureInfo* GetCreatureStats(); // +0x18
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual CWarCreatureInfo* GetSpeakerStats(); // +0x28
};

struct CExoDebug {
    void AssertLog(int nLine, const char* szFile, const char* szMsg);
};

struct CExoOptions {
    int m_pad0[19]; // 0x00..0x4b
    int m_nInputMode; // 0x4c
};

struct CExoBase {
    int m_pad0[2];
    CExoDebug* m_pDebug; // 0x08
    int m_pad1;
    CExoOptions* m_pOptions; // 0x10
};

struct CWarObjectManager {
    CWarObject* GetPlayerObject();
};

struct CInputManager {
    const char* GetGamepadButtonName(int nAction);
    unsigned long GetButtonStrRef(const char* szName);
    void GetKeyName(int nAction, int bPrimary, char* szOutBuf);
};

struct CClientExoApp {
    int m_pad0[40]; // 0x00..0x9f
    CWarObjectManager* m_pObjectManager; // 0xa0
    int m_pad1[344]; // 0xa4..0x603
    CInputManager m_InputManager; // 0x604
};

extern CExoBase* g_pExoBase;
extern CClientExoApp* g_pClientExoApp;

struct STlkToken {
    int m_pad0[4]; // 0x00..0x0f
    unsigned long m_nActionCode; // 0x10
    unsigned long m_nStrRef[4]; // 0x14..0x23
    unsigned long m_nDefaultStrRef; // 0x24
};

struct CWarTlkTable {
    int m_pad0[3]; // 0x00..0x0b
    unsigned char m_nGender; // 0x0c
    unsigned char m_pad1[3]; // 0x0d..0x0f
    int m_pad2[4]; // 0x10..0x1f
    int m_nColorSuppressed; // 0x20
    int m_pad3[11]; // 0x24..0x4f
    CWarObject* m_pTargetObject; // 0x50
    int m_nNoColorFlag; // 0x54
    int m_nCustomColorFlag; // 0x58

    void FetchInternal(unsigned long nStrRef, SStrRef& refOut, int bProcessTokens, int bForce);
    void ProcessToken(STlkToken* pToken, CExoString* pOutStr);
};

#define HANDLE_KEY_TOKEN(gpBtn, kbAct) \
    if (nInputMode == 1) { \
        unsigned long nStrRef = pInput->GetButtonStrRef(pInput->GetGamepadButtonName(gpBtn)); \
        m_nGender = 0; \
        FetchInternal(nStrRef, sKeyRef, 1, 1); \
        strcpy(szKeyName, sKeyRef.m_sText.CStr()); \
    } else { \
        g_pClientExoApp->m_InputManager.GetKeyName(kbAct, 1, szKeyName); \
    } \
    strcpy(pOutStr->CStr(), szKeyName); \
    break;

#define HANDLE_KB_ONLY_TOKEN(kbAct) \
    g_pClientExoApp->m_InputManager.GetKeyName(kbAct, 1, szKeyName); \
    strcpy(pOutStr->CStr(), szKeyName); \
    break;

void CWarTlkTable::ProcessToken(STlkToken* pToken, CExoString* pOutStr) {
    SStrRef sStrRef;
    CExoOptions* pOpts = g_pExoBase->m_pOptions;
    int nInputMode = pOpts->m_nInputMode;
    CInputManager* pInput = &g_pClientExoApp->m_InputManager;
    SStrRef sKeyRef;
    char szKeyName[32];

    m_pTargetObject = g_pClientExoApp->m_pObjectManager->GetPlayerObject();

    switch (pToken->m_nActionCode) {
    case 0:
        FetchInternal(pToken->m_nStrRef[0], sStrRef, 0, 1);
        *pOutStr = sStrRef.m_sText;
        break;
    case 1:
        FetchInternal(pToken->m_nStrRef[m_nGender], sStrRef, 0, 1);
        *pOutStr = sStrRef.m_sText;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        if (!m_pTargetObject) {
            FetchInternal(pToken->m_nDefaultStrRef, sStrRef, 0, 1);
            *pOutStr = sStrRef.m_sText;
        } else {
            if (m_pTargetObject->GetSpeakerStats()) {
                unsigned char nOldGender = m_nGender;
                switch (pToken->m_nActionCode) {
                case 2:
                    *pOutStr = m_pTargetObject->GetSpeakerStats()->GetDisplayName()->GetString(0);
                    break;
                case 3:
                    *pOutStr = m_pTargetObject->GetCreatureStats()->GetDisplayName()->GetString(0);
                    break;
                case 4:
                    *pOutStr = m_pTargetObject->GetCreatureStats()->GetDisplayName()->GetString(0);
                    break;
                case 13:
                case 14:
                    FetchInternal(pToken->m_nStrRef[0], sStrRef, 0, 1);
                    *pOutStr = sStrRef.m_sText;
                    break;
                }
                m_nGender = nOldGender;
            } else {
                FetchInternal(pToken->m_nDefaultStrRef, sStrRef, 0, 1);
                *pOutStr = sStrRef.m_sText;
            }
        }
        break;
    case 23: HANDLE_KEY_TOKEN(0x0a, 0x04)
    case 24: HANDLE_KEY_TOKEN(0x0b, 0x05)
    case 25: HANDLE_KEY_TOKEN(0x0f, 0x09)
    case 27: HANDLE_KEY_TOKEN(0x0e, 0x08)
    case 26: HANDLE_KEY_TOKEN(0x0c, 0x06)
    case 28: HANDLE_KEY_TOKEN(0x04, 0x0d)
    case 29: HANDLE_KEY_TOKEN(0x05, 0x0c)
    case 30: HANDLE_KB_ONLY_TOKEN(0x11)
    case 31: HANDLE_KB_ONLY_TOKEN(0x12)
    case 32: HANDLE_KB_ONLY_TOKEN(0x13)
    case 33: HANDLE_KB_ONLY_TOKEN(0x14)
    case 34: HANDLE_KB_ONLY_TOKEN(0x00)
    case 35: HANDLE_KB_ONLY_TOKEN(0x01)
    case 36: HANDLE_KB_ONLY_TOKEN(0x02)
    case 37: HANDLE_KB_ONLY_TOKEN(0x03)
    case 38: HANDLE_KEY_TOKEN(0x12, 0x0e)
    case 39: HANDLE_KEY_TOKEN(0x11, 0x0b)
    case 40: HANDLE_KEY_TOKEN(0x0d, 0x07)
    case 41: HANDLE_KEY_TOKEN(0x13, 0x23)
    case 42: HANDLE_KEY_TOKEN(0x10, 0x0a)
    case 43: HANDLE_KEY_TOKEN(0x11, 0x0b)
    case 18:
        FetchInternal(pToken->m_nStrRef[0], sStrRef, 0, 1);
        *pOutStr = sStrRef.m_sText;
        break;
    case 19:
        m_nColorSuppressed = m_nCustomColorFlag;
        if (!m_nColorSuppressed && !m_nNoColorFlag) {
            *pOutStr = "<c\x01\xfe\x01>";
        } else {
            *pOutStr = "";
        }
        break;
    case 20:
        m_nColorSuppressed = m_nCustomColorFlag;
        if (!m_nColorSuppressed && !m_nNoColorFlag) {
            *pOutStr = "<c\xfe\x01\x01>";
        } else {
            *pOutStr = "";
        }
        break;
    case 21:
        if (m_nNoColorFlag) {
            *pOutStr = "";
        } else {
            *pOutStr = "<c\x01\x01\xfe>";
        }
        break;
    case 22:
        if (!m_nColorSuppressed && !m_nNoColorFlag) {
            *pOutStr = "</c>";
        } else {
            *pOutStr = "";
        }
        m_nColorSuppressed = 0;
        break;
    case 15:
    case 16:
    case 17:
        break;
    default:
        g_pExoBase->m_pDebug->AssertLog(0x243, ".\\cwartlktable.cpp", "Unknown action code in StringTokens 2DA file");
        break;
    }
}
