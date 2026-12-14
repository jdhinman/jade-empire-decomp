// Function: je_ui_0043f620
// Address:  0x0043f620 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:54:06.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f620
/*
 * Notes:
 * CGuiWidget::DispatchAction (0x0043F620, UI_GUI_Menus.cpp) is a thin __thiscall forwarding wrapper in the UI/menu subsystem that delegates a 5-argument call to an owned delegate object stored at offset +0x10.
 * 
 * Layout & Parameters:
 * - ECX: CGuiWidget* this. Offset +0x10 holds m_pDelegate (CGuiDelegate*).
 * - Stack arguments (20 bytes total, callee-cleaned via ret 0x14):
 *   1. [esp+0x04]: CGuiHandle hTarget — a 4-byte value-type wrapper struct with an inlined copy constructor that performs a self-copy guard (if (this != &other) m_nId = other.m_nId).
 *   2. [esp+0x08]..[esp+0x14]: four 32-bit scalar parameters forwarded verbatim in right-to-left stack order to the delegate target at 0x00445A10.
 * 
 * Behavior & Side Effects:
 * - Unconditionally dereferences m_pDelegate at [ecx+0x10] and invokes its target method (0x00445A10), which looks up an entry in a 188-byte-stride table indexed by the forwarded parameter.
 * - Has no local state or conditional branches of its own beyond the inlined copy-constructor self-check.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 /O2, pushing the 4-byte by-value CGuiHandle reserves 4 stack bytes via 'push ecx', sets eax = esp and edx = &hTarget ([esp+0x18]), executes the inlined 'cmp eax, edx; je' guard, and copies the 32-bit payload before loading ecx = [ecx+0x10] and calling 0x00445A10.
 */

struct CGuiHandle {
    uint32_t m_nId;

    CGuiHandle(const CGuiHandle& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CGuiDelegate {
public:
    void ForwardAction(CGuiHandle hTarget, int nArg2, int nArg3, int nArg4, int nArg5);
};

class CGuiWidget {
public:
    uint8_t m_pad000[0x10];
    CGuiDelegate* m_pDelegate;

    void DispatchAction(CGuiHandle hTarget, int nArg2, int nArg3, int nArg4, int nArg5);
};

void CGuiWidget::DispatchAction(CGuiHandle hTarget, int nArg2, int nArg3, int nArg4, int nArg5) {
    m_pDelegate->ForwardAction(hTarget, nArg2, nArg3, nArg4, nArg5);
}
