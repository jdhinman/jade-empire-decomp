// Function: je_render_005ab830
// Address:  0x005ab830 (540 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:36.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab830
/*
 * Notes:
 * Purpose: Scene-graph node type dispatcher in Aurora_Renderer_D3D9.cpp (CAurNode::sub_005ab830). Rather than using C++ virtual dispatch, the Aurora engine identifies node subclasses via a bitmask field at offset 0x00 and dispatches per-node-type renderer teardown/processing through a switch over 18 known node type bitmasks (0x00001 base/dummy, 0x00003 light, 0x00005 emitter, 0x00009 camera, 0x00011 reference, 0x00021 trimesh, 0x00061 skin, 0x00221 dangly, 0x00401, 0x00821 AABB, 0x01001, 0x02001, 0x04021, 0x06001, 0x0A001, 0x20001, 0x22001, 0x40001).
 * 
 * Struct Layout: CAurNode has uint32_t m_nNodeType at offset 0x00 (4 bytes). No other fields of CAurNode are accessed directly in this function; each active case downcasts this via an inline bitmask check and tail-calls a zero-argument __thiscall method on the corresponding node subclass.
 * 
 * ABI & Codegen Rationale: __thiscall member function taking this in ECX with 0 stack arguments and void return (plain ret). Switching on unsigned uint32_t m_nNodeType causes MSVC .NET 2003 to emit unsigned ja binary-search pivots (0x821, 0x11, 0x221, 0xA001, 0x4021) and a 9-entry jump table covering 0x1..0x9 (sub edx, 1; cmp edx, 8). Writing each inline As*() helper with an explicit if-return statement instead of a ternary operator keeps this in ECX and m_nNodeType in EAX, producing branchless and/sub/neg/sbb/not/and in EAX (8-bit AL for masks <= 0xFF and register DL/EDX on jne fall-through paths) followed by mov ecx, eax and a tail-call jmp. Inline empty methods for cases 0x00001 and 0x20001 keep both cases in the switch dispatch table while compiling down to ret.
 * 
 * Edge Cases: Unrecognized m_nNodeType values and the two no-op node types (0x00001 and 0x20001) return immediately without calling any subclass handler. The this pointer must be non-null because [ecx] is dereferenced unconditionally on entry. Although each inlined downcast checks its bitmask at runtime and would yield NULL on mismatch, every switch case tests the exact matching bitmask so the tail-called subclass method always receives the original this pointer.
 */

#include "je_common.h"

struct CAurNodeDummy { void ReleaseResources() {} };
struct CAurNodeLight { void ReleaseResources(); };
struct CAurNodeEmitter { void ReleaseResources(); };
struct CAurNodeCamera { void ReleaseResources(); };
struct CAurNodeReference { void ReleaseResources(); };
struct CAurNodeTrimesh { void ReleaseResources(); };
struct CAurNodeSkin { void ReleaseResources(); };
struct CAurNodeDangly { void ReleaseResources(); };
struct CAurNodeAnimMesh { void ReleaseResources(); };
struct CAurNodeAABB { void ReleaseResources(); };
struct CAurNodeType1001 { void ReleaseResources(); };
struct CAurNodeType2001 { void ReleaseResources(); };
struct CAurNodeType4021 { void ReleaseResources(); };
struct CAurNodeType6001 { void ReleaseResources(); };
struct CAurNodeTypeA001 { void ReleaseResources(); };
struct CAurNodeType20001 { void ReleaseResources() {} };
struct CAurNodeType22001 { void ReleaseResources(); };
struct CAurNodeType40001 { void ReleaseResources(); };

struct CAurNode {
    uint32_t m_nNodeType;

