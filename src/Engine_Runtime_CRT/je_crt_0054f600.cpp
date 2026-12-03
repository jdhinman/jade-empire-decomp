// Function: je_crt_0054f600
// Address:  0x0054f600 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:31.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f600
/*
 * Notes:
 * sub_0054f600 (0x0054f600, 145 bytes, called by UI code at 0x0052b990) is a __thiscall member method (two 32-bit stack arguments, callee-cleaned via ret 0x8) on a UI widget class. It updates an embedded text label sub-object at offset +0x47c and a 1-bit flag in a 32-bit bitfield word at offset +0x10c (bit 1, mask 0x2). When strRef == -1 (0xffffffff), it constructs a 12-byte local string object (ctor 0x006534b0) initialized from a static string literal, passes it by reference to the label text setter (0x00529280), and destroys it (dtor 0x005a1a50) under a standard MSVC /EHsc SEH unwind frame (state transitions -1 -> 0 -> -1, 0xc-byte local slot). Otherwise, it forwards strRef directly to the label strRef setter (0x005292f0). Finally, it assigns the low bit of the second integer argument into bit 1 of the flags word at +0x10c without disturbing other flag bits, which MSVC .NET 2003 lowers to lea edx,[ecx+ecx*1]; xor/and 2/xor interleaved with restoring fs:0x0. Declaring the temporary string as a named local variable is critical so the compiler emits lea eax,[esp+0x4] instead of reusing the constructor return value in eax, matching both instruction count and epilogue register allocation.
 */

#include "je_common.h"

struct CLocString {
    uint32_t m_words[3];
    CLocString(const char* text);
    ~CLocString();
};

struct CTextLabel {
    void SetText(const CLocString& text);
    void SetStrRef(int32_t strRef);
};

class CUIWidget {
public:
    uint8_t m_pad0[0x10c];
    uint32_t m_bit0 : 1;
    uint32_t m_flagBit : 1;
    uint8_t m_pad1[0x36c];
    CTextLabel m_label;

    void sub_0054f600(int32_t strRef, int32_t flag);
};

void CUIWidget::sub_0054f600(int32_t strRef, int32_t flag) {
    if (strRef == -1) {
        CLocString emptyText("");
        m_label.SetText(emptyText);
    } else {
        m_label.SetStrRef(strRef);
    }
    m_flagBit = flag;
}
