// Function: je_crt_00560c70
// Address:  0x00560c70 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:37.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560c70
/*
 * Notes:
 * Purpose: Event/message handler in Engine_Runtime_CRT.cpp using __thiscall with two stack arguments (ret 0x8), where the first argument is unused and the second acts as a pointer/sentinel identifier. When the second argument equals (const char*)1 or a specific relocated static/string address (<addr>), the method dispatches through m_pManager at this+0x28 (vtable slot 0, taking 0 arguments) to obtain a Foo* sub-object and calls je_crt_005653b0(25, 0) on it. It then re-fetches Foo* twice via vtable[0], traverses Foo+0x8c (Bar*) and Bar+0x64 (Baz*), and invokes je_crt_005551f0(3) followed by je_crt_005551f0(4). Codegen rationale: Using inline GetBaz() accessors on Manager/Foo/Bar causes MSVC 2003 /O2 /Ob2 to evaluate the Baz* receiver into ECX before pushing 0x3 and 0x4, whereas direct chained member access hoists push 0x3/0x4 before the vtable call (yielding 93.33%). Edge case: If arg2 matches neither sentinel, the function immediately restores ESI and returns without modifying state or setting EAX.
 */

#include "je_common.h"

struct Baz {
    void SetState(int state);
};

struct Bar {
    uint8_t pad_00[0x64];
    Baz* m_pBaz;
    Baz* GetBaz() { return m_pBaz; }
};

struct Foo {
    uint8_t pad_00[0x8c];
    Bar* m_pBar;
    void Init(int a, int b);
    Baz* GetBaz() { return m_pBar->GetBaz(); }
};

struct Manager {
    virtual Foo* GetFoo();
    Baz* GetBaz() { return GetFoo()->GetBaz(); }
};

struct TargetClass {
    uint8_t pad_00[0x28];
    Manager* m_pManager;
    void sub_00560c70(int arg1, const char* arg2);
};

void TargetClass::sub_00560c70(int arg1, const char* arg2) {
    if (arg2 == (const char*)1 || arg2 == "tag") {
        m_pManager->GetFoo()->Init(25, 0);
        m_pManager->GetBaz()->SetState(3);
        m_pManager->GetBaz()->SetState(4);
    }
}
