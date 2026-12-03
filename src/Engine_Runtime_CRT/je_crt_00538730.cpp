// Function: je_crt_00538730
// Address:  0x00538730 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:02.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538730
/*
 * Notes:
 * Member function in Engine_Runtime_CRT.cpp (VA 0x00538730, 130 bytes) using the 32-bit x86 __thiscall calling convention (this in ECX, 0 stack args, 0x10-byte local stack frame). It retrieves a manager via virtual slot 0 of the owner pointer at this+0x28, looks up node ID 0x5f (je_crt_0055d9f0), and if not found, creates it via chained m_owner->GetManager()->CreateNode(0x5f, 0) (je_crt_005653b0), re-queries node 0x5f, and attaches this item (je_crt_0056e820). Then it checks if node->GetAttachedItem() (je_crt_0056e2f0) equals this; if so, it populates a 16-byte stack NodeParams struct with {0, this->m_field08 (+0x08), this->m_field04 (+0x04), this->m_field10 (+0x10)} and invokes node virtual slot 1 (+0x04). Key VC7.1 codegen detail: assigning m_owner->GetManager() to a local variable before FindNode(0x5f) places call [eax] before push 0x5f, while chaining m_owner->GetManager()->CreateNode(0x5f, 0) pushes the arguments (0 via eax, 0x5f) before the virtual call [edx].
 */

#include "je_common.h"

struct RuntimeItem;

struct NodeParams {
    uint32_t m_flags;
    uint32_t m_field04;
    uint32_t m_field08;
    uint32_t m_field0C;
};

struct RuntimeNode {
    virtual void vfunc0() = 0;
    virtual void vfunc1(NodeParams* params) = 0;

    void AttachItem(RuntimeItem* item);
    RuntimeItem* GetAttachedItem();
};

struct RuntimeManager {
    RuntimeNode* FindNode(uint32_t id);
    void CreateNode(uint32_t id, uint32_t flags);
};

struct RuntimeOwner {
    virtual RuntimeManager* GetManager() = 0;
};

struct RuntimeItem {
    uint8_t pad00[0x04];
    uint32_t m_field04;
    uint32_t m_field08;
    uint8_t pad0C[0x04];
    uint32_t m_field10;
    uint8_t pad14[0x14];
    RuntimeOwner* m_owner;

    void sub_00538730();
};

void RuntimeItem::sub_00538730() {
    RuntimeManager* mgr = m_owner->GetManager();
    RuntimeNode* node = mgr->FindNode(0x5f);
    if (!node) {
        m_owner->GetManager()->CreateNode(0x5f, 0);
        mgr = m_owner->GetManager();
        node = mgr->FindNode(0x5f);
        node->AttachItem(this);
    }
    if (node->GetAttachedItem() == this) {
        NodeParams params;
        params.m_flags = 0;
        params.m_field04 = m_field08;
        params.m_field08 = m_field04;
        params.m_field0C = m_field10;
        node->vfunc1(&params);
    }
}
