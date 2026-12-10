// Function: je_render_0061de30
// Address:  0x0061de30 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:20:53.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061de30
/*
 * Notes:
 * CAurMeshBuilder::AreVerticesEquivalent (Aurora renderer / mesh vertex welding & deduplication subsystem) tests whether two mesh vertices at indices nIdxA and nIdxB match within a squared epsilon of 1.0e-6f across positions, optional normals, and optional scalar weights.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAurMeshBuilder instance containing SMeshVertexData* m_pMeshData at +0xA8.
 *   - SMeshVertexData: +0x00 Vector* m_pPositions, +0x3C Vector* m_pNormals, +0x40 int32_t m_nNumNormals, +0x48 float* m_pWeights, +0x4C int32_t m_nNumWeights.
 * - nIdxA ([esp+0x8]), nIdxB ([esp+0x14] after pushes): vertex indices to compare (callee cleans 8 bytes via ret 0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Computes the 3D position difference between m_pPositions[nIdxA] and m_pPositions[nIdxB] and checks whether its squared Euclidean distance is strictly less than 1.0e-6f (0x358637BD); returns false otherwise.
 * 2. If m_nNumNormals is non-zero, calls AreVectorsClose(&m_pNormals[nIdxA], &m_pNormals[nIdxB]) (0x61D410) and returns false if they do not match.
 * 3. If m_nNumWeights is non-zero, computes fDiff = m_pWeights[nIdxB] - m_pWeights[nIdxA] and returns false unless fDiff * fDiff < 1.0e-6f.
 * 4. Returns true if all present attributes match within tolerance. Pure read-only predicate.
 * 
 * Compiler Codegen Notes:
 * An inline IsPositionClose helper produces test ah, 0x5; jnp for !(distSq < 1e-6f), and caching SMeshVertexData* pData = m_pMeshData after the position guard for the two count checks shrink-wraps push ebp at L40, keeps (nIdxA, nIdxB, pData) colored as (ebx, edi, ebp), and produces the exact CSE mov eax, ebp; mov eax, [eax+0x3C] before AreVectorsClose.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

inline bool IsPositionClose(const Vector& a, const Vector& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return (dz * dz + dy * dy + dx * dx) < 1.0e-6f;
}

extern "C" bool AreVectorsClose(const Vector* pA, const Vector* pB);

struct SMeshVertexData {
    Vector* m_pPositions;
    uint8_t m_pad04[0x38];
    Vector* m_pNormals;
    int32_t m_nNumNormals;
    uint8_t m_pad44[0x04];
    float* m_pWeights;
    int32_t m_nNumWeights;
};

class CAurMeshBuilder {
public:
    uint8_t m_pad00[0xA8];
    SMeshVertexData* m_pMeshData;

    bool AreVerticesEquivalent(int32_t nIdxA, int32_t nIdxB);
};

bool CAurMeshBuilder::AreVerticesEquivalent(int32_t nIdxA, int32_t nIdxB) {
    if (!IsPositionClose(m_pMeshData->m_pPositions[nIdxA], m_pMeshData->m_pPositions[nIdxB])) {
        return false;
    }

    SMeshVertexData* pData = m_pMeshData;
    if (pData->m_nNumNormals) {
        if (!AreVectorsClose(&m_pMeshData->m_pNormals[nIdxA], &m_pMeshData->m_pNormals[nIdxB])) {
            return false;
        }
    }

    if (pData->m_nNumWeights) {
        float fDiff = m_pMeshData->m_pWeights[nIdxB] - m_pMeshData->m_pWeights[nIdxA];
        if (!(fDiff * fDiff < 1.0e-6f)) {
            return false;
        }
    }

    return true;
}
