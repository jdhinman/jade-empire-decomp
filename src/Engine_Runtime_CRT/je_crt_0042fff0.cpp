// Function: je_crt_0042fff0
// Address:  0x0042fff0 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:48:31.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042fff0
/*
 * Notes:
 * Role & Subsystem:
 * CWalkMeshNode::InitFromMeshResource (VA 0x0042fff0, 256 bytes, Engine_Runtime_CRT.cpp) initializes a walkmesh/collision node's cached vertex count, bounding-box vectors, center position, and resolved geometry data pointer from a `CModelMeshResource` header using five null-safe inline accessors.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CWalkMeshNode*`): destination node storing `uint32_t m_nVertexCount` (`+0x04`), `CVector3 m_vCenter` (`+0x2c`), `int32_t m_bInitialized` (`+0x68`), `uint32_t m_nDataAddress` (`+0x70`), `CVector3 m_vBoundsMin` (`+0x74`), and `CVector3 m_vBoundsMax` (`+0x80`).
 * - `pRes` (`CModelMeshResource*`, `[esp+0x4]`): resource wrapper containing `uint32_t m_nBaseAddress` at `+0x30` and `SModelMeshHeader* m_pHeader` at `+0x34`.
 * - `SModelMeshHeader`: holds `uint32_t m_nVertexCount` (`+0x08`), `CVector3 m_vBoundsMin` (`+0x0c`), `CVector3 m_vBoundsMax` (`+0x18`), `CVector3 m_vCenter` (`+0x3c`), and `uint32_t m_nDataOffset` (`+0x58`).
 * 
 * Algorithm & Side Effects:
 * Marks `m_bInitialized = 1`, then populates `m_nVertexCount`, `m_vBoundsMin`, `m_vBoundsMax`, `m_vCenter`, and `m_nDataAddress` via five inline null-checked ternary getters on `pRes`. Whenever `pRes->m_pHeader` is null, scalar fields fall back to `0` and `CVector3` fields fall back to a default-constructed zero vector `(0.0f, 0.0f, 0.0f)`. When `m_pHeader` is non-null, `m_nDataAddress` is resolved as `m_pHeader->m_nDataOffset + pRes->m_nBaseAddress`. Always returns `1`.
 * 
 * Edge Cases & Codegen Details:
 * Because `m_pHeader` is re-checked independently inside each inlined ternary getter and `CVector3`'s default constructor writes three zero dwords into a shared `0xc`-byte stack temporary (`sub esp, 0xc`), MSVC 7.1 emits five sequential `test edx, edx` checks, shrink-wraps `push esi; push edi` around the three 12-byte vector copies, and emits two tail-duplicated `ret 0x4` epilogues for the final null check.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct SModelMeshHeader {
    uint8_t  m_pad00[0x08];
    uint32_t m_nVertexCount;
    CVector3 m_vBoundsMin;
    CVector3 m_vBoundsMax;
    uint8_t  m_pad24[0x18];
    CVector3 m_vCenter;
    uint8_t  m_pad48[0x10];
    uint32_t m_nDataOffset;
};

struct CModelMeshResource {
    uint8_t           m_pad00[0x30];
    uint32_t          m_nBaseAddress;
    SModelMeshHeader* m_pHeader;

    uint32_t GetVertexCount() const {
        return m_pHeader ? m_pHeader->m_nVertexCount : 0;
    }

    CVector3 GetBoundsMin() const {
        return m_pHeader ? m_pHeader->m_vBoundsMin : CVector3();
    }

    CVector3 GetBoundsMax() const {
        return m_pHeader ? m_pHeader->m_vBoundsMax : CVector3();
    }

    CVector3 GetCenter() const {
        return m_pHeader ? m_pHeader->m_vCenter : CVector3();
    }

    uint32_t GetDataAddress() const {
        return m_pHeader ? (m_pHeader->m_nDataOffset + m_nBaseAddress) : 0;
    }
};

struct CWalkMeshNode {
    uint8_t  m_pad00[0x04];
    uint32_t m_nVertexCount;
    uint8_t  m_pad08[0x24];
    CVector3 m_vCenter;
    uint8_t  m_pad38[0x30];
    int32_t  m_bInitialized;
    uint8_t  m_pad6C[0x04];
    uint32_t m_nDataAddress;
    CVector3 m_vBoundsMin;
    CVector3 m_vBoundsMax;

    int32_t InitFromMeshResource(CModelMeshResource* pRes);
};

int32_t CWalkMeshNode::InitFromMeshResource(CModelMeshResource* pRes) {
    m_bInitialized = 1;
    m_nVertexCount = pRes->GetVertexCount();
    m_vBoundsMin = pRes->GetBoundsMin();
    m_vBoundsMax = pRes->GetBoundsMax();
    m_vCenter = pRes->GetCenter();
    m_nDataAddress = pRes->GetDataAddress();
    return 1;
}
