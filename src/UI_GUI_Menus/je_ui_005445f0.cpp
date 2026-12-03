// Function: je_ui_005445f0
// Address:  0x005445f0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:45:08.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005445f0
/*
 * Notes:
 * UI menu select/confirm handler (Jade Empire SE, MSVC 2003). Purpose: validates a menu action code and drives item-slot effects. Inputs: nCode as 2nd stack arg (-1 = execute, 1 = validate-only, else rejected), this (CMenu with target object at +0x2C, item count at +0x5C4, current index word at +0x5F2, slot struct at +0xD4, 1356-byte item array at +0x620, count2 at +0x34BC, mode flag at +0x6778). Flow: (1) clear bit2 of flag byte; reject codes other than -1/1; require mode==1; (2) null target or null GetAt() goes to C path (only for -1): H1(slot,0,1) then Apply(slot,0); (3) valid target: if index != count-1 set bit 0x400 into m_x and return (B); if code==1 stop (validate-only); else H1(slot,nCode,0), H1(items[count2],nCode,0), Apply(&unk,0); invalid code paths return without value. Edge cases: count2 indexes items unchecked (relies on prior range gate); w/count are int/short compare with count-1. Modding hooks: mode flag (force menu enable), used-flag bit 0x400, H1/Apply interception for custom select effects, item stride 1356 for layout edits. Compiler quirks: shift-add lea chain for non-pow2 stride, union byte overlay, shared void epilogue with garbage eax on reject paths.
 */

struct IHelper
{
    virtual void H0();
    virtual void H1();
    virtual void H2();
    virtual void H3();
    virtual int Check();
};

struct CHelper
{
    int m_n;
    int Setup(int x, int y);
};

struct CEntry
{
    int m_v;
    int Use(int x, int y);
};

struct CThis
{
    virtual void T0();
    virtual void T1();
    virtual int Invoke(void* pData, int nFlag);

    char m_cPad0[0x28];
    IHelper* m_pHelper;
    char m_cPad1[0x18];
    int m_nFlags;
    char m_cPad2[0x88];
    CHelper m_sub;
    char m_cPad3[0x4ec];
    int m_nMax;
    char m_cPad4[0x2a];
    short m_wVal;
    char m_cPad5[0x2c];
    CEntry m_table[512];
    char m_cPad6[0x1408];
    int m_nX;
    char m_cPad7[0x1290];
    int m_nIdx;
    char m_cPad8[0x32b8];
    int m_nGate;

    void Run(int a1, int nCode);
};

void CThis::Run(int a1, int nCode)
{
    m_nFlags &= ~0x400;
    if (nCode == -1)
        goto Chk;
    if (nCode != 1)
        goto Tail;
Chk:
    if (m_nGate != 1)
        goto Tail;
    IHelper* pH = m_pHelper;
    if (pH)
    {
        if (pH->Check())
        {
            int w = m_wVal;
            int m = m_nMax;
            m_nFlags &= ~0x400;
            int nF = m_nFlags;
            m -= 1;
            if (w == m)
            {
                if (nCode != -1)
                    goto Tail;
                m_sub.Setup(nCode, 0);
                m_table[m_nIdx * 339].Use(nCode, 0);
                Invoke(&m_nX, 0);
                return;
            }
            nF |= 0x400;
            m_nFlags = nF;
            return;
        }
    }
L56:
    if (nCode != -1)
        goto Tail;
    m_sub.Setup(0, 1);
    Invoke(&m_sub, 0);
Tail:;
}
