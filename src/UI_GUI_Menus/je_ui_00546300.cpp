// Function: je_ui_00546300
// Address:  0x00546300 (796 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:59:35.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546300
/*
 * Notes:
 * Subsystem: UI / GUI Menus (cpanelcontroldisplay.cpp — CPanelControlDisplay::OnControlEvent).
 * Role: Handles list/control activation callbacks on the Controls Configuration panel (`lti_cont_cfg`), transitioning the key-rebinding state machine (`m_nBindMode` at +0x6038) when the player confirms or cancels a binding entry.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CPanelControlDisplay*`, passed in ECX): holds `m_pFocusedControl` (+0x2c), `m_listAction` (`ListBoxAction`, +0xd4, size 0x54c), `m_listBound` (`ListBoxBound`, +0x620, size 0x54c, with `short m_nSelectedIndex` at panel offset +0xb3e), three 0x2c4-byte action buttons `m_btnRemapA/B/C` (+0x1aec, +0x1db0, +0x2074), `m_lblStatus` (+0x2d3c), `m_bCanBind` (+0x6028), and `m_nBindMode` (+0x6038). Each embedded control stores focus/highlight/disabled bitflags in a 32-bit bitfield DWORD at subobject offset +0x38 (bits 2..5: `0x04` focusable, `0x08` disabled, `0x10` highlight, `0x20` active).
 * - `pControl` (stack arg 1, unused) and `nEvent` (stack arg 2): only `nEvent == 1` triggers transitions.
 * 
 * Algorithm & Side Effects:
 * 1. Early-exits if `m_pFocusedControl` points to any of the three remap buttons (`+0x1aec`, `+0x1db0`, `+0x2074`).
 * 2. Reads the signed 16-bit selected row index at `+0xb3e`, remapping indices `>= 6` by adding 4 to skip reserved action slots, then early-exits unless `nEvent == 1`.
 * 3. If `m_nBindMode == 7` (waiting/confirming state), switches back to `1`, disables interactivity and focus on both list boxes, clears focus and applies highlight+disabled bitflags to the three remap buttons, fetches TLK StrRef `0x1fe59` (130649) into a local `CTlkString`, and updates `m_lblStatus` via `SetText`.
 * 4. Else if `m_nBindMode == 1` and `m_bCanBind != 0`:
 *    - Actions `0..3` enter mode `7`, set status StrRef `0x1fe81`, reset the prompt flash timer (`0x5436a0`), re-enable both list boxes as active, and reset the three remap buttons to disabled without focus/highlight.
 *    - Actions `4`, `5`, or `10..18` set status StrRef `0x1fc49`, perform the same control-state restoration, and refresh the display via `UpdateControlDisplay` (`0x5436c0`).
 *    - All other action indices reset the flash timer and clear `m_nBindMode` to `0`.
 * 
 * Compiler Codegen Notes:
 * The 16-byte `CTlkString` (inheriting 12-byte `CExoString` with a 4-byte char tail) activates `/GS` cookie protection (`sub esp, 0x20`), preventing epilogue duplication across the early-return paths. Using a named `CExoString sText(sPrompt.CStr())` local emits `lea eax, [esp+0x10]` and aligns register coloring across the bitfield RMW sequences.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    ~CExoString();
    const char* CStr() const;
};

struct CTlkString : public CExoString
{
    char m_cSoundResRef[4];
};

struct CTlkTable
{
    int m_pad00[3];
    unsigned char m_bUseGender;
    unsigned char m_pad0d[3];

    void FetchRaw(unsigned int nStrRef, CExoString* pOut, int bA, int bB);
    void FetchString(unsigned int nStrRef, CExoString& sOut, int bA, int bB)
    {
        m_bUseGender = 0;
        FetchRaw(nStrRef, &sOut, bA, bB);
    }
};

struct CAppGlobals
{
    int m_pad00[4];
    CTlkTable* m_pTlkTable;
};

extern CAppGlobals* g_pAppGlobals;

struct CGuiControl
{
    int m_pad00[14];
    struct
    {
        unsigned int m_bBit0 : 1;
        unsigned int m_bBit1 : 1;
        unsigned int m_bFocusable : 1;
        unsigned int m_bDisabled : 1;
        unsigned int m_bHighlight : 1;
        unsigned int m_bActive : 1;
        unsigned int m_bRest : 26;
    } m_flags;
    int m_pad3c[162];

    void ClearFocusable()
    {
        m_flags.m_bFocusable = 0;
    }

    void ClearHighlight()
    {
        m_flags.m_bHighlight = 0;
    }

    void SetHighlightMode()
    {
        m_flags.m_bHighlight = 1;
        m_flags.m_bActive = 0;
        m_flags.m_bFocusable = 0;
    }

    void SetDisabledMode()
    {
        m_flags.m_bDisabled = 1;
        m_flags.m_bFocusable = 0;
    }
};

struct CGuiListControl
{
    int m_pad00[14];
    struct
    {
        unsigned int m_bBit0 : 1;
        unsigned int m_bBit1 : 1;
        unsigned int m_bFocusable : 1;
        unsigned int m_bDisabled : 1;
        unsigned int m_bHighlight : 1;
        unsigned int m_bActive : 1;
        unsigned int m_bRest : 26;
    } m_flags;
    int m_pad3c[312];
    short m_nPad51c;
    short m_nSelectedIndex;
    int m_pad520[11];

    void SetInteractive(int bInteractive);

    void ClearFocusable()
    {
        m_flags.m_bFocusable = 0;
    }

    void SetActiveMode()
    {
        m_flags.m_bFocusable = 1;
        m_flags.m_bDisabled = 0;
        m_flags.m_bHighlight = 0;
        m_flags.m_bActive = 0;
    }
};

struct CGuiLabel
{
    int m_pad00[177];

    void SetText(const CExoString& sText);
    void SetStrRef(unsigned int nStrRef);
};

class CPanelControlDisplay
{
public:
    int m_pad00[11];
    void* m_pFocusedControl;
    int m_pad30[41];
    CGuiListControl m_listAction;
    CGuiListControl m_listBound;
    int m_padb6c[992];
    CGuiControl m_btnRemapA;
    CGuiControl m_btnRemapB;
    CGuiControl m_btnRemapC;
    int m_pad2338[641];
    CGuiLabel m_lblStatus;
    int m_pad3000[3082];
    int m_bCanBind;
    int m_pad602c[3];
    int m_nBindMode;

    void ResetFlashTimer();
    void UpdateControlDisplay();
    void OnControlEvent(void* pControl, int nEvent);
};

void CPanelControlDisplay::OnControlEvent(void* pControl, int nEvent)
{
    if (m_pFocusedControl == &m_btnRemapA ||
        m_pFocusedControl == &m_btnRemapB ||
        m_pFocusedControl == &m_btnRemapC)
    {
        return;
    }

    int nAction = m_listBound.m_nSelectedIndex;
    if (nAction >= 6)
    {
        nAction += 4;
    }

    if (nEvent != 1)
    {
        return;
    }

    if (m_nBindMode == 7)
    {
        m_nBindMode = 1;
        m_listAction.SetInteractive(0);
        m_listAction.ClearFocusable();
        m_listBound.SetInteractive(0);
        m_listBound.ClearFocusable();

        m_btnRemapA.ClearFocusable();
        m_btnRemapB.ClearFocusable();
        m_btnRemapC.ClearFocusable();

        m_btnRemapA.SetHighlightMode();
        m_btnRemapA.SetDisabledMode();
        m_btnRemapB.SetHighlightMode();
        m_btnRemapB.SetDisabledMode();
        m_btnRemapC.SetHighlightMode();
        m_btnRemapC.SetDisabledMode();

        CTlkString sPrompt;
        g_pAppGlobals->m_pTlkTable->FetchString(0x1fe59, sPrompt, 0, 1);
        CExoString sText(sPrompt.CStr());
        m_lblStatus.SetText(sText);
    }
    else if (m_nBindMode == 1)
    {
        if (m_bCanBind != 0)
        {
            if (nAction >= 0 && nAction <= 3)
            {
                m_nBindMode = 7;
                m_lblStatus.SetStrRef(0x1fe81);
                ResetFlashTimer();

                m_listAction.SetInteractive(1);
                m_listAction.SetActiveMode();
                m_listBound.SetInteractive(1);
                m_listBound.SetActiveMode();

                m_btnRemapA.ClearFocusable();
                m_btnRemapA.ClearHighlight();
                m_btnRemapA.SetDisabledMode();

                m_btnRemapB.ClearFocusable();
                m_btnRemapB.ClearHighlight();
                m_btnRemapB.SetDisabledMode();

                m_btnRemapC.ClearFocusable();
                m_btnRemapC.ClearHighlight();
                m_btnRemapC.SetDisabledMode();
            }
            else if (nAction == 4 || nAction == 5 || (nAction >= 10 && nAction <= 18))
            {
                m_lblStatus.SetStrRef(0x1fc49);
                ResetFlashTimer();

                m_listAction.SetInteractive(1);
                m_listAction.SetActiveMode();
                m_listBound.SetInteractive(1);
                m_listBound.SetActiveMode();

                m_btnRemapA.ClearFocusable();
                m_btnRemapA.ClearHighlight();
                m_btnRemapA.SetDisabledMode();

                m_btnRemapB.ClearFocusable();
                m_btnRemapB.ClearHighlight();
                m_btnRemapB.SetDisabledMode();

                m_btnRemapC.ClearFocusable();
                m_btnRemapC.ClearHighlight();
                m_btnRemapC.SetDisabledMode();

                UpdateControlDisplay();
            }
            else
            {
                ResetFlashTimer();
                m_nBindMode = 0;
            }
        }
    }
}
