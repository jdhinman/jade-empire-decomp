// Function: je_render_005a27e0
// Address:  0x005a27e0 (536 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:53:26.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a27e0
/*
 * Notes:
 * Purpose: Type-based virtual-free scene-graph node dispatcher in Jade Empire's Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp). BioWare's Aurora node hierarchy stores a 32-bit bitmask type tag (m_nType) at offset +0x0 of the base node struct CAuroraNode instead of using C++ RTTI/vtables, and dispatches a single-argument __thiscall operation (callee cleanup, ret 0x4) to the concrete derived node class via a switch on m_nType.
 * 
 * Struct Offsets & Node Types: CAuroraNode::m_nType is a uint32_t at offset +0x0. The 18 dispatched type bitmasks are 0x1 (base node, called directly without downcast), 0x3 (Light), 0x5 (Emitter), 0x9 (Camera), 0x11 (Reference), 0x21 (Trimesh), 0x61 (Skin), 0x221 (Dangly), 0x401 (AABB), 0x821 (Saber/Weapon), 0x1001, 0x2001 (empty inline handler elided after switch lowering), 0x4021, 0x6001, 0xa001, 0x20001, 0x22001, and 0x40001.
 * 
 * ABI & Codegen Rationale: Each derived downcast helper checks ((m_nType & MASK) == MASK) using an explicit if/return 0 pattern rather than a ternary expression. Under MSVC .NET 2003 (/O2 /Ob2 /G7), this keeps `this` in ECX, loads m_nType into EAX (copied to EDX for switch comparisons), lowers each downcast into a branchless mask-and-select sequence (and al/eax, sub, neg, sbb eax,eax, not eax, and eax,ecx, mov ecx,eax), and emits a direct __thiscall tail-call jmp for each handler while leaving the stack argument untouched. Including case 0x2001 with an empty inline method body causes MSVC's switch tree builder to balance 18 cases with root pivot 0x821 and subtree pivot 0x4021 (and jump table for 0x1..0x9 via sub edx,1; cmp edx,8) before eliding the no-op branch.
 * 
 * Edge Cases: Unrecognized m_nType values and case 0x2001 exit cleanly via ret 0x4 without calling any handler. If a derived node's bitmask check were ever false, the branchless helper would pass NULL as `this` to the tail-called method, though the enclosing switch guarantees exact type equality.
 */

#include "je_common.h"

struct CAuroraNode;
struct CLightNode;
struct CEmitterNode;
struct CCameraNode;
struct CReferenceNode;
struct CTrimeshNode;
struct CSkinNode;
struct CDanglyNode;
struct CAabbNode;
struct CSaberNode;
struct CNode1001;
struct CNode2001;
struct CNode4021;
struct CNode6001;
struct CNodeA001;
struct CNode20001;
struct CNode22001;
struct CNode40001;

struct CAuroraNode {
    uint32_t m_nType;

    void DispatchBase(void* pArg);

