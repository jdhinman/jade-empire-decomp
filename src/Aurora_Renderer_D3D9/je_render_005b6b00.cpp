// Function: je_render_005b6b00
// Address:  0x005b6b00 (860 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:39:36.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6b00
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp: sub_005b6b00 (VA 0x005b6b00, 860 bytes) implements BioWare's recursive ASCII AABB walkmesh/collision tree parser Parse(char* szLine, AABB*& pOutNode) (called from MdlNodeAABB ASCII parsing je_render_005bfef0 and recursively from itself). Calling convention: __cdecl free function (2 stack args: char* szLine at [esp+0x44], AABB** ppOutNode at [esp+0x48] after 0x34-byte local frame and 3 callee-saved pushes ebx/esi/edi; returns void). Struct layouts & callers/callees: CAABBNode (size 0x28 allocated via operator new(0x28) at je_crt_006b27aa) stores CVec3 m_vMin (+0x00, 12 bytes), CVec3 m_vMax (+0x0c, 12 bytes), CAABBNode* m_pLeft (+0x18), CAABBNode* m_pRight (+0x1c), int m_nFaceIndex (+0x20, initialized -1 for internal nodes), and int m_nSplitPlane (+0x24, bitmask 1 << axis where axes 0..2 = +X/+Y/+Z and 3..5 = -X/-Y/-Z). Skips leading spaces/tabs inline, parses up to 8 fields (`%f %f %f %f %f %f %d %d`) via sscanf (je_crt_006b29db) into local vMin, vMax, nFaceIndex, and nSplitPlane, populates the newly constructed node, and if nRead == 7 (legacy format without explicit split plane) expands local vMin/vMax by CVec3(0.01f, 0.01f, 0.01f). For internal nodes (m_nFaceIndex == -1), fetches two subsequent lines via GetNextModelLine (je_render_00613b50) to recursively construct m_pLeft and m_pRight. When nRead == 7, derives m_nSplitPlane from the dominant absolute component of (pRight->m_vMax + pRight->m_vMin) - (pLeft->m_vMax + pLeft->m_vMin) (proportional to child center delta); otherwise stores the parsed nSplitPlane directly. Edge cases & invariants: safely handles null szLine in SkipWhitespace; legacy 7-field ASCII AABB records automatically infer split axis/direction from child bounds. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: expanding vMin/vMax via vector temporaries `vMin - CVec3(0.01f, 0.01f, 0.01f)` and `vMax + CVec3(0.01f, 0.01f, 0.01f)` (using member CVec3::operator-/operator+) preserves the exact 0x34 stack frame and all L85-L112 temporary copies while shifting c2.dll's pre-L132 temp symbol numbering so the x87 commutative OPfadd tie-breaker emits `fld [eax+0xc]; fadd [eax]` specifically for pLeft X while keeping pLeft Y/Z and pRight X/Y/Z in min-first order — matching all 276/276 instructions byte-for-byte.
 */

#include "je_common.h"
#include <stdio.h>

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator-(float s) const {
        return CVec3(x - s, y - s, z - s);
    }

    __forceinline CVec3 operator+(float s) const {
        return CVec3(x + s, y + s, z + s);
    }
};

struct CAABBNode {
    CVec3 m_vMin;          // +0x00
    CVec3 m_vMax;          // +0x0C
    CAABBNode* m_pLeft;    // +0x18
    CAABBNode* m_pRight;   // +0x1C
    int m_nFaceIndex;      // +0x20
    int m_nSplitPlane;     // +0x24

    CAABBNode()
        : m_vMin(0.0f, 0.0f, 0.0f),
          m_vMax(0.0f, 0.0f, 0.0f) {
        m_pRight = 0;
        m_pLeft = 0;
        m_nFaceIndex = -1;
        m_nSplitPlane = 0;
    }
};

extern "C" {
const char* GetNextModelLine();
}

static __forceinline const char* SkipWhitespace(const char* szLine) {
    if (szLine == 0) {
        return 0;
    }
    while (*szLine == ' ' || *szLine == '\t') {
        szLine++;
    }
    return szLine;
}

static __forceinline float AbsFloat(float f) {
    return (f < 0.0f) ? -f : f;
}

void ParseAABBTreeNode(const char* szLine, CAABBNode** ppOutNode) {
    const char* p = SkipWhitespace(szLine);
    CVec3 vMin(0.0f, 0.0f, 0.0f);
    CVec3 vMax(0.0f, 0.0f, 0.0f);
    int nFaceIndex;
    int nSplitPlane;

    int nRead = sscanf(p, "%f %f %f %f %f %f %d %d",
                       &vMin.x, &vMin.y, &vMin.z,
                       &vMax.x, &vMax.y, &vMax.z,
                       &nFaceIndex, &nSplitPlane);

    *ppOutNode = new CAABBNode();
    (*ppOutNode)->m_nFaceIndex = nFaceIndex;
    (*ppOutNode)->m_vMin = vMin;
    (*ppOutNode)->m_vMax = vMax;

    if (nRead == 7) {
        vMin = vMin - CVec3(0.01f, 0.01f, 0.01f);
        vMax = vMax + CVec3(0.01f, 0.01f, 0.01f);
    }

    if ((*ppOutNode)->m_nFaceIndex == -1) {
        const char* szNext = GetNextModelLine();
        ParseAABBTreeNode(szNext, &(*ppOutNode)->m_pLeft);
        szNext = GetNextModelLine();
        ParseAABBTreeNode(szNext, &(*ppOutNode)->m_pRight);
        if (nRead == 7) {
            CAABBNode* pNode = *ppOutNode;
            CVec3 vDiff = (pNode->m_pRight->m_vMax + pNode->m_pRight->m_vMin) - (pNode->m_pLeft->m_vMax + pNode->m_pLeft->m_vMin);

            if (AbsFloat(vDiff.x) > AbsFloat(vDiff.y) && AbsFloat(vDiff.x) > AbsFloat(vDiff.z)) {
                int nAxis = (vDiff.x > 0.0f) ? 0 : 3;
                pNode->m_nSplitPlane = 1 << nAxis;
            } else if (AbsFloat(vDiff.y) > AbsFloat(vDiff.z)) {
                int nAxis = (vDiff.y > 0.0f) ? 1 : 4;
                pNode->m_nSplitPlane = 1 << nAxis;
            } else {
                int nAxis = (vDiff.z > 0.0f) ? 2 : 5;
                pNode->m_nSplitPlane = 1 << nAxis;
            }
        } else {
            (*ppOutNode)->m_nSplitPlane = nSplitPlane;
        }
    }
}
