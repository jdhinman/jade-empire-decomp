// Function: je_ai_004249d0
// Address:  0x004249d0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:01:13.374Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004249d0
/*
 * Notes:
 * Purpose: per-agent walk-mesh bookkeeping step. The agent keeps one pointer at +0x1e4 to its CWalkNode; the whole step is skipped when it is null. The node publishes an object through vtable slot 0x7c (32nd slot, 0x1f*4); the ternary keeps a -1 sentinel for a null answer, which the compare against the node kind tag at +0x8 rejects, so a null target never bumps anything. Only when the published object id at +0x78 equals the node kind tag does the reference count at +0x90 move: idle counts restart at 1, live counts get one more. Calling convention is __thiscall, this in ECX, no stack arguments (bare ret), void return. Register mapping: ESI holds this for the whole body because the member pointer is reloaded from +0x1e4 after every indirect call, EDI caches the node for the guard and the ternary, EDX and ECX are reused per call site. Layout: CWalkNode = vfptr, int at +0x4, kind int at +0x8, then 31 virtuals before slot 0x7c; CTargetNode = 0x78 bytes of state, id at +0x78, 0x14 bytes of state, unsigned count at +0x90. Modding use: hook this to observe or veto walk-mesh target acquisition, and raising +0x90 keeps a mesh from being recycled while a mod still holds it. Codegen note: the bump must go through the tiny member helper Bump(); writing m_count += 1 straight into the branch makes cl materialize the base instead of folding the displacement.
 */

#include "je_common.h"

// AI_Pathing_WalkMesh.cpp - sub_004249d0 (0x004249d0, 104 bytes).
// Step the walk node attached to this agent: load the node's current target,
// compare the target id with the agent's own kind tag and, when both agree,
// bump the target's reference counter (start it at 1 when it was idle,
// otherwise add one).

struct CTargetNode {
    char m_pad00[0x78];
    int m_id;               // +0x78 - id the node publishes
    char m_pad7c[0x14];
    unsigned m_count;       // +0x90 - reference counter

    void Bump() { m_count += 1; }
};

class CWalkNode {
public:
    int m_pad04;            // +0x04
    int m_kind;             // +0x08 - kind tag this agent answers to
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
    virtual CTargetNode* GetTarget();   // vtable slot 0x7c
};

struct CAgent {
    char m_pad00[0x1e4];
    CWalkNode* m_node;      // +0x1e4

    void Step();
};

void CAgent::Step()
{
    CWalkNode* node = m_node;
    if (!node)
        return;
    int id = node->GetTarget() ? node->GetTarget()->m_id : -1;
    if (id != m_node->m_kind)
        return;
    if (m_node->GetTarget()->m_count > 0)
        m_node->GetTarget()->Bump();
    else
        m_node->GetTarget()->m_count = 1;
}
