// Function: je_render_005ab360
// Address:  0x005ab360 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:09.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab360
/*
 * Notes:
 * Purpose: Looks up a 32-bit pointer/element from a D3D9 renderer node's resource/slot table (+0xc0) indexed by a signed 16-bit slot index (+0x6). Struct offsets: on the receiver (ECX), int16_t m_nIndex is at +0x6 and BaseNode* m_pNode is at +0x8. BaseNode stores a 7-bit type tag bitfield (uint8_t m_nType : 7) at +0x4c; Type2 nodes store the pointer table void** m_pArray at +0xc0, while Type5 nodes store a Type2* m_pParent pointer at +0x88. ABI/codegen rationale: __thiscall passes 'this' in ECX with 0 stack arguments and returns EAX via plain ret. Inline AsType2()/AsType5() helpers compare m_nType against 2 and 5 with a ternary returning (T*)this or 0, causing MSVC .NET 2003 /O2 to emit the exact branchless sub/neg/sbb/not/and mask sequences, optimize the if-condition to test eax,edx, and hoist the second BYTE PTR [eax+0x4c] load before the je branch. Edge cases: Neither m_pNode nor the AsType2/AsType5 cast results are null-checked before dereferencing +0x4c, +0x88, or +0xc0, so callers must ensure m_pNode is non-null, has type 2 or 5 (with valid m_pParent on type 5), and m_nIndex is within bounds.
 */

#include "je_common.h"

struct Type2;
struct Type5;

struct BaseNode {
    uint8_t pad0[0x4c];
    uint8_t m_nType : 7;
    uint8_t m_bFlag : 1;
    uint8_t pad4d[0xc0 - 0x4d];
    void** m_pArray;

    Type2* AsType2() {
        return (m_nType == 2) ? (Type2*)this : 0;
    }
    Type5* AsType5() {
        return (m_nType == 5) ? (Type5*)this : 0;
    }
};

struct Type2 : public BaseNode {};

struct Type5 {
    uint8_t pad0[0x4c];
    uint8_t m_nType : 7;
    uint8_t m_bFlag : 1;
    uint8_t pad4d[0x88 - 0x4d];
    Type2* m_pParent;
};

struct RenderSlot {
    uint8_t pad0[0x6];
    int16_t m_nIndex;
    BaseNode* m_pNode;

    void* sub_005ab360();
};

void* RenderSlot::sub_005ab360() {
    if (m_pNode->AsType2()) {
        return m_pNode->AsType2()->m_pArray[m_nIndex];
    }
    return m_pNode->AsType5()->m_pParent->m_pArray[m_nIndex];
}
