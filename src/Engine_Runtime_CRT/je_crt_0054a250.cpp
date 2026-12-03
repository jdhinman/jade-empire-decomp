// Function: je_crt_0054a250
// Address:  0x0054a250 (536 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:59.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054a250
/*
 * Notes:
 * Purpose: Refreshes seven numeric text fields on a character attribute panel (three primary stat readouts such as Body/Mind/Spirit, three derived pool totals computed as (int)((float)(stat + 10) * scale), and a seventh standalone counter such as remaining attribute points).
 * 
 * Struct Layout & Offsets (this in ECX): UI label widgets (each 0x3e0 bytes, using je_crt_00529280 as SetText) reside at +0x0dac (stat 0), +0x118c (derived 0), +0x156c (stat 1), +0x194c (derived 1), +0x1d2c (stat 2), +0x210c (derived 2), and +0x3c08 (points display). Source int32 fields live at +0x3278, +0x34a4, and +0x36d0 (strided by 0x22c bytes each), plus the standalone int32 counter at +0x41c8.
 * 
 * ABI & Codegen Rationale: Standard MSVC .NET 2003 __thiscall member function with /EHsc SEH frame (0x2c local bytes, unwind states 0..6). Each call constructs a 12-byte temporary object via je_crt_00653650(int), passes its returned this pointer as const-ref to je_crt_00529280, and destroys it with je_render_005a1a50. Under /O2, MSVC shares the 12-byte stack slot [esp+0x24] across the first six temporaries and places the seventh at [esp+0x30]. Caching the three base stats before the first three calls and computing all three scaled integers before the second triple matches the register allocation (ebx/ebp/stack) and back-to-back x87 fild/fmul/fnstcw/fldcw/fistp truncation sequences.
 * 
 * Edge Cases & Modding Notes: Truncation toward zero uses x87 control-word rounding bits (or ah, 0x0c), so negative values of (stat + 10) truncate toward zero rather than floor. Modders adjusting derived stat scaling can patch the .rdata float multiplier or the +10 base offset directly in this routine.
 */

#include "je_common.h"

struct TempStr {
    int a;
    int b;
    int c;
    TempStr(int val);
    ~TempStr();
};

struct UiField {
    uint8_t pad[0x3e0];
    void SetText(const TempStr& text);
};

struct CharPanel {
    uint8_t pad0[0xdac];
    UiField m_cur0;
    UiField m_max0;
    UiField m_cur1;
    UiField m_max1;
    UiField m_cur2;
    UiField m_max2;
    uint8_t pad1[0x3278 - 0x24ec];
    int m_stat0;
    uint8_t pad2[0x228];
    int m_stat1;
    uint8_t pad3[0x228];
    int m_stat2;
    uint8_t pad4[0x3c08 - 0x36d4];
    UiField m_pointsField;
    uint8_t pad5[0x41c8 - 0x3fe8];
    int m_points;

    void sub_0054a250();
};

void CharPanel::sub_0054a250() {
    int s0 = m_stat0;
    int s1 = m_stat1;
    int s2 = m_stat2;

    m_cur0.SetText(TempStr(s0));
    m_cur1.SetText(TempStr(s1));
    m_cur2.SetText(TempStr(s2));

    int m0 = (int)((float)(s0 + 10) * 1.5f);
    int m1 = (int)((float)(s1 + 10) * 1.5f);
    int m2 = (int)((float)(s2 + 10) * 1.5f);

    m_max0.SetText(TempStr(m0));
    m_max1.SetText(TempStr(m1));
    m_max2.SetText(TempStr(m2));
    m_pointsField.SetText(TempStr(m_points));
}
