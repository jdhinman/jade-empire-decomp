// Function: je_crt_0054db10
// Address:  0x0054db10 (2906 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:48:53.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054db10
/*
 * Notes:
 * Handles left/decrement input on the Video Options panel (CGuiVideoOptionsPanel::OnOptionDecrement in Engine_Runtime_CRT.cpp, called from the UI event handler at 0x0054E670).
 * 
 * Parameters & Key Struct Layout (this in ECX, ret 0x8):
 * - pEvent (CGuiEvent*): UI event whose GetControl() (+0x10) returns the active CGuiListBox (selected row index at +0x51E).
 * - nDirection (int): must equal -1 (decrement) for this handler to act.
 * - Key panel fields: m_nWidescreenAllowed (+0xD8), m_OptionList (+0xDC), m_nAdapterIndex (+0x1D74, indexing 0x5F4-byte CDisplayAdapter entries at 0x0076EA34), m_nWidth (+0x1D78), m_nHeight (+0x1D7C), m_nColorDepthIdx (+0x1D80, bit depth = (idx+1)*16), m_nRefreshRate (+0x1D84), m_bVSync (+0x1D8B), m_bWidescreen (+0x1D8C), m_nAntiAliasing (+0x1D90), and boolean toggles at +0x1D94/+0x1D95/+0x1D96.
 * 
 * Algorithm & Side Effects:
 * Resolves the selected option row tag via 0x00521BD0 and maps it to option index 0..7 via 0x0054D4A0, then dispatches through an 8-entry jump table (0x0054DEC0):
 * - Case 0 (Aspect Ratio): toggles m_bWidescreen (if m_nWidescreenAllowed != 0), updates label StrRef 0x1FC9E/0x1FC9F, sets bFromAspectToggle=1, and falls through to Case 1.
 * - Case 1 (Resolution): steps through adapter display modes wrapping at m_nModeCount until matching bit depth, refresh rate, and aspect ratio against 1.3343333f (4:3 + epsilon), updates m_nWidth/m_nHeight, formats "%u x %u" into a 32-byte buffer, and updates control 1 via 12-byte CExoString.
 * - Case 2 (Refresh Rate): steps backward through display modes matching bit depth and resolution, updating control 2 via SetRefreshRateControlText (0x0054D380).
 * - Case 4 (Anti-Aliasing): decrements m_nAntiAliasing wrapping to m_nMaxAntiAliasing-1 and updates control 4 via SetAntiAliasingControlText (0x0054D2B0).
 * - Cases 3, 5, 6, 7: toggle boolean flags and update labels via ToggleVideoBoolOption (0x0054D470).
 * 
 * Compiler Notes:
 * Defining ToggleVideoBoolOption, SetRefreshRateControlText, and SetAntiAliasingControlText as static __declspec(noinline) in the same TU reproduces MSVC 7.1's custom register ABIs (ESI for pControl in text helpers; ECX/EDX with shared tail-merge across cases 3/5/6/7), 12-byte CExoString + 32-byte char buffer yields the exact 0x38 frame with /GS cookie and fs:[0] SEH, and explicit nDepth local reproduces the [esp+0x14] bit-depth spill.
 */

#include <stdio.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    long m_nAllocTag;

    CExoString(const char* pszText);
    ~CExoString();
};

class CGuiLabel {
public:
    void SetText(const CExoString* pText);
    void SetTextByStrRef(unsigned long nStrRef);
};

class CGuiControl {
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
    virtual const char* GetTag(); // +0x48

    unsigned char m_pad04[0x288];
    CGuiLabel m_Label; // +0x28C
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x51E];
    short m_nSelectedIndex; // +0x51E
};

class CGuiEvent {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual CGuiListBox* GetControl(); // +0x10
};

class CGuiOptionList {
public:
    CGuiControl* GetItem(int nIndex);
};

struct CDisplayMode {
    unsigned char m_pad00[0x10];
    unsigned int m_nWidth;          // +0x10
    unsigned int m_nHeight;         // +0x14
    unsigned int m_nField18;        // +0x18
    unsigned int m_nBitDepth;       // +0x1C
    unsigned int m_nIndex;          // +0x20
    unsigned int m_nRefreshRate;    // +0x24
    unsigned char m_pad28[0x14];
    unsigned int m_nMaxAntiAliasing;// +0x3C
};

