// Function: je_render_00626090
// Address:  0x00626090 (633 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:10:14.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626090
/*
 * Notes:
 * CAurMeshQuad::UpdatePass performs pass-based initialization for a 2x2 quad mesh part in Aurora_Renderer_D3D9.cpp, caching distance on pass 1 and generating ordered quad vertices, UVs, and triangle normals on pass 0.
 * 
 * Parameters and struct layout (__thiscall, 0x1C-byte frame, ret 0x8):
 * - this (ECX): CAurMeshQuad with COwnerNode* m_pOwner (+0x08, sub-data at +0x64), float m_fCachedDist (+0x38, sentinel bit pattern 0x501502F9 = 1.0e10f), CSourceMeshData* m_pSourceMesh (+0xA8: m_pVerts +0x00, m_pUVs +0x0C, m_pColors +0x3C), m_nStateB4 (+0xB4), int16_t m_nNumVerts (+0xEC), int16_t m_nVersion (+0xEE), Vector3* m_pVerts (+0x120), Vector2* m_pTexCoords (+0x124), and Vector3* m_pNormals (+0x128).
 * - nPass (stack +0x04): pass selector (1 = distance cache, 0 = geometry build); nUnused (stack +0x08).
 * 
 * Algorithm and side effects:
 * On pass 1, if m_fCachedDist equals the sentinel 0x501502F9, computes and caches distance via ComputeDistance(m_pOwner->m_pData64, this). On pass 0, returns if m_nNumVerts > 0; if HasSpecialQuad() is false, calls FinalizeGeometry() and returns. Otherwise runs PrepareQuad() and ResetQuad(), sets m_nNumVerts = 4, allocates 4-element arrays for m_pVerts, m_pNormals, and m_pTexCoords, and increments m_nVersion. For each corner i in 0..3, scans m_pSourceMesh->m_pColors until (int)(color.x * 255.0f + 0.5f) == i, copying matching UV and XYZ coordinates. Next computes per-vertex normals over the 2x2 grid via ComputeTriangleNormal(&m_pVerts[nA], &m_pVerts[nB], &m_pVerts[nC]), clears m_nStateB4, and calls FinalizeGeometry().
 * 
 * Codegen notes:
 * Compiled with /G7 inline x87 truncation (fnstcw/or ah, 0xC/fldcw/fistp/fldcw). Using nA / 2 == 1 with separate local indices nB = nA + 2 and nC = nA + 1 prevents address-base CSE and matches the exact cdq/sub/sar signed division and (ebx, ebp, ecx) register assignment.
 */

#include "je_common.h"

struct COwnerNode {
    uint8_t m_pad00[0x64];
    void* m_pData64; // +0x64
};

struct CSourceMeshData {
    Vector3* m_pVerts;  // +0x00
    uint8_t m_pad04[0x08];
    Vector3* m_pUVs;    // +0x0C
    uint8_t m_pad10[0x2C];
    Vector3* m_pColors; // +0x3C
};

extern "C" {
Vector3 ComputeTriangleNormal(const Vector3* pA, const Vector3* pB, const Vector3* pC);
}

struct CAurMeshQuad {
    uint8_t m_pad00[0x08];
    COwnerNode* m_pOwner;           // +0x08
    uint8_t m_pad0C[0x2C];
    union {
        float m_fCachedDist;        // +0x38
        uint32_t m_nCachedDistBits;
    };
    uint8_t m_pad3C[0x6C];
    CSourceMeshData* m_pSourceMesh; // +0xA8
    uint8_t m_padAC[0x08];
    uint32_t m_nStateB4;            // +0xB4
    uint8_t m_padB8[0x34];
    int16_t m_nNumVerts;            // +0xEC
    int16_t m_nVersion;             // +0xEE
    uint8_t m_padF0[0x30];
    Vector3* m_pVerts;              // +0x120
    Vector2* m_pTexCoords;          // +0x124
    Vector3* m_pNormals;            // +0x128

    float ComputeDistance(void* pData, CAurMeshQuad* pSelf);
    bool HasSpecialQuad();
    void FinalizeGeometry();
    void PrepareQuad();
    void ResetQuad();
    void UpdatePass(int nPass, int nUnused);
};

void CAurMeshQuad::UpdatePass(int nPass, int nUnused) {
    if (nPass == 1) {
        if (m_nCachedDistBits == 0x501502f9) {
            m_fCachedDist = ComputeDistance(m_pOwner->m_pData64, this);
        }
        return;
    }

    if (nPass != 0) {
        return;
    }

    if (m_nNumVerts > 0) {
        return;
    }

    if (!HasSpecialQuad()) {
        FinalizeGeometry();
        return;
    }

    PrepareQuad();
    ResetQuad();

    m_nNumVerts = 4;
    m_pVerts = new Vector3[4];
    m_pNormals = new Vector3[m_nNumVerts];
    m_pTexCoords = new Vector2[m_nNumVerts];
    m_nVersion++;

    for (int i = 0; i < 4; i++) {
        int j = 0;
        while ((int)(m_pSourceMesh->m_pColors[j].x * 255.0f + 0.5f) != i) {
            j++;
        }
        m_pTexCoords[i].x = m_pSourceMesh->m_pUVs[j].x;
        m_pTexCoords[i].y = m_pSourceMesh->m_pUVs[j].y;
        m_pVerts[i].x = m_pSourceMesh->m_pVerts[j].x;
        m_pVerts[i].y = m_pSourceMesh->m_pVerts[j].y;
        m_pVerts[i].z = m_pSourceMesh->m_pVerts[j].z;
    }

    for (int i = 0; i < 4; i++) {
        int nA = i;
        if (nA / 2 == 1) {
            nA -= 2;
        }
        if (nA % 2 == 1) {
            nA -= 1;
        }
        int nB = nA + 2;
        int nC = nA + 1;
        Vector3 vNorm = ComputeTriangleNormal(&m_pVerts[nA], &m_pVerts[nB], &m_pVerts[nC]);
        m_pNormals[i].x = vNorm.x;
        m_pNormals[i].y = vNorm.y;
        m_pNormals[i].z = vNorm.z;
    }

    m_nStateB4 = 0;
    FinalizeGeometry();
}
