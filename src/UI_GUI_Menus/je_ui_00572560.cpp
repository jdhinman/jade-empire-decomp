// Function: je_ui_00572560
// Address:  0x00572560 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:33:10.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00572560
/*
 * Notes:
 * UI menu option validator (144B, frameless __thiscall, 2 stack args, no EBP, non-CRT, TU UI_GUI_Menus.cpp). Semantics: Run(pA, nCode) reads a two-stage status (pA->GetStatus at vtable+0x5c, then pA->m_pHelper->Check at vtable+0x10 when zero) and admits only codes -1 (default-select) and -3 (hover-preview). It clears flag 0x400 in the +0x48 dword (emitted as a narrowed byte-and on +0x49), hoists the dword into a temp, then either arms the +0xef0 sub-object via Setup(status,status) and returns Invoke(&m_sub,0) at vtable+8 when status is zero and code is -1, or compares the signed +0x140e word against (+0x13e0 - 1) and sets 0x400 through the temp on mismatch before returning Invoke(&m_d4,0). Codes outside {-1,-3} and the -3-with-zero-status case share one epilogue returning the status word. Engine role: dialog/menu gate deciding whether an option arms its sub-control or flags stale layout for rebuild; the 0x400 bit means layout-dirty. Rebuild note: +0x48 accessed as byte (+0x49 &= ~4) on entry but as dword temp (load/or/store) on the set path; Invoke first arg is always a this-relative address with second arg 0; Setup args must stay variable-passed (push eax) so const-folding is defeated by helper-first block order.
 */

struct IHelper
{
    virtual void H0();
    virtual void H1();
    virtual void H2();
    virtual void H3();
    virtual int Check();
};

struct IA1
{
    virtual void A00(); virtual void A01(); virtual void A02(); virtual void A03();
    virtual void A04(); virtual void A05(); virtual void A06(); virtual void A07();
    virtual void A08(); virtual void A09(); virtual void A10(); virtual void A11();
    virtual void A12(); virtual void A13(); virtual void A14(); virtual void A15();
    virtual void A16(); virtual void A17(); virtual void A18(); virtual void A19();
    virtual void A20(); virtual void A21(); virtual void A22();
    virtual int GetStatus();
    char m_cPad[0x24];
    IHelper* m_pHelper;
};

struct CSub
{
    int Setup(int x, int y);
};

struct CThis
{
    virtual void T0();
    virtual void T1();
    virtual int Invoke(void* pData, int nFlag);

    char m_cPad0[0x44];
    int m_nFlags;
    char m_cPad1[0x88];
    int m_nD4;
    char m_cPad2[0xe18];
    CSub m_sub;
    char m_cPad3[0x4ef];
    int m_nCount;
    char m_cPad4[0x2a];
    short m_wVal;

    int Run(IA1* pA, int nCode);
};

int CThis::Run(IA1* pA, int nCode)
{
    int nStat = pA->GetStatus();
    if (nStat == 0)
        nStat = pA->m_pHelper->Check();
    if (nCode == -1)
        goto AndBlock;
    if (nCode != -3)
        goto Done;
AndBlock:
    m_nFlags &= ~0x400;
    int nF = m_nFlags;
    if (nStat == 0)
    {
        if (nCode != -1)
            goto Done;
        m_sub.Setup(nStat, nStat);
        return Invoke(&m_sub, 0);
    }
    nStat = m_wVal;
    if (nStat == m_nCount - 1)
    {
        if (nCode != -1)
            goto Done;
        return Invoke(&m_nD4, 0);
    }
    nF |= 0x400;
    m_nFlags = nF;
Done:
    return nStat;
}
