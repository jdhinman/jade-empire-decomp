// Function: je_render_0062f3a0
// Address:  0x0062f3a0 (427 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:25:20.295Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f3a0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 mesh builder (`CAurMesh::UpdateVertexFormat` in `Aurora_Renderer_D3D9.cpp`). Recomputes a mesh's interleaved vertex declaration bitmask, per-attribute byte offsets (position, normal, optional vertex color, up to 4 UV channels, optional 36-byte tangent basis, bone weights/indices), and total vertex stride.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CAurMesh*` in `ecx` (preserved in `esi`); `(int bDynamicOnly, int nParam)` on stack (`ret 0x8`).
 * - `+0xa8` (`m_pGeomData`): geometry descriptor (`+0x4c` = `m_nColorCount`, `+0x90` = `m_ppMaterials`, material `+0x58` = `m_nTexCoordMask` bits `0..3`).
 * - `+0xb4` (`m_nVertexStride`), `+0xb8` (`m_nVertexFlags`), `+0xbc` (`m_nPosOffset` = 0), `+0xc0` (`m_nNormalOffset` = 12), `+0xc8..+0xd4` (UV0..UV3 offsets), `+0xd8` (`m_nTangentOffset`), `+0xe8` (`m_nColorOffset`).
 * - `+0xec` (`m_nLockCount`, `short`), `+0xee` (`m_nTexCoordCount`, `short`), `+0xf4` (`m_pSkinHelper`, queried via `HasTangentBasis()` `0x5f4810`).
 * - `+0x120` (`m_oBufferState`, valid flag at `+0x124`), `+0x12c` (`m_nBoneWeightOffset`), `+0x130` (`m_nBoneIndexOffset`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `BeginMeshUpdate(bDynamicOnly, nParam)` (`0x61dd40`). If `bDynamicOnly != 0`, delegates to `RebuildDynamicMesh(nParam)` (`0x62e120`) when `m_oBufferState.m_nBufferValid != 0` and returns.
 * 2. When `bDynamicOnly == 0`: skips if `m_nLockCount > 0`. If `ValidateMeshData()` (`0x621e20`) fails, releases buffers (`0x5a1f00`), clears `m_nBufferValid`, finalizes (`0x624810`), and returns.
 * 3. Otherwise prepares geometry (`0x625960`), normals (`0x6247a0`), bounds (`0x626c70`), resets vertex layout (`0x61dd70`), and accumulates flags/offsets sequentially (position 12B, normal 12B, optional color 4B flag `0x800`, 4 UV sets 8B each flags `0x2..0x10`, optional tangent basis 36B flag `0x80`, bone weights 16B, bone indices 8B).
 * 4. Stores `m_nVertexStride`, builds tangent basis (`0x621090`) if flagged, and calls `FinalizeMeshUpdate()`.
 * 
 * Modding & Codegen Notes:
 * Defines the exact runtime D3D9 vertex layout for skinned Aurora meshes; custom model exporters must match the `m_nTexCoordMask` bits (`0x1..0x8`) and `m_nColorCount` rules.
 */

struct CMeshMaterialData {
    unsigned char m_pad00[0x58];
    unsigned char m_nTexCoordMask;
};

struct CMeshGeometryData {
    unsigned char m_pad00[0x4C];
    int m_nColorCount;
    unsigned char m_pad50[0x40];
    CMeshMaterialData** m_ppMaterials;
};

class CMeshSkinHelper {
public:
    bool HasTangentBasis();
};

class CMeshBufferState {
public:
    int m_nField00;
    int m_nBufferValid;

    void ReleaseBuffers(int bFlag);
    void ResetBuffers() {
        ReleaseBuffers(0);
        m_nBufferValid = 0;
    }
};

class CAurMesh {
public:
    unsigned char m_pad00[0xA8];
    CMeshGeometryData* m_pGeomData;
    unsigned char m_padAC[8];
    int m_nVertexStride;
    unsigned int m_nVertexFlags;
    int m_nPosOffset;
    int m_nNormalOffset;
    unsigned char m_padC4[4];
    int m_nTex0Offset;
    int m_nTex1Offset;
    int m_nTex2Offset;
    int m_nTex3Offset;
    int m_nTangentOffset;
    unsigned char m_padDC[0xC];
    int m_nColorOffset;
    short m_nLockCount;
    short m_nTexCoordCount;
    unsigned char m_padF0[4];
    CMeshSkinHelper* m_pSkinHelper;
    unsigned char m_padF8[0x28];
    CMeshBufferState m_oBufferState;
    unsigned char m_pad128[4];
    int m_nBoneWeightOffset;
    int m_nBoneIndexOffset;

    void BeginMeshUpdate(int bReset, int nParam);
    bool ValidateMeshData();
    void FinalizeMeshUpdate();
    void PrepareGeometry();
    void UpdateNormals();
    void UpdateBounds();
    void ResetVertexLayout();
    void BuildTangentBasis();
    void RebuildDynamicMesh(int nParam);
    void UpdateVertexFormat(int bDynamicOnly, int nParam);
};

void CAurMesh::UpdateVertexFormat(int bDynamicOnly, int nParam) {
    BeginMeshUpdate(bDynamicOnly, nParam);
    if (bDynamicOnly == 0) {
        if (m_nLockCount > 0) {
            return;
        }
        if (!ValidateMeshData()) {
            m_oBufferState.ResetBuffers();
            FinalizeMeshUpdate();
            return;
        }
        int bHasTangents = 0;
        PrepareGeometry();
        UpdateNormals();
        UpdateBounds();
        ResetVertexLayout();
        CMeshGeometryData* pGeom = m_pGeomData;
        CMeshMaterialData* pMat = *pGeom->m_ppMaterials;
        m_nVertexFlags |= 0x21;
        m_nPosOffset = 0;
        m_nNormalOffset = 12;
        int nOffset = 24;
        if (pGeom->m_nColorCount > 0) {
            m_nVertexFlags |= 0x800;
            m_nColorOffset = nOffset;
            nOffset = 28;
        }
        if (pMat->m_nTexCoordMask & 1) {
            m_nTexCoordCount++;
            m_nVertexFlags |= 2;
            m_nTex0Offset = nOffset;
            nOffset += 8;
        }
        if (pMat->m_nTexCoordMask & 2) {
            m_nTexCoordCount++;
            m_nVertexFlags |= 4;
            m_nTex1Offset = nOffset;
            nOffset += 8;
        }
        if (pMat->m_nTexCoordMask & 4) {
            m_nTexCoordCount++;
            m_nVertexFlags |= 8;
            m_nTex2Offset = nOffset;
            nOffset += 8;
        }
        if (pMat->m_nTexCoordMask & 8) {
            m_nTexCoordCount++;
            m_nVertexFlags |= 16;
            m_nTex3Offset = nOffset;
            nOffset += 8;
        }
        if (m_pSkinHelper != 0 && m_pSkinHelper->HasTangentBasis()) {
            m_nVertexFlags |= 0x80;
            m_nTangentOffset = nOffset;
            bHasTangents = 1;
            nOffset += 36;
        }
        m_nBoneWeightOffset = nOffset;
        nOffset += 16;
        m_nBoneIndexOffset = nOffset;
        nOffset += 8;
        m_nVertexStride = nOffset;
        if (bHasTangents != 0) {
            BuildTangentBasis();
        }
        FinalizeMeshUpdate();
    } else if (m_oBufferState.m_nBufferValid != 0) {
        RebuildDynamicMesh(nParam);
    }
}
