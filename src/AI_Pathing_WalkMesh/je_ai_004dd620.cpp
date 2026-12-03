// Function: je_ai_004dd620
// Address:  0x004dd620 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:27.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dd620
/*
 * Notes:
 * Purpose: Non-virtual destructor for an AI walk-mesh pathing class in AI_Pathing_WalkMesh.cpp (151 bytes). It releases an owned polymorphic object at +0x74, drains every element from a linked-list member at +0x14 and destroys each element on the heap, and then runs the member destructors at +0xac and +0x14.
 * 
 * Struct layout & callees:
 * - +0x14: WalkMeshNodeList (first dword is head/empty indicator; RemoveHead is je_game_00654cb0; destructor is je_game_00654a40). Each popped WalkMeshNode* is destroyed via non-virtual destructor je_ai_004da410 followed by operator delete (je_crt_006b2306).
 * - +0x74: WalkMeshSubObj* pointing to a type with a virtual destructor (invoked via vtable slot 0 with scalar deleting flag 1) and nulled inside the null-check branch.
 * - +0xac: WalkMeshAuxObj destroyed by je_audio_006766e0.
 * 
 * ABI & MSVC 2003 codegen rationale: Uses __thiscall (this in ecx, moved to ebp under /Oy and spilled to [esp+0x8] for SEH frame unwinding). Under /EHsc, MSVC initializes the EH state to 1 on entry because two member subobjects (+0x14 and +0xac) have non-trivial destructors, drops the state to 0 (optimized to a byte write) before destroying +0xac, and sets it to -1 before destroying +0x14. The while-loop draining +0x14 shrink-wraps push/pop edi around the non-empty branch.
 * 
 * Edge cases: If +0x74 is null, both virtual deletion and the zeroing write are skipped. If the list at +0x14 is already empty, the loop and edi save/restore are bypassed entirely. If RemoveHead returns null while the list head remains non-null, delete safely skips the node destructor and operator delete before re-checking the head pointer.
 */

#include "je_common.h"

struct WalkMeshSubObj {
    virtual ~WalkMeshSubObj();
};

struct WalkMeshNode {
    ~WalkMeshNode();
};

struct WalkMeshNodeList {
    void* m_pHead;
    ~WalkMeshNodeList();
    WalkMeshNode* RemoveHead();
};

struct WalkMeshAuxObj {
    ~WalkMeshAuxObj();
};

struct sub_004dd620 {
    uint8_t m_pad00[0x14];
    WalkMeshNodeList m_nodeList;
    uint8_t m_pad18[0x5C];
    WalkMeshSubObj* m_pSubObj;
    uint8_t m_pad78[0x34];
    WalkMeshAuxObj m_auxObj;

    ~sub_004dd620();
};

sub_004dd620::~sub_004dd620() {
    if (m_pSubObj != 0) {
        delete m_pSubObj;
        m_pSubObj = 0;
    }
    while (m_nodeList.m_pHead != 0) {
        WalkMeshNode* pNode = m_nodeList.RemoveHead();
        delete pNode;
    }
}
