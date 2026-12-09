// Function: je_crt_0056c180
// Address:  0x0056c180 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:13:28.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056c180
/*
 * Notes:
 * Exact clean-room match for je_crt_0056c180.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString(const char* szText);
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CHintResult {
public:
    void SetHint(int32_t nStrRef);
    void SetHint(const CExoString& sText);
};

class IHintProvider {
public:
    virtual CHintResult* GetHintWidget() = 0;
};

class CGuiControl {
public:
    uint8_t m_pad00[0x10];
};

class CGuiHelpPanel {
public:
    uint8_t m_pad00[0x28];
    IHintProvider* m_pHintProvider;
    uint8_t m_pad2C[0xa8];
    CGuiControl m_ctrlD4;
    uint8_t m_padE4[0x2b4];
    CGuiControl m_ctrl398;

    void OnControlFocus(CGuiControl* pSender, int32_t nEvent);
};

void CGuiHelpPanel::OnControlFocus(CGuiControl* pSender, int32_t nEvent) {
    if (pSender == &m_ctrlD4) {
        m_pHintProvider->GetHintWidget()->SetHint(0x1fc14);
    } else if (pSender == &m_ctrl398) {
        m_pHintProvider->GetHintWidget()->SetHint(0x1fc15);
    } else {
        CExoString sEmpty("");
        m_pHintProvider->GetHintWidget()->SetHint(sEmpty);
    }
}
