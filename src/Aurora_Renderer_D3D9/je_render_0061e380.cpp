// Function: je_render_0061e380
// Address:  0x0061e380 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:34:16.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e380
/*
 * Notes:
 * Subsystem & Role:
 * Aurora D3D9 renderer skin-mesh validation method (`CAurPartSkinMesh::ValidateSkinVertexCount`). Validates the base mesh geometry and ensures that the skin's bone-weight entry count matches the vertex table's vertex count, formatting a diagnostic message into a stack buffer if they disagree.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CAurPartSkinMesh` part instance.
 * - `+0x08`: `m_pModelHeader` (`CModelHeader*`); the model name C-string resides at `m_pModelHeader + 0x08`.
 * - `+0xA8`: `m_pVertexTable` (`CSkinVertexTable*`); `m_nVertexCount` resides at `m_pVertexTable + 0x04`.
 * - `+0x124`: `m_nBoneWeightCount` (32-bit integer compared against `m_pVertexTable->m_nVertexCount`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `ValidateBaseMesh()` (`0x61E200`). If it returns `false`, returns `false`.
 * 2. Compares `m_nBoneWeightCount` against `m_pVertexTable->m_nVertexCount`.
 * 3. On mismatch, calls `GetPartName()` (`0x5AB360`) and formats `"Skin %s on model %s does not have the same number of ..."` into a 256-byte local buffer via `sprintf` (the release build discards the formatted string after any debug-only logging macro compiles out), then returns `false`.
 * 4. Otherwise returns `true`.
 * 
 * Compiler Codegen Details:
 * - The 256-byte `char szMessage[256]` triggers MSVC `/GS` stack-cookie protection (`sub esp, 0x104` with `__security_cookie` stored at `[esp+0x104]` and verified via `__security_check_cookie` on both `false` and `true` return paths).
 */

extern "C" {
    int sprintf(char* pszBuffer, const char* pszFormat, ...);
}

struct CModelHeader {
    unsigned char m_pad00[0x08];
    char m_szName[32];
};

struct CSkinVertexTable {
    unsigned char m_pad00[0x04];
    int m_nVertexCount;
};

class CAurPartSkinMesh {
public:
    unsigned char m_pad00[0x08];
    CModelHeader* m_pModelHeader;
    unsigned char m_pad0C[0x9C];
    CSkinVertexTable* m_pVertexTable;
    unsigned char m_padAC[0x78];
    int m_nBoneWeightCount;

    bool ValidateBaseMesh();
    const char* GetPartName();
    bool ValidateSkinVertexCount();
};

bool CAurPartSkinMesh::ValidateSkinVertexCount() {
    if (!ValidateBaseMesh()) {
        return false;
    }
    if (m_nBoneWeightCount != m_pVertexTable->m_nVertexCount) {
        char szMessage[256];
        sprintf(szMessage, "Skin %s on model %s does not have the same number of vertices and weights",
                GetPartName(), m_pModelHeader->m_szName);
        return false;
    }
    return true;
}
