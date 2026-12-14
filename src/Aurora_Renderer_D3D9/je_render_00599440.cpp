// Function: je_render_00599440
// Address:  0x00599440 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:35.529Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599440
/*
 * Notes:
 * When virtual +0x34 is false, copy table[arg] into the int at +0x4C. The table pointer is at +0x34. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CSelf {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual unsigned char Locked();
};
struct CHost : CSelf {
    char m_pad[0x30];
    int* m_pTable;
    char m_gap[0x14];
    int m_nValue;
    void Set(int n);
};
void CHost::Set(int n)
{
    if (!Locked())
        m_nValue = m_pTable[n];
}
