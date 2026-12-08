// Function: je_ui_00523bd0
// Address:  0x00523bd0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:43:42.355Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00523bd0
/*
 * Notes:
 * CGuiListBox::SetPadding(unsigned char nPadding) - UI layout guard for the list-box control. Fields: +0x4e8 m_nWidth (int), +0x4ec m_nHeight (int), +0x514 m_nFlags (dword bitfield; bit 2 = 4 marks padding dirty), +0x518 m_nPadding (unsigned char). Invariants: padding must not exceed half the control width or half the height; if it does, the code raises an internal diagnostic through the exception object at g_pApp+0x8 with source file .\\cguicontrol.cpp and line 3538, message 'CGuiListBox::SetPadding - uh, where is the control going to go exactly?'. Edge cases: the check uses the OLD padding value (loaded before the store), both divisions are signed (negative sizes compare as negative), and the comparisons short-circuit left-to-right (width first). On success it sets flag bit 2, writes the new padding and calls the layout refresh. Useful for modding: hooking +0x518 changes padding clamping; the flags bit at +0x514 gates relayout in the refresh routine.
 */

struct CException
{
    void Throw(int nLine, const char* szFile, const char* szMsg);
};

struct CApp
{
    char pad_00[8];
    CException* m_pException;
};

extern CApp* g_pApp;

struct CGuiListBox
{
    char pad_0000[0x4e8];
    int m_nWidth;
    int m_nHeight;
    char pad_04f0[0x514 - 0x4f0];
    int m_nFlags;
    unsigned char m_nPadding;
    void Refresh();
    void SetPadding(unsigned char nPadding);
};

void CGuiListBox::SetPadding(unsigned char nPadding)
{
    if (m_nPadding > m_nWidth / 2 || m_nPadding > m_nHeight / 2)
    {
        g_pApp->m_pException->Throw(3538, ".\\cguicontrol.cpp",
            "CGuiListBox::SetPadding - uh, where is the control going to go exactly?");
        return;
    }
    m_nFlags |= 4;
    m_nPadding = nPadding;
    Refresh();
}