    CAurNodeDummy* AsDummy() { if ((m_nNodeType & 0x1) == 0x1) return (CAurNodeDummy*)this; return 0; }
    CAurNodeLight* AsLight() { if ((m_nNodeType & 0x3) == 0x3) return (CAurNodeLight*)this; return 0; }
    CAurNodeEmitter* AsEmitter() { if ((m_nNodeType & 0x5) == 0x5) return (CAurNodeEmitter*)this; return 0; }
    CAurNodeCamera* AsCamera() { if ((m_nNodeType & 0x9) == 0x9) return (CAurNodeCamera*)this; return 0; }
    CAurNodeReference* AsReference() { if ((m_nNodeType & 0x11) == 0x11) return (CAurNodeReference*)this; return 0; }
    CAurNodeTrimesh* AsTrimesh() { if ((m_nNodeType & 0x21) == 0x21) return (CAurNodeTrimesh*)this; return 0; }
    CAurNodeSkin* AsSkin() { if ((m_nNodeType & 0x61) == 0x61) return (CAurNodeSkin*)this; return 0; }
    CAurNodeDangly* AsDangly() { if ((m_nNodeType & 0x221) == 0x221) return (CAurNodeDangly*)this; return 0; }
    CAurNodeAnimMesh* AsAnimMesh() { if ((m_nNodeType & 0x401) == 0x401) return (CAurNodeAnimMesh*)this; return 0; }
    CAurNodeAABB* AsAABB() { if ((m_nNodeType & 0x821) == 0x821) return (CAurNodeAABB*)this; return 0; }
    CAurNodeType1001* AsType1001() { if ((m_nNodeType & 0x1001) == 0x1001) return (CAurNodeType1001*)this; return 0; }
    CAurNodeType2001* AsType2001() { if ((m_nNodeType & 0x2001) == 0x2001) return (CAurNodeType2001*)this; return 0; }
    CAurNodeType4021* AsType4021() { if ((m_nNodeType & 0x4021) == 0x4021) return (CAurNodeType4021*)this; return 0; }
    CAurNodeType6001* AsType6001() { if ((m_nNodeType & 0x6001) == 0x6001) return (CAurNodeType6001*)this; return 0; }
    CAurNodeTypeA001* AsTypeA001() { if ((m_nNodeType & 0xA001) == 0xA001) return (CAurNodeTypeA001*)this; return 0; }
    CAurNodeType20001* AsType20001() { if ((m_nNodeType & 0x20001) == 0x20001) return (CAurNodeType20001*)this; return 0; }
    CAurNodeType22001* AsType22001() { if ((m_nNodeType & 0x22001) == 0x22001) return (CAurNodeType22001*)this; return 0; }
    CAurNodeType40001* AsType40001() { if ((m_nNodeType & 0x40001) == 0x40001) return (CAurNodeType40001*)this; return 0; }

    void sub_005ab830();
};

void CAurNode::sub_005ab830() {
    switch (m_nNodeType) {
    case 0x00001: AsDummy()->ReleaseResources(); break;
    case 0x00003: AsLight()->ReleaseResources(); break;
    case 0x00005: AsEmitter()->ReleaseResources(); break;
    case 0x00009: AsCamera()->ReleaseResources(); break;
    case 0x00011: AsReference()->ReleaseResources(); break;
    case 0x00021: AsTrimesh()->ReleaseResources(); break;
    case 0x00061: AsSkin()->ReleaseResources(); break;
    case 0x00221: AsDangly()->ReleaseResources(); break;
    case 0x00401: AsAnimMesh()->ReleaseResources(); break;
    case 0x00821: AsAABB()->ReleaseResources(); break;
    case 0x01001: AsType1001()->ReleaseResources(); break;
    case 0x02001: AsType2001()->ReleaseResources(); break;
    case 0x04021: AsType4021()->ReleaseResources(); break;
    case 0x06001: AsType6001()->ReleaseResources(); break;
    case 0x0A001: AsTypeA001()->ReleaseResources(); break;
    case 0x20001: AsType20001()->ReleaseResources(); break;
    case 0x22001: AsType22001()->ReleaseResources(); break;
    case 0x40001: AsType40001()->ReleaseResources(); break;
    }
}
