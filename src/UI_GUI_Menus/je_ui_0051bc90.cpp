// Function: je_ui_0051bc90
// Address:  0x0051bc90 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:03:13.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bc90
/*
 * Notes:
 * CGuiMenu::InitController (VA 0x0051bc90, 57 bytes) lazily allocates and initializes a 4-byte polymorphic controller object owned by a BioWare Aurora GUI menu panel.
 * 
 * Calling convention and layout: __thiscall on CGuiMenu (this in ECX, zero stack arguments). The menu holds a CGuiPanelController* pointer m_pController at offset +0xc4. CGuiPanelController contains only a vtable pointer (4 bytes, vtable at VA 0x006f6a90) and its constructor increments the global GUI controller instance counter g_nGuiControlInstanceCount (VA 0x0076c654).
 * 
 * Algorithm and side effects:
 * 1. Checks whether m_pController (+0xc4) is already non-null; if so, returns immediately without reallocating.
 * 2. Allocates 4 bytes via operator new (VA 0x006b27aa).
 * 3. If allocation succeeds, initializes the object's vtable pointer, increments g_nGuiControlInstanceCount by 1, and stores the new pointer into m_pController (+0xc4).
 * 4. If allocation returns null, stores null into m_pController (+0xc4) and returns.
 * 
 * Edge cases and codegen: Calling InitController repeatedly is idempotent once m_pController is populated. Under MSVC 7.1 /O2, the trivial constructor of CGuiPanelController is inlined directly into the non-null branch of operator new (emitting mov DWORD PTR [eax], vftable and add DWORD PTR [g_nGuiControlInstanceCount], 1), and the epilogue (mov [esi+0xc4], eax; pop esi; ret) is tail-duplicated across the non-null and null-allocation branches.
 */

extern int g_nGuiControlInstanceCount;

class CGuiPanelController {
public:
    CGuiPanelController() {
        g_nGuiControlInstanceCount++;
    }
    virtual ~CGuiPanelController();
};

class CGuiMenu {
public:
    unsigned char m_pad00[0xc4];
    CGuiPanelController* m_pController;  // +0xc4

    void InitController();
};

void CGuiMenu::InitController() {
    if (m_pController == 0) {
        m_pController = new CGuiPanelController();
    }
}
