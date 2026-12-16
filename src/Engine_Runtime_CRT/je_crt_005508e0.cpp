// Function: je_crt_005508e0
// Address:  0x005508e0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:45:14.175Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005508e0
/*
 * Notes:
 * CPanelIntroSequence::StartIntroNoticeStage() (Engine_Runtime_CRT.cpp, VA 0x005508e0, 102 bytes, 30 instructions) is an intro/splash sequence stage handler invoked by CPanelIntroSequence::AdvanceStage() (0x00550f30). Calling convention: __thiscall with CPanelIntroSequence* this in ECX (saved to ESI), zero stack arguments, void return, and a 0x10-byte local stack frame holding a 16-byte CResRef temporary. Behavior and layout: First checks the global feature flag g_bShowIntroNotice; if zero, it immediately calls AdvanceStage() (0x00550f30) to skip this stage and returns. Otherwise, it constructs CResRef("black") via je_res_00656c00 and assigns it to the embedded CGuiTextureSlot at m_pBackground (+0x60) + 0x58 via je_crt_00526b70(res, 0). Next, it shows the child widget m_pNoticeWidget (+0xd8) by setting visibility bit 0x2 in CGuiControl::m_nFlags (+0x38) and hides the embedded CGuiControl subobject m_subControl at this+0xdc (whose m_nFlags sits at 0xdc + 0x38 = 0x114) by clearing bit 0x2. It then sets localized dialog.tlk StrRef 0x1ca60 (117344) on m_pNoticeWidget via virtual slot 29 (vtable +0x74) and invokes InitializeListWidget() (0x00550870) to bind the callback and default scroll/fade parameters. Edge cases & modding: Modders can skip this splash notice by zeroing g_bShowIntroNotice or customize the displayed text by overriding TLK entry 117344. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Backing CResRef with int m_nData[4] avoids triggering a /GS stack security cookie on a char[16] buffer, keeping sub esp, 0x10 exact. Crucially, modeling this+0x114 as an embedded CGuiControl m_subControl at +0xdc and mutating bit 0x2 via the inline CGuiControl::SetVisible(int) method preserves the exact alias barrier between `and DWORD PTR [esi+0x114], 0xfffffffd` and the subsequent reload `mov ecx, DWORD PTR [esi+0xd8]`, preventing MSVC 7.1's scheduler from hoisting the reload ahead of the flag clear.
 */

extern int g_bShowIntroNotice;

class CResRef {
public:
    int m_nData[4];
    CResRef(const char* szName);
};

class CGuiTextureSlot {
public:
    void SetTexture(const CResRef& res, int nFlag);
};

class CGuiOverlay {
public:
    int m_nPad00[22];
    CGuiTextureSlot m_texSlot;
};

class CGuiControl {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void SetTextStrRef(int nStrRef);

    int m_nPad04[13];
    unsigned int m_nFlags;

    inline void SetVisible(int bVisible) {
        if (bVisible) {
            m_nFlags |= 2u;
        } else {
            m_nFlags &= ~2u;
        }
    }
};

class CPanelIntroSequence {
public:
    int m_nPad00[24];
    CGuiOverlay* m_pBackground;
    int m_nPad64[29];
    CGuiControl* m_pNoticeWidget;
    CGuiControl m_subControl;

    void AdvanceStage();
    void InitializeListWidget();
    void StartIntroNoticeStage();
};

void CPanelIntroSequence::StartIntroNoticeStage() {
    if (g_bShowIntroNotice == 0) {
        AdvanceStage();
        return;
    }
    CResRef resBlack("black");
    m_pBackground->m_texSlot.SetTexture(resBlack, 0);
    m_pNoticeWidget->SetVisible(1);
    m_subControl.SetVisible(0);
    m_pNoticeWidget->SetTextStrRef(0x1ca60);
    InitializeListWidget();
}
