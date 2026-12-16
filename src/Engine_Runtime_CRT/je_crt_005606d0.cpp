// Function: je_crt_005606d0
// Address:  0x005606d0 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:30:16.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005606d0
/*
 * Notes:
 * Subsystem & Purpose: CPanelConversationReply::CPanelConversationReply(CManagerWarriors*) (VA 0x005606d0, 496 bytes, Engine_Runtime_CRT.cpp) constructs the conversation reply selection panel in Jade Empire GUI/dialogue subsystem. It initializes the base CGuiPanel and three child controls (m_listBoxReply, m_labelArrowLeft, m_labelArrowRight), resets dialogue speaker/selection state, loads the layout template "lti_convorep", binds "ListBoxReply", "LabelArrowLeft", and "LabelArrowRight", registers select (0x1a) and cancel (0x0e) callbacks, finalizes layout, focuses the reply listbox, hides both scroll arrows, computes vertical top/bottom margins around the listbox, enables listbox auto-wrap, configures the collapsed panel extent (shifted down to bottom edge with height 0), clears the expanded flag, and sets listbox selection mode to 1.
 * Calling Convention & Registers: MSVC __thiscall constructor (ret 0x4, 1 stack arg void* pParent; this in ecx saved to esi; &m_listBoxReply in edi; &m_labelArrowLeft in ebp; &m_labelArrowRight in ebx; local_frame=0x24 with full C++ EH frame states 0..6 unwinding base panel, child controls, and scoped ExoString temporaries; returns this in eax).
 * Key Struct Layouts & Callees: CPanelConversationReply inherits GuiPanel (0xd4 bytes, GuiExtent m_extent at +0x04..+0x13); m_listBoxReply at +0xd4 (size 0x54c, m_extent +0x04 -> +0xd8..+0xe7, m_nSelectionMode +0xa8 -> +0x17c, m_bAutoWrap bit 9 at +0x514 -> byte bit 0x2 at +0x515); m_labelArrowLeft at +0x620 (size 0x1f0, m_bVisible bit 1 at +0x38); m_labelArrowRight at +0x810 (size 0x1f0); m_nActiveState +0xa00 (1), m_nSelectedIndex +0xa04 (-1), m_oidSpeaker +0xa08 (g_nInvalidObjectId), m_nCurrentEntry +0xa14 (-1), m_nTopMargin +0xa18, m_nBottomMargin +0xa1c, m_nExpandedFlag +0xa24 (0). Key callees: GuiPanel ctor (0x0051d150), GuiListBox ctor (0x005236e0), GuiLabel ctor (0x00513d20), ExoResRef ctor (0x00656c00), LoadLayout (0x0051b970), ExoString ctor/dtor (0x006534b0/0x005a1a50), BindControl (0x0051d3d0), RegisterCallback (0x0051d270), FinishLayout (0x0051d390), SetFocusedControl (0x0051c970), SetCollapsedExtent (0x0055e540).
 * Edge Cases & Invariants: All three child controls are constructed in member-initializer order with EH unwinding states 0..3; scoped ExoString temporaries for BindControl enter/leave EH states 4..6; collapsedExtent preserves panel left and width while setting top = top + height and height = 0.
 * MSVC .NET 2003 Codegen Rationale: Binding const GuiExtent& rBox = m_listBoxReply.m_extent and reading rBox.height in m_nBottomMargin = m_extent.height - rBox.height - m_nTopMargin (while keeping m_extent.height and m_listBoxReply.m_extent.top direct) creates an exact MSVC 7.1 alias barrier between the m_nTopMargin store ([esi+0xa18]) and sub ecx,[esi+0xe4], allowing mov ecx,[esi+0x10] to interleave at L102 and lea edx,[esi+0x4] to schedule at L105 before or BYTE PTR [edi+0x515],2, matching all 132/132 instructions 100% cleanly.
 */

#include "je_common.h"

struct GuiExtent {
    int left;
    int top;
    int width;
    int height;
};

struct ExoResRef {
    uint32_t m_resRef[4];

    ExoResRef(const char* szResRef);
};

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString(const char* szText);
    ~ExoString();
};