    CLightNode* AsLight() { if ((m_nType & 0x3) == 0x3) return (CLightNode*)this; return 0; }
    CEmitterNode* AsEmitter() { if ((m_nType & 0x5) == 0x5) return (CEmitterNode*)this; return 0; }
    CCameraNode* AsCamera() { if ((m_nType & 0x9) == 0x9) return (CCameraNode*)this; return 0; }
    CReferenceNode* AsReference() { if ((m_nType & 0x11) == 0x11) return (CReferenceNode*)this; return 0; }
    CTrimeshNode* AsTrimesh() { if ((m_nType & 0x21) == 0x21) return (CTrimeshNode*)this; return 0; }
    CSkinNode* AsSkin() { if ((m_nType & 0x61) == 0x61) return (CSkinNode*)this; return 0; }
    CDanglyNode* AsDangly() { if ((m_nType & 0x221) == 0x221) return (CDanglyNode*)this; return 0; }
    CAabbNode* AsAabb() { if ((m_nType & 0x401) == 0x401) return (CAabbNode*)this; return 0; }
    CSaberNode* AsSaber() { if ((m_nType & 0x821) == 0x821) return (CSaberNode*)this; return 0; }
    CNode1001* AsNode1001() { if ((m_nType & 0x1001) == 0x1001) return (CNode1001*)this; return 0; }
    CNode2001* AsNode2001() { if ((m_nType & 0x2001) == 0x2001) return (CNode2001*)this; return 0; }
    CNode4021* AsNode4021() { if ((m_nType & 0x4021) == 0x4021) return (CNode4021*)this; return 0; }
    CNode6001* AsNode6001() { if ((m_nType & 0x6001) == 0x6001) return (CNode6001*)this; return 0; }
    CNodeA001* AsNodeA001() { if ((m_nType & 0xa001) == 0xa001) return (CNodeA001*)this; return 0; }
    CNode20001* AsNode20001() { if ((m_nType & 0x20001) == 0x20001) return (CNode20001*)this; return 0; }
    CNode22001* AsNode22001() { if ((m_nType & 0x22001) == 0x22001) return (CNode22001*)this; return 0; }
    CNode40001* AsNode40001() { if ((m_nType & 0x40001) == 0x40001) return (CNode40001*)this; return 0; }

    void sub_005a27e0(void* pArg);
};

struct CLightNode : CAuroraNode { void Dispatch(void* pArg); };
struct CEmitterNode : CAuroraNode { void Dispatch(void* pArg); };
struct CCameraNode : CAuroraNode { void Dispatch(void* pArg); };
struct CReferenceNode : CAuroraNode { void Dispatch(void* pArg); };
struct CTrimeshNode : CAuroraNode { void Dispatch(void* pArg); };
struct CSkinNode : CAuroraNode { void Dispatch(void* pArg); };
struct CDanglyNode : CAuroraNode { void Dispatch(void* pArg); };
struct CAabbNode : CAuroraNode { void Dispatch(void* pArg); };
struct CSaberNode : CAuroraNode { void Dispatch(void* pArg); };
struct CNode1001 : CAuroraNode { void Dispatch(void* pArg); };
struct CNode2001 : CAuroraNode { void Dispatch(void* pArg) {} };
struct CNode4021 : CAuroraNode { void Dispatch(void* pArg); };
struct CNode6001 : CAuroraNode { void Dispatch(void* pArg); };
struct CNodeA001 : CAuroraNode { void Dispatch(void* pArg); };
struct CNode20001 : CAuroraNode { void Dispatch(void* pArg); };
struct CNode22001 : CAuroraNode { void Dispatch(void* pArg); };
struct CNode40001 : CAuroraNode { void Dispatch(void* pArg); };

void CAuroraNode::sub_005a27e0(void* pArg) {
    switch (m_nType) {
    case 0x1: DispatchBase(pArg); return;
    case 0x3: AsLight()->Dispatch(pArg); return;
    case 0x5: AsEmitter()->Dispatch(pArg); return;
    case 0x9: AsCamera()->Dispatch(pArg); return;
    case 0x11: AsReference()->Dispatch(pArg); return;
    case 0x21: AsTrimesh()->Dispatch(pArg); return;
    case 0x61: AsSkin()->Dispatch(pArg); return;
    case 0x221: AsDangly()->Dispatch(pArg); return;
    case 0x401: AsAabb()->Dispatch(pArg); return;
    case 0x821: AsSaber()->Dispatch(pArg); return;
    case 0x1001: AsNode1001()->Dispatch(pArg); return;
    case 0x2001: AsNode2001()->Dispatch(pArg); return;
    case 0x4021: AsNode4021()->Dispatch(pArg); return;
    case 0x6001: AsNode6001()->Dispatch(pArg); return;
    case 0xa001: AsNodeA001()->Dispatch(pArg); return;
    case 0x20001: AsNode20001()->Dispatch(pArg); return;
    case 0x22001: AsNode22001()->Dispatch(pArg); return;
    case 0x40001: AsNode40001()->Dispatch(pArg); return;
    default: return;
    }
}
