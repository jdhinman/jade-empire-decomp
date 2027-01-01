// Function: je_ui_00586730
// Address:  0x00586730 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:02.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586730
/*
 * Notes:
 * This constructor builds a small GUI panel from a parent pointer. It first runs the 0xd4-byte panel base constructor, installs the derived vtable, and constructs the embedded 0x1f0-byte widget at +0xd4. It then builds a 16-byte CResRef on the stack from the panel's GUI resource name and calls LoadLayout so the widget tree is created from that resource. Finalize runs last and returns this in EAX. CResRef has no destructor, which is why the listing never calls a cleanup helper for the stack temporary even though an SEH frame is present for the widget. The method is thiscall with one stack argument and ret 4. Mods that retarget the panel must change the GUI resource name used to build the CResRef; changing only the widget without reloading the layout leaves the control unbound. If LoadLayout fails, Finalize still runs, matching the original control flow.
 */

extern const char g_szGui586730[];
struct CResRef {
    int m_nData[4];
    CResRef(const char* szName);
};
struct CWidget {
    char m_pad[0x1f0];
    CWidget();
    ~CWidget();
};
struct CUIPanelBase {
    char m_pad[0xd4 - 4];
    CUIPanelBase(int nArg);
    virtual ~CUIPanelBase();
    void LoadLayout(const CResRef& resRef);
    void Finalize();
};
struct Panel586730 : public CUIPanelBase {
    CWidget m_widget;
    Panel586730(int nArg);
};
Panel586730::Panel586730(int nArg)
    : CUIPanelBase(nArg) {
    CResRef r(g_szGui586730);
    LoadLayout(r);
    Finalize();
}
