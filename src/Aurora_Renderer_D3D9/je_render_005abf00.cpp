// Function: je_render_005abf00
// Address:  0x005abf00 (601 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:16.417Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005abf00
/*
 * Notes:
 * AuroraMeshBuilder::sub_005abf00 (Aurora_Renderer_D3D9.cpp, 601 bytes, __thiscall with this in ECX and 0 stack args) finalizes and flushes three auxiliary float Vector3 channel arrays into per-element 32-bit signed integer triples, updating a bitmask of populated channels and releasing the temporary Vector3 staging arrays.
 * 
 * Struct layout (AuroraMeshBuilder):
 * - +0x10: m_nBaseFlag (uint32_t) - if non-zero, sets bit 0 (0x1) in m_nFlags.
 * - +0x54: m_pElements (MeshElement*, stride 0x20 bytes per entry).
 * - +0x58: m_nElementCount (int32_t) - cached once in EBP and spilled at [esp+0x14] across all three loops.
 * - +0x60..+0x6b: m_arrChannelA (Vector3Array: m_pData at +0x60, m_nNum at +0x64, m_nAlloc at +0x68).
 * - +0x6c..+0x77: m_arrChannelB (Vector3Array: m_pData at +0x6c, m_nNum at +0x70, m_nAlloc at +0x74).
 * - +0x78..+0x83: m_arrChannelC (Vector3Array: m_pData at +0x78, m_nNum at +0x7c, m_nAlloc at +0x80).
 * - +0x9c: m_nFlags (uint32_t) - bitmask updated with 0x1, 0x2, 0x4, 0x8 for base and channels A/B/C.
 * 
 * MeshElement layout (0x20 bytes):
 * - +0x0c: m_pChannelA (IntVector3*)
 * - +0x10: m_pChannelB (IntVector3*)
 * - +0x14: m_pChannelC (IntVector3*)
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /G7):
 * Each channel loop checks m_nNum != 0, guards count > 0, and truncates each Vector3 (x, y, z) to int32_t via x87 fnstcw/or ah,0xc/fldcw/fistp/fldcw into a 12-byte stack IntVector3 at [esp+0x1c..+0x24] (0x18-byte local frame). Binding references to elem.m_pChannelX->x/y/z after tmp.x keeps eax occupied by the FPU control word so C2 emits mov edx, [esi+0x54]; add edx, ebx; mov edx, [edx+0xc/0x10/0x14] without SIB folding, while CSE merges the pointer dereference into one load before the three natural-order stores. Finally, all three Vector3Arrays call Allocate(0) (je_render_0059a1d0) and zero m_nNum. Edge cases: if count <= 0 while a channel m_nNum != 0, the loop is skipped but the corresponding bit (0x2/0x4/0x8) is still set in m_nFlags and all three staging arrays are unconditionally cleared.
 */

#include "je_common.h"

struct IntVector3 {
    int32_t x, y, z;
};

struct Vector3Array {
    Vector3 *m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t size);
    void Clear() {
        Allocate(0);
        m_nNum = 0;
    }
};

struct MeshElement {
    uint32_t m_pad00[3];
    IntVector3 *m_pChannelA;
    IntVector3 *m_pChannelB;
    IntVector3 *m_pChannelC;
    uint32_t m_pad18[2];
};

struct AuroraMeshBuilder {
    uint32_t m_pad00[4];
    uint32_t m_nBaseFlag;
    uint32_t m_pad14[16];
    MeshElement *m_pElements;
    int32_t m_nElementCount;
    uint32_t m_pad5c;
    Vector3Array m_arrChannelA;
    Vector3Array m_arrChannelB;
    Vector3Array m_arrChannelC;
    uint32_t m_pad84[6];
    uint32_t m_nFlags;

    void sub_005abf00();
};

void AuroraMeshBuilder::sub_005abf00() {
    int32_t count = m_nElementCount;
    if (m_nBaseFlag != 0) {
        m_nFlags |= 1;
    }
    if (m_arrChannelA.m_nNum != 0) {
        for (int32_t i = 0; i < count; ++i) {
            const Vector3 &src = m_arrChannelA.m_pData[i];
            MeshElement &elem = m_pElements[i];
            IntVector3 tmp;
            tmp.x = (int32_t)src.x;
            int32_t &dstX = elem.m_pChannelA->x;
            int32_t &dstY = elem.m_pChannelA->y;
            int32_t &dstZ = elem.m_pChannelA->z;
            tmp.y = (int32_t)src.y;
            tmp.z = (int32_t)src.z;
            dstX = tmp.x;
            dstY = tmp.y;
            dstZ = tmp.z;
        }
        m_nFlags |= 2;
    }
    if (m_arrChannelB.m_nNum != 0) {
        for (int32_t i = 0; i < count; ++i) {
            const Vector3 &src = m_arrChannelB.m_pData[i];
            MeshElement &elem = m_pElements[i];
            IntVector3 tmp;
            tmp.x = (int32_t)src.x;
            int32_t &dstX = elem.m_pChannelB->x;
            int32_t &dstY = elem.m_pChannelB->y;
            int32_t &dstZ = elem.m_pChannelB->z;
            tmp.y = (int32_t)src.y;
            tmp.z = (int32_t)src.z;
            dstX = tmp.x;
            dstY = tmp.y;
            dstZ = tmp.z;
        }
        m_nFlags |= 4;
    }
    if (m_arrChannelC.m_nNum != 0) {
        for (int32_t i = 0; i < count; ++i) {
            const Vector3 &src = m_arrChannelC.m_pData[i];
            MeshElement &elem = m_pElements[i];
            IntVector3 tmp;
            tmp.x = (int32_t)src.x;
            int32_t &dstX = elem.m_pChannelC->x;
            int32_t &dstY = elem.m_pChannelC->y;
            int32_t &dstZ = elem.m_pChannelC->z;
            tmp.y = (int32_t)src.y;
            tmp.z = (int32_t)src.z;
            dstX = tmp.x;
            dstY = tmp.y;
            dstZ = tmp.z;
        }
        m_nFlags |= 8;
    }
    m_arrChannelA.Clear();
    m_arrChannelB.Clear();
    m_arrChannelC.Clear();
}