class CDisplayAdapter {
public:
    unsigned char m_pad00[0x28];
    unsigned int m_nModeCount;      // +0x28
    unsigned char m_pad2C[0x5F4 - 0x2C];

    CDisplayMode* FindMode(unsigned int nWidth, unsigned int nHeight, unsigned int nBitDepth, unsigned int nRefreshRate);
    CDisplayMode* GetMode(unsigned int nIndex);
};

extern CDisplayAdapter* g_pDisplayAdapters;

static __declspec(noinline) void ToggleVideoBoolOption(CGuiControl* pControl, bool* pbOption)
{
    *pbOption = !(*pbOption);
    if (pControl != NULL)
    {
        pControl->m_Label.SetTextByStrRef(*pbOption ? 0x93 : 0x94);
    }
}

static __declspec(noinline) void SetRefreshRateControlText(CGuiControl* pControl, unsigned int nRefreshRate)
{
    if (pControl != NULL)
    {
        char szBuf[32];
        sprintf(szBuf, "%u Hz", nRefreshRate);
        CExoString sText(szBuf);
        pControl->m_Label.SetText(&sText);
    }
}

static __declspec(noinline) void SetAntiAliasingControlText(CGuiControl* pControl, unsigned int nLevel)
{
    if (pControl != NULL)
    {
        char szBuf[32];
        sprintf(szBuf, "%ux", nLevel);
        CExoString sText(szBuf);
        pControl->m_Label.SetText(&sText);
    }
}

class CGuiVideoOptionsPanel {
public:
    unsigned char m_pad00[0xD8];
    int m_nWidescreenAllowed;       // +0xD8
    CGuiOptionList m_OptionList;    // +0xDC
    unsigned char m_padE0[0x1D74 - 0xE0];
    int m_nAdapterIndex;            // +0x1D74
    unsigned int m_nWidth;          // +0x1D78
    unsigned int m_nHeight;         // +0x1D7C
    unsigned int m_nColorDepthIdx;  // +0x1D80
    unsigned int m_nRefreshRate;    // +0x1D84
    unsigned char m_pad1D88[3];
    bool m_bVSync;                  // +0x1D8B
    bool m_bWidescreen;             // +0x1D8C
    unsigned char m_pad1D8D[3];
    unsigned int m_nAntiAliasing;   // +0x1D90
    bool m_bFrameBufferEffects;     // +0x1D94
    bool m_bSoftShadows;            // +0x1D95
    bool m_bHighQualityShaders;     // +0x1D96

    int GetOptionIndex(const char* pszTag);
    CGuiControl* GetOptionControl(int nOptionIndex);
    void OnOptionDecrement(CGuiEvent* pEvent, int nDirection);
};

