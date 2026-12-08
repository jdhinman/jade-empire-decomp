// Function: je_ai_00424920
// Address:  0x00424920 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:51:32.743Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424920
/*
 * Notes:
 * Agent-side cancel of the walk order that is currently displayed in a modal panel (AI_Pathing_WalkMesh.cpp, VA 0x00424920, 169 bytes, __thiscall, no stack arguments, plain ret, void). Object layout taken from the code: panel controller pointer +0x124, walk node +0x1e4, modal object +0x204, modal flag word +0x208, order-active flag +0x21c. Control flow: (1) a null modal means there is nothing on screen to cancel, so the method returns immediately and does not even materialize a return value; (2) only when the order flag is set and a walk node exists does it touch the node: slot 0x7c returns the target record and +0x90 is a reference counter that is decremented by one but clamped at zero, which is why the compiler emits the min(x,1) select rather than a plain decrement; (3) the panel controller is told to close with Invoke(0,0,0,3) through slot 0x84 (that four-argument form is how the controller distinguishes a cancel from a confirm); (4) the modal is hidden through slot 0x1c0, and its slot 0 is called with 1 as a release-style argument while the member is still non-null, so the object is torn down before the pointer is cleared; (5) both modal words are cleared; (6) the method asks its own object for a message box with four selector arguments (0,5,0,1) and immediately notifies it with id 0x1070. In the shipped game 0x1070 is the close/cancel message id that the UI dispatcher acts on, and 0x106d is its sibling. For modders: hooking the +0x204 member intercepts every modal cancel (dialogs, confirmations, order prompts), the 0x1c0 slot is the hide hook if you only want to keep the window on screen, and the 0x1070 notification is the single exit point where you can suppress the accompanying sound and the cursor restore. Nothing in the function depends on float state or on the frame pointer, so it is safe to detour with a plain thiscall thunk.
 */

#include "je_common.h"

// AI_Pathing_WalkMesh.cpp - sub_00424920 (0x00424920, 169 bytes).
// Tear down the modal panel an agent keeps for its current walk order: release
// the counted target reference, tell the panel controller to close, hide and
// release the modal object, then broadcast the close notification through the
// freshly acquired message box.

struct CTargetNode {
    char m_pad00[0x90];
    unsigned m_count;                   // +0x90 counted references
};

class CWalkNode {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual CTargetNode* GetTarget();   // +0x7c
};

class CPanelController {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void Invoke(int a, int b, int c, int mode);   // +0x84
};

class CModal {
public:
    virtual void Release(int force);    // +0x00
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn3a();
    virtual void vfn3b();
    virtual void vfn3c();
    virtual void vfn3d();
    virtual void vfn3e();
    virtual void vfn3f();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn4a();
    virtual void vfn4b();
    virtual void vfn4c();
    virtual void vfn4d();
    virtual void vfn4e();
    virtual void vfn4f();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn5a();
    virtual void vfn5b();
    virtual void vfn5c();
    virtual void vfn5d();
    virtual void vfn5e();
    virtual void vfn5f();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn6a();
    virtual void vfn6b();
    virtual void vfn6c();
    virtual void vfn6d();
    virtual void vfn6e();
    virtual void vfn6f();
    virtual void Hide();                // +0x1c0
};

class CMessageBox {
public:
    int Notify(int id, int param);
};

class CAgent {
public:
    char m_pad00[0x124];
    CPanelController* m_panel;          // +0x124
    char m_pad128[0x1e4 - 0x128];
    CWalkNode* m_node;                  // +0x1e4
    char m_pad1e8[0x204 - 0x1e8];
    CModal* m_modal;                    // +0x204
    int m_modalFlags;                   // +0x208
    char m_pad20c[0x21c - 0x20c];
    int m_orderActive;                  // +0x21c

    CMessageBox* AcquireBox(int a, int b, int c, int d);
    void CancelOrder();
};

void CAgent::CancelOrder()
{
    if (!m_modal)
        return;

    if (m_orderActive) {
        if (m_node) {
            CTargetNode* t = m_node->GetTarget();
            unsigned n = t->m_count;
            t->m_count = n - ((n < 1u) ? n : 1u);
        }
    }

    m_panel->Invoke(0, 0, 0, 3);
    m_modal->Hide();
    if (m_modal)
        m_modal->Release(1);

    m_modal = 0;
    m_modalFlags = 0;
    AcquireBox(0, 5, 0, 1)->Notify(0x1070, 0);
}
