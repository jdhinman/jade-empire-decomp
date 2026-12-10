// Function: je_crt_00518a40
// Address:  0x00518a40 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:22:36.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518a40
/*
 * Notes:
 * CGuiColorPair::SetElementColor propagates a 3-float RGB color aggregate passed by value (12 bytes) and an integer slot index to up to two child GUI elements stored at offsets +0x28 and +0x2c. For each non-null child pointer (m_pElementA and m_pElementB), it invokes the child's SetColor method with nSlot, a by-value copy of SColor3, and two trailing integer flags both set to 1; null child pointers are skipped cleanly. Because SColor3 is a 12-byte plain-old-data aggregate without a user-defined copy constructor, MSVC 7.1 loads the three 32-bit components into callee-saved integer registers (ebp, ebx, edi) at entry, tests each child pointer directly in ecx before preparing arguments, and copies the aggregate onto the outbound argument frame via sub esp, 0xc and dword stores relative to esp without reloading ecx.
 */

struct SColor3 {
    float m_fR;
    float m_fG;
    float m_fB;
};

struct CGuiElementA {
    void SetColor(int nSlot, SColor3 cColor, int bFlagA, int bFlagB);
};

struct CGuiElementB {
    void SetColor(int nSlot, SColor3 cColor, int bFlagA, int bFlagB);
};

struct CGuiColorPair {
    unsigned int m_pad00[10];
    CGuiElementA* m_pElementA;
    CGuiElementB* m_pElementB;

    void SetElementColor(int nSlot, SColor3 cColor);
};

void CGuiColorPair::SetElementColor(int nSlot, SColor3 cColor) {
    if (m_pElementA != 0) {
        m_pElementA->SetColor(nSlot, cColor, 1, 1);
    }
    if (m_pElementB != 0) {
        m_pElementB->SetColor(nSlot, cColor, 1, 1);
    }
}
