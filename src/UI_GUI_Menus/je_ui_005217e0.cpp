// Function: je_ui_005217e0
// Address:  0x005217e0 (517 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:49:48.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005217e0
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall method (VA 0x005217E0, 517 bytes, 145 instructions, 0 stack args, ret) that updates the child viewport extent and embedded scroll bar thumb position for a paginated GUI scroll menu. Key struct offsets on GuiScrollMenu (ECX/ESI): embedded GuiScrollBar subobject at +0x238 (vtable at +0x00 with SetExtent at slot +0x04, GuiRect extent at +0x04, flags at +0x38 / +0x270, max scroll value at +0x98 / +0x2D0, current scroll value at +0x9C / +0x2D4), cached last scroll position at +0x2DC, viewport width/height at +0x4E8/+0x4EC, child control array (count +0x4F0, capacity +0x4F4, data ptr +0x4F8), page height at +0x508, total content height at +0x50C, float scroll scale at +0x510, menu flags at +0x514, uint8_t border padding at +0x518, and int16_t current page index (1-based) at +0x51A. Execution flow: asserts m_aChildren.m_nNum <= 1 (line 0x1030 via global assert logger [g_pAssertSystem+0x8]), sets menu flag 0x10 and scroll bar flag 0x2, constructs a 16-byte local GuiRect (x=padding, y=0, w=width-2*padding, h=contentHeight), and calls GetMaxPage() (je_crt_0051e7c0). If m_nCurPage == maxPage, aligns the child to the bottom (y = height - contentHeight - padding) and clamps/sets the scroll bar to m_nMax; if m_nCurPage == 1, leaves y at 0 and sets scroll bar to 0; otherwise computes y = padding - (int)((m_nPageHeight * (m_nCurPage - 1)) / m_fScale), computes ratio = (maxPage > 1) ? (float)(m_nCurPage - 1) / (float)(maxPage - 1) : 0.0f, sets scroll position to (int)((contentHeight - m_nPageHeight) * ratio), and finally bounds-checks m_aChildren[0] (assert line 0x72B via je_res_006531f0 when count <= 0) before invoking child->SetExtent(&rect). ABI/codegen notes: compiled with MSVC .NET 2003 /O2 /G7 (Pentium 4 tuning), which emits inline x87 truncation sequences (fnstcw/or ah,0xc/fldcw/fistp/fldcw) and lea/add -1 instead of dec; caching &m_scrollBar in a local pointer used for sb->m_nFlags |= 0x2 together with local int32_t padding/contentH aligns EDI/EBP/EBX allocation and prevents hoisting m_nWidth above the flag update. Edge cases: scroll bar SetPos clamps values to [0, m_nMax] while m_nLastScrollPos stores the unclamped target, and maxPage <= 1 guards against division by zero by forcing ratio to 0.0f.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szMenuFile[];
extern const char g_szMenuExpr[];
extern const char g_szArrayFile[];

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    GuiRect() {}
    GuiRect(int32_t ax, int32_t ay, int32_t aw, int32_t ah) : x(ax), y(ay), w(aw), h(ah) {}
};

struct GuiControl {
    virtual void vfn_00();
    virtual void SetExtent(GuiRect *rect);
};

struct GuiScrollBar {
    virtual void vfn_00();
    virtual void SetExtent(GuiRect *rect);

    GuiRect m_extent;
    uint8_t pad14[0x24];
    uint32_t m_nFlags;
    uint8_t pad3c[0x5c];
    int32_t m_nMax;
    int32_t m_nCur;

    void SetPos(int32_t pos) {
        if (pos < 0) {
            pos = 0;
        } else if (pos > m_nMax) {
            pos = m_nMax;
        }
        m_nCur = pos;
        SetExtent(&m_extent);
    }
};

struct GuiControlArray {
    int32_t m_nNum;
    int32_t m_nAlloc;
    GuiControl **m_pData;

    GuiControl *operator[](int32_t idx) {
        if (idx >= m_nNum) {
            g_pAssertSystem->logger->Report(0x72b, g_szArrayFile, 0);
        }
        return m_pData[idx];
    }
};

struct GuiScrollMenu {
    uint8_t pad000[0x238];
    GuiScrollBar m_scrollBar;
    uint32_t pad2d8;
    int32_t m_nLastScrollPos;
    uint8_t pad2e0[0x208];
    int32_t m_nWidth;
    int32_t m_nHeight;
    GuiControlArray m_aChildren;
    uint8_t pad4fc[0x0c];
    int32_t m_nPageHeight;
    int32_t m_nContentHeight;
    float m_fScale;
    uint32_t m_nMenuFlags;
    uint8_t m_nPadding;
    uint8_t pad519;
    int16_t m_nCurPage;

    int32_t GetMaxPage();
    void sub_005217e0();
};

void GuiScrollMenu::sub_005217e0() {
    if (m_aChildren.m_nNum > 1) {
        g_pAssertSystem->logger->Report(0x1030, g_szMenuFile, g_szMenuExpr);
    }
    m_nMenuFlags |= 0x10;
    GuiScrollBar *sb = &m_scrollBar;
    sb->m_nFlags |= 0x2;

    int32_t padding = m_nPadding;
    int32_t contentH = m_nContentHeight;
    GuiRect rect;
    rect.x = padding;
    rect.y = 0;
    rect.w = m_nWidth - padding * 2;
    rect.h = contentH;

    int32_t maxPage = GetMaxPage();
    if (m_nCurPage == maxPage) {
        rect.y = m_nHeight - contentH - padding;
        sb->SetPos(m_scrollBar.m_nMax);
        m_nLastScrollPos = m_scrollBar.m_nMax;
    } else {
        int32_t offsetY = padding - (int32_t)((float)(m_nPageHeight * (m_nCurPage - 1)) / m_fScale);
        if (m_nCurPage == 1) {
            sb->SetPos(0);
            m_nLastScrollPos = 0;
        } else {
            float ratio = (maxPage > 1) ? ((float)(m_nCurPage - 1) / (float)(maxPage - 1)) : 0.0f;
            rect.y = offsetY;
            int32_t pos = (int32_t)((float)(contentH - m_nPageHeight) * ratio);
            sb->SetPos(pos);
            m_nLastScrollPos = pos;
        }
    }
    m_aChildren[0]->SetExtent(&rect);
}