void CGuiVideoOptionsPanel::OnOptionDecrement(CGuiEvent* pEvent, int nDirection)
{
    CGuiListBox* pListBox = pEvent->GetControl();
    if (pListBox == NULL)
    {
        return;
    }

    short nSelected = pListBox->m_nSelectedIndex;
    if (nSelected < 0 || nDirection != -1)
    {
        return;
    }

    CGuiControl* pItem = m_OptionList.GetItem((int)nSelected);
    int nOptionIndex = GetOptionIndex(pItem->GetTag());
    CDisplayAdapter* pAdapter = &g_pDisplayAdapters[m_nAdapterIndex];

    int bFromAspectToggle = 0;
    switch (nOptionIndex)
    {
    case 0:
    {
        if (m_nWidescreenAllowed == 0)
        {
            break;
        }
        m_bWidescreen = !m_bWidescreen;
        CGuiControl* pCtrl = GetOptionControl(0);
        pCtrl->m_Label.SetTextByStrRef(m_bWidescreen ? 0x1FC9F : 0x1FC9E);
        bFromAspectToggle = 1;
        // fall through
    }

    case 1:
    {
        CDisplayMode* pOrigMode = pAdapter->FindMode(
            m_nWidth, m_nHeight, (m_nColorDepthIdx + 1) * 16, m_nRefreshRate);
        unsigned int nModeIdx = pOrigMode->m_nIndex;
        unsigned int nTries = 0;
        CDisplayMode* pMode;
        float fAspect;
        do
        {
            if (bFromAspectToggle)
            {
                if (nTries != 0)
                {
                    if (m_bWidescreen)
                    {
                        nModeIdx += 1;
                    }
                    else
                    {
                        nModeIdx -= 1;
                    }
                }
            }
            else
            {
                nModeIdx -= 1;
            }

            if (nModeIdx >= pAdapter->m_nModeCount)
            {
                nModeIdx = pAdapter->m_nModeCount - 1;
            }

            pMode = pAdapter->GetMode(nModeIdx);
            unsigned int nW = pMode->m_nWidth;
            unsigned int nH = pMode->m_nHeight;
            fAspect = (float)nW / (float)nH;
            nTries += 1;
            if (nTries > pAdapter->m_nModeCount)
            {
                pMode = pOrigMode;
                break;
            }
            unsigned int nDepth = pMode->m_nBitDepth;
            if (nDepth != (m_nColorDepthIdx + 1) * 16)
                continue;
            if (pMode->m_nRefreshRate != m_nRefreshRate)
                continue;
            if (fAspect <= 1.3343333f && m_bWidescreen)
                continue;
            if (fAspect > 1.3343333f && !m_bWidescreen)
                continue;
            break;
        } while (1);

        unsigned int nW = pMode->m_nWidth;
        m_nWidth = nW;
        unsigned int nH = pMode->m_nHeight;
        m_nHeight = nH;
        char szBuf[32];
        sprintf(szBuf, "%u x %u", nW, nH);
        CExoString sRes(szBuf);
        CGuiControl* pCtrl = GetOptionControl(1);
        pCtrl->m_Label.SetText(&sRes);
        break;
    }

    case 2:
    {
        CDisplayMode* pOrigMode = pAdapter->FindMode(
            m_nWidth, m_nHeight, (m_nColorDepthIdx + 1) * 16, m_nRefreshRate);
        unsigned int nModeIdx = pOrigMode->m_nIndex;
        unsigned int nTries = 0;
        CDisplayMode* pMode;
        do
        {
            nModeIdx -= 1;
            if (nModeIdx >= pAdapter->m_nModeCount)
            {
                nModeIdx = pAdapter->m_nModeCount - 1;
            }

            pMode = pAdapter->GetMode(nModeIdx);
            nTries += 1;
            if (nTries > pAdapter->m_nModeCount)
            {
                pMode = pOrigMode;
                break;
            }
        } while (pMode->m_nBitDepth != (m_nColorDepthIdx + 1) * 16 ||
                 pMode->m_nWidth != m_nWidth ||
                 pMode->m_nHeight != m_nHeight);

        m_nRefreshRate = pMode->m_nRefreshRate;
        SetRefreshRateControlText(GetOptionControl(2), m_nRefreshRate);
        break;
    }

    case 3:
        ToggleVideoBoolOption(GetOptionControl(3), &m_bVSync);
        break;

    case 4:
    {
        CDisplayMode* pMode = pAdapter->FindMode(
            m_nWidth, m_nHeight, (m_nColorDepthIdx + 1) * 16, m_nRefreshRate);
        if (pMode != NULL)
        {
            m_nAntiAliasing = (m_nAntiAliasing == 0) ? (pMode->m_nMaxAntiAliasing - 1) : (m_nAntiAliasing - 1);
            SetAntiAliasingControlText(GetOptionControl(4), m_nAntiAliasing);
        }
        break;
    }

    case 5:
        ToggleVideoBoolOption(GetOptionControl(5), &m_bFrameBufferEffects);
        break;

    case 6:
        ToggleVideoBoolOption(GetOptionControl(6), &m_bSoftShadows);
        break;

    case 7:
        ToggleVideoBoolOption(GetOptionControl(7), &m_bHighQualityShaders);
        break;
    }
}
