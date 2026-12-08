// Function: je_ai_004da390
// Address:  0x004da390 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:29:11.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da390
/*
 * Notes:
 * sub_004da390 is a CWalkNode (AI_Pathing_WalkMesh.cpp) __thiscall member: this in ECX, two int stack arguments (from, to), ret 0x8, three callee-saved registers (ebx, esi, edi), so this is copied into esi right after the prologue and the two arguments are re-read from the stack at [esp+0x10] (from) and [esp+0xc] (to) once the pushes settle.
 * 
 * Field map: CWalkNode has one live member at +0x00, a pointer to the mesh state object. That object is polymorphic; vtable slot +0x18 is a getter returning another polymorphic pointer (the active walk instance), and the returned object carries an int flag at +0x588 that gates the whole mode switch. Both terminal callees are void __thiscall methods with no stack arguments (0x004b8870 = stop/tear-down, 0x004caf70 = start/resume), so 'mov ecx,eax; call' with no push site is exactly a member call on the getter result.
 * 
 * Control flow: bail out when from == to (no change requested), when the state pointer is null, when the getter returns null, or when the instance is inactive (+0x588 == 0). Then two cascaded enum range tests: a source mode of 5 or outside [0..8] takes the stop path, a destination mode of 5 or outside [0..8] takes the start path. Modes 0..8 are the walk/run animation set; mode 5 is the reserved idle state, valid only as one side of a transition, hence its explicit appearance in both tests.
 * 
 * Codegen notes: the tests are written as 'x == 5 || x < 0 || x > 8' and MSVC 7.1 emits the canonical cmp/test/cmp cascade (je, jl, jg) with signed compares. The stop block is laid out first because it is a plain 'if (bad) { ...; return; }' that lowers to a forward conditional plus an inline epilogue; the start block is the second forward branch and falls through into the shared pop edi / pop esi / pop ebx / ret 0x8 epilogue. Caching the getter result in a local collapses the two vtable call sequences into one and breaks the match, so the original source clearly re-dereferenced the state member at each call site. The +0x588 compare only compiles to 'cmp DWORD PTR [eax+0x588],0x0' under the /G7 tuning pass, so this translation unit was built with /G7.
 */

#include "je_common.h"

// AI_Pathing_WalkMesh.cpp - sub_004da390 (0x004da390, 116 bytes).
// Switch the walk mesh's movement mode pair (from -> to).  The change is
// delegated to the mesh state object owned by the node: an out-of-range or
// "none" mode on the source side tears the walk cycle down, an out-of-range
// "none" mode on the destination side starts it up again.

class CMeshState {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual CMeshState* GetState();     // vtable slot +0x18
    int m_reserved[0x161];              // +0x04 .. +0x587
    int m_bActive;                      // +0x588

    void StartWalk();                   // 0x004caf70
    void StopWalk();                    // 0x004b8870
};

class CWalkNode {
public:
    CMeshState* m_pState;               // +0x00

    void SetModePair(int from, int to);
};

void CWalkNode::SetModePair(int from, int to)
{
    if (from == to)
        return;
    if (m_pState == 0)
        return;
    if (m_pState->GetState() == 0)
        return;
    if (m_pState->GetState()->m_bActive == 0)
        return;

    if (from == 5 || from < 0 || from > 8) {
        m_pState->GetState()->StopWalk();
        return;
    }
    if (to == 5 || to < 0 || to > 8) {
        m_pState->GetState()->StartWalk();
        return;
    }
}