struct GuiLabel {
    uint8_t m_pad00[0x04];
    GuiExtent m_extent;
    uint8_t m_pad14[0x24];
    uint32_t m_nFlagsLow : 1;
    uint32_t m_bVisible : 1;
    uint32_t m_nFlagsHigh : 30;
    uint8_t m_pad3c[0x1f0 - 0x3c];

    GuiLabel();
    ~GuiLabel();
    void SetVisible(int bVisible) { m_bVisible = bVisible; }
};

struct GuiListBox {
    uint8_t m_pad00[0x04];
    GuiExtent m_extent;
    uint8_t m_pad14[0x94];
    uint32_t m_nSelectionMode;
    uint8_t m_padac[0x514 - 0xac];
    uint32_t m_nFlagsLow : 9;
    uint32_t m_bAutoWrap : 1;
    uint32_t m_nFlagsHigh : 22;
    uint8_t m_pad518[0x54c - 0x518];

    GuiListBox();
    ~GuiListBox();
    void SetAutoWrap(int bWrap) { m_bAutoWrap = bWrap; }
};

typedef void (*GuiCallbackFn)(void*, void*);

extern void OnConvoReplySelect(void*, void*);
extern void OnConvoReplyCancel(void*, void*);
extern uint32_t g_nInvalidObjectId;

struct GuiPanel {
    GuiExtent m_extent;
    uint8_t m_pad14[0xc0];

    GuiPanel(void* pParent);
    virtual ~GuiPanel();

    void LoadLayout(const ExoResRef& resRef);
    void BindControl(void* pControl, const ExoString& sTag, int bRequired);
    void RegisterCallback(int nEventId, void* pTarget, GuiCallbackFn pfnCallback);
    void FinishLayout();
    void SetFocusedControl(void* pControl, int bFlag);

    const GuiExtent& GetExtent() const { return m_extent; }
};

struct CPanelConversationReply : public GuiPanel {
    GuiListBox m_listBoxReply;
    GuiLabel m_labelArrowLeft;
    GuiLabel m_labelArrowRight;
    uint32_t m_nActiveState;
    int32_t m_nSelectedIndex;
    uint32_t m_oidSpeaker;
    uint32_t m_padA0C;
    uint32_t m_padA10;
    int32_t m_nCurrentEntry;
    int32_t m_nTopMargin;
    int32_t m_nBottomMargin;
    uint32_t m_padA20;
    int32_t m_nExpandedFlag;

    CPanelConversationReply(void* pParent);
    virtual ~CPanelConversationReply();

    void SetCollapsedExtent(const GuiExtent* pExtent);
};

CPanelConversationReply::CPanelConversationReply(void* pParent)
    : GuiPanel(pParent)
    , m_listBoxReply()
    , m_labelArrowLeft()
    , m_labelArrowRight()
{
    m_nActiveState = 1;
    m_oidSpeaker = g_nInvalidObjectId;
    m_nSelectedIndex = -1;
    m_nCurrentEntry = -1;

    {
        ExoResRef resLayout("lti_convorep");
        LoadLayout(resLayout);
    }
    {
        ExoString sTag("ListBoxReply");
        BindControl(&m_listBoxReply, sTag, 1);
    }
    {
        ExoString sTag("LabelArrowLeft");
        BindControl(&m_labelArrowLeft, sTag, 1);
    }
    {
        ExoString sTag("LabelArrowRight");
        BindControl(&m_labelArrowRight, sTag, 1);
    }

    RegisterCallback(0x1a, this, OnConvoReplySelect);
    RegisterCallback(0x0e, this, OnConvoReplyCancel);
    FinishLayout();
    SetFocusedControl(&m_listBoxReply, 0);

    m_labelArrowLeft.SetVisible(0);
    m_labelArrowRight.SetVisible(0);

    const GuiExtent& rBox = m_listBoxReply.m_extent;
    m_nTopMargin = m_listBoxReply.m_extent.top;
    m_nBottomMargin = m_extent.height - rBox.height - m_nTopMargin;
    m_listBoxReply.SetAutoWrap(1);

    GuiExtent collapsedExtent = m_extent;
    collapsedExtent.top += collapsedExtent.height;
    collapsedExtent.height = 0;
    SetCollapsedExtent(&collapsedExtent);

    m_nExpandedFlag = 0;
    m_listBoxReply.m_nSelectionMode = 1;
}
