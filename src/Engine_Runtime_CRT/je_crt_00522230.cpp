// Function: je_crt_00522230
// Address:  0x00522230 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:51:08.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522230
/*
 * Notes:
 * Subsystem & Purpose: BioWare Aurora/Odyssey GUI system (CGuiListBox::ClearItems, VA 0x00522230, 197 bytes). Clears all entries in a CGuiListBox control, resets item/sub-item array counts and auto-scroll/selection state, and resets the embedded CGuiScrollBar range, current value, visible page size, and thumb offset. Calling Convention & Registers: MSVC __thiscall (this in ECX -> saved in EDI, 0 stack args, plain ret, void return). EBX holds zero across the routine (xor ebx, ebx); ESI serves first as the item loop counter i (0..m_aItems.num-1) and afterwards as the embedded &m_ScrollBar pointer (lea esi, [edi+0x238]). Struct Layouts & Offsets: CGuiListBox has m_bBreakOnClear (+0x14, triggers kernel32!DebugBreak when nonzero), m_nDirtyFlag (+0x18), embedded CGuiScrollBar m_ScrollBar (+0x238; vtable slot 1 at +0x4 is SetExtent(const CGuiExtent&), m_Extent at +0x04, m_nMaxValue at +0x98, m_nCurValue at +0x9c, m_nVisibleValue at +0xa0, m_nThumbPosition at +0xa4 -> edi+0x2dc, m_nScrollFlags at +0xb0), two 12-byte CExoArrayList<void*> containers at +0x4ec (m_aItems, num at +0x4f0) and +0x4f8 (m_aSubItems, num at +0x4fc), m_nListFlags (+0x515, bit 7 cleared via &= ~0x80), m_nScrollStep (+0x51a, set to 1), and m_nSelectedIndex (+0x51e, set to -1). Callee at L14 is CGuiListBox::ClearItem(int) (0x00520e80). Edge Cases & Invariants: If m_aItems.num <= 0 the loop is skipped directly to resetting both array counts and flags; SetCurValue(0) clamps against m_nMaxValue (if m_nMaxValue < 0, clamps to m_nMaxValue) before invoking SetExtent; SetVisibleValue(1) only writes m_nVisibleValue when != 1 but unconditionally calls SetExtent(m_Extent). MSVC .NET 2003 Codegen Rationale: Compiled under /O2 /Ob2 /Oi /Oy /GS /EHsc /G7 (evidenced by add esi, 0x1 instead of inc esi). The key 100% match idiom is BioWare's CExoArrayList<T>::SetSize(int n) checking if ((unsigned int)n > array_size) Allocate(n); num = n;. With n == 0, the unsigned comparison folds away while preserving an IR/scheduling boundary that prevents the /G7 list scheduler from hoisting the RMW and BYTE PTR [edi+0x515], 0x7f and lea esi, [edi+0x238] ahead of the two count zero-stores at +0x4f0 and +0x4fc.
 */

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiScrollBar {
public:
    virtual void Method00();
    virtual void SetExtent(const CGuiExtent& rExtent);

    CGuiExtent m_Extent;
    unsigned char m_pad14[0x84];
    int m_nMaxValue;
    int m_nCurValue;
    int m_nVisibleValue;
    int m_nThumbPosition;
    unsigned char m_padA8[0x08];
    unsigned int m_nScrollFlags;

    void SetMaxValue(int nMax, unsigned char bForce = 0) {
        if (bForce || m_nMaxValue != nMax) {
            m_nScrollFlags &= ~0x02;
            m_nMaxValue = nMax;
            SetExtent(m_Extent);
        }
    }

    void SetCurValue(int nVal) {
        if (nVal > m_nMaxValue) {
            nVal = m_nMaxValue;
        }
        m_nCurValue = nVal;
        SetExtent(m_Extent);
    }

    void SetVisibleValue(int nVal) {
        if (m_nVisibleValue != nVal) {
            m_nVisibleValue = nVal;
        }
        SetExtent(m_Extent);
    }
};

template <class T>
struct CExoArrayList {
    T* element;
    int num;
    unsigned int array_size;

    void Allocate(int n);
    void SetSize(int n) {
        if ((unsigned int)n > array_size) {
            Allocate(n);
        }
        num = n;
    }
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x14];
    int m_bBreakOnClear;
    int m_nDirtyFlag;
    unsigned char m_pad1C[0x21c];
    CGuiScrollBar m_ScrollBar;
    unsigned char m_pad2EC[0x200];
    CExoArrayList<void*> m_aItems;
    CExoArrayList<void*> m_aSubItems;
    unsigned char m_pad504[0x11];
    unsigned char m_nListFlags;
    unsigned char m_pad516[0x04];
    short m_nScrollStep;
    unsigned char m_pad51C[0x02];
    short m_nSelectedIndex;

    void ClearItem(int nIndex);
    void ClearItems();
};

void CGuiListBox::ClearItems() {
    if (m_bBreakOnClear) {
        DebugBreak();
    }
    m_nDirtyFlag = 0;

    for (int i = 0; i < m_aItems.num; ++i) {
        ClearItem(i);
    }

    m_aItems.SetSize(0);
    m_aSubItems.SetSize(0);
    m_nListFlags &= ~0x80;
    m_nSelectedIndex = -1;
    m_nScrollStep = 1;

    m_ScrollBar.SetMaxValue(0, 0);
    m_ScrollBar.SetCurValue(0);
    m_ScrollBar.SetVisibleValue(1);
    m_ScrollBar.m_nThumbPosition = 0;
}
