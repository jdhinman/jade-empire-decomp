// Function: je_render_005b5270
// Address:  0x005b5270 (532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:55.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5270
/*
 * Notes:
 * Purpose: Aurora_Renderer_D3D9.cpp type-dispatched node processor (CAurNode::sub_005b5270, called by je_render_005b56c0 and je_render_005f1ee0). Inspects the 32-bit Aurora node type bitmask at offset 0x00, safely downcasts the node via its bitmask predicate, and tail-calls the concrete subclass's zero-argument handler (e.g., D3D9 render-node creation/processing), returning NULL for unsupported or base node types.
 * 
 * Struct Layout & Offsets:
 * - CAurNode (offset 0x00): uint32_t m_nType (no vtable at offset 0; all derived node subclasses inherit CAurNode at offset 0).
 * - Handled node type bitmasks (18 total cases): 0x0001 (base header -> NULL), 0x0003 (light), 0x0005 (emitter), 0x0009 (camera), 0x0011 (reference), 0x0021 (trimesh), 0x0061 (skin), 0x0221 (AABB), 0x0401, 0x0821, 0x1001, 0x2001 (-> NULL), 0x4021, 0x6001, 0xA001, 0x20001, 0x22001, 0x40001.
 * 
 * ABI & Codegen Rationale:
 * - ABI: __thiscall member function (this in ECX, 0 stack args, pointer/handle returned in EAX). Each active case ends in a direct tail-call (jmp <rel>) with the downcast pointer in ECX.
 * - Compiler behavior (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope with /G7): Using an inlined if/return downcast helper keeps this in ECX, loads m_nType into EAX, copies to EDX for unsigned switch dispatch, and generates the branchless mask sequence (and; sub; neg; sbb; not; and eax, ecx; mov ecx, eax; jmp) with 8-bit AL narrowing for masks <= 0xFF and EDX/DL copy-propagation on jne fallthroughs (0x61, 0x401, 0x6001, 0x40001). Including both case 0x1 and case 0x2001 returning 0 yields 18 cases, producing the exact binary search tree (root 0x821, left pivots 0x11 and 0x221 with direct jump table 1..9 via sub edx, 1; cmp edx, 8, right pivots 0xA001 and 0x4021) where case 0x2001 collapses into the shared xor eax, eax; ret block immediately after cmp edx, 0x1001.
 * 
 * Edge Cases:
 * - Dereferences [ecx] unconditionally at entry, so callers must pass a non-null CAurNode*.
 * - Base header nodes (0x1), type 0x2001, and any unrecognized type masks return NULL cleanly.
 * - Within each active case, the inlined (m_nType & Mask) == Mask predicate is tautologically true at runtime because the switch already matched Mask, but MSVC 2003 does not propagate switch-case equalities into the case body.
 */

#include "je_common.h"

struct CAurNode {
    uint32_t m_nType;
    void* sub_005b5270();
};

struct CAurNodeLight : CAurNode { void* Process(); };
struct CAurNodeEmitter : CAurNode { void* Process(); };
struct CAurNodeCamera : CAurNode { void* Process(); };
struct CAurNodeReference : CAurNode { void* Process(); };
struct CAurNodeTrimesh : CAurNode { void* Process(); };
struct CAurNodeSkin : CAurNode { void* Process(); };
struct CAurNodeAABB : CAurNode { void* Process(); };
struct CAurNode401 : CAurNode { void* Process(); };
struct CAurNode821 : CAurNode { void* Process(); };
struct CAurNode1001 : CAurNode { void* Process(); };
struct CAurNode4021 : CAurNode { void* Process(); };
struct CAurNode6001 : CAurNode { void* Process(); };
struct CAurNodeA001 : CAurNode { void* Process(); };
struct CAurNode20001 : CAurNode { void* Process(); };
struct CAurNode22001 : CAurNode { void* Process(); };
struct CAurNode40001 : CAurNode { void* Process(); };

template<typename T, uint32_t Mask>
static inline T* AsNode(CAurNode* n) {
    if ((n->m_nType & Mask) == Mask) return static_cast<T*>(n);
    return 0;
}

void* CAurNode::sub_005b5270() {
    switch (m_nType) {
    case 0x3: return AsNode<CAurNodeLight, 0x3>(this)->Process();
    case 0x5: return AsNode<CAurNodeEmitter, 0x5>(this)->Process();
    case 0x9: return AsNode<CAurNodeCamera, 0x9>(this)->Process();
    case 0x11: return AsNode<CAurNodeReference, 0x11>(this)->Process();
    case 0x21: return AsNode<CAurNodeTrimesh, 0x21>(this)->Process();
    case 0x61: return AsNode<CAurNodeSkin, 0x61>(this)->Process();
    case 0x221: return AsNode<CAurNodeAABB, 0x221>(this)->Process();
    case 0x401: return AsNode<CAurNode401, 0x401>(this)->Process();
    case 0x821: return AsNode<CAurNode821, 0x821>(this)->Process();
    case 0x1001: return AsNode<CAurNode1001, 0x1001>(this)->Process();
    case 0x2001: return 0;
    case 0x4021: return AsNode<CAurNode4021, 0x4021>(this)->Process();
    case 0x6001: return AsNode<CAurNode6001, 0x6001>(this)->Process();
    case 0xa001: return AsNode<CAurNodeA001, 0xa001>(this)->Process();
    case 0x20001: return AsNode<CAurNode20001, 0x20001>(this)->Process();
    case 0x22001: return AsNode<CAurNode22001, 0x22001>(this)->Process();
    case 0x40001: return AsNode<CAurNode40001, 0x40001>(this)->Process();
    case 0x1: return 0;
    }
    return 0;
}
