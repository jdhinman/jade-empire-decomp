// Function: je_crt_00530aa0
// Address:  0x00530aa0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:40.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530aa0
/*
 * Notes:
 * Function je_crt_00530aa0 (sub_00530aa0) is a __thiscall member function taking two 4-byte stack arguments (ret 0x8): a polymorphic source interface pointer (source) and a signed integer count (count). It guards execution with three preconditions: (1) count >= 1 (signed comparison against 1, branching via jl if less), (2) source->GetTarget() (virtual slot 18, vtable offset +0x48) returns a non-null target pointer, and (3) the sub-object at this + 0xe3e4 reports fewer than 20 (0x14) entries via je_game_006540a0. Notably, the original code invokes virtual slot +0x48 twice: once for the null check and a second time to obtain the target object pointer rather than caching the first result. When all checks pass, it computes the address of the sub-field at target + 0x28c and calls je_crt_00653c70 on this + 0xe3e4, which constructs and returns a 12-byte (0xc) temporary handle object by value into a hidden caller-allocated stack slot. Under /EHsc, MSVC sets up a standard fs:0x0 SEH frame with EH state 0 spanning the call to je_crt_005303d0 (which receives the temporary via const reference directly in eax) and resets EH state to -1 before invoking the 12-byte object's destructor je_render_005a1a50. Edge cases: returns early with no side effects when count < 1, when vtable+0x48 returns null, or when the manager count is >= 20; assumes source itself is non-null whenever count >= 1.
 */

#include "je_common.h"

struct SubField {
    uint32_t value;
};

struct TargetObject {
    uint8_t pad[0x28c];
    SubField field;
};

struct SourceInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual TargetObject* GetTarget();
};

struct ItemHandle {
    uint32_t data[3];
    ~ItemHandle();
};

struct ItemManager {
    int GetCount();
    ItemHandle CreateItem(const SubField& field);
};

struct RuntimeController {
    uint8_t pad[0xe3e4];
    ItemManager manager;

    void HandleItem(const ItemHandle& item);
    void sub_00530aa0(SourceInterface* source, int count);
};

void RuntimeController::sub_00530aa0(SourceInterface* source, int count) {
    if (count >= 1 && source->GetTarget() != 0) {
        TargetObject* target = source->GetTarget();
        if (manager.GetCount() < 20) {
            HandleItem(manager.CreateItem(target->field));
        }
    }
}
