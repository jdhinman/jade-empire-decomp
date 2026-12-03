// Function: je_ai_00444e60
// Address:  0x00444e60 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:15.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00444e60
/*
 * Notes:
 * Clean C++ __thiscall method in AI_Pathing_WalkMesh.cpp (VA 0x00444e60, 81 bytes, ret 0x8). Purpose: queries an indexed walkmesh/pathing entry and delegates a lookup through its path manager and embedded resource subobject. Struct layout and offsets: CWalkMesh holds CWalkMeshData* at +0x0C; CWalkMeshData stores an array pointer CWalkMeshEntry* at +0x4C and an unsigned element count at +0x50, where each CWalkMeshEntry is 0xBC (188) bytes (computed as 3*idx*16 - idx = 47*idx, doubled twice) with CWalkMeshSubObj* at +0x00. CWalkMeshSubObj stores CPathMgr* at +0x0C, and CPathMgr::sub_0046a570(arg1) returns a CPathMidObj* whose embedded subobject at +0x54 exposes sub_00654ea0(). ABI and codegen rationale: calling bool HasEntry(idx) followed by ternary GetEntry(idx) reproduces the exact bounds check (unsigned jae), direct memory null check (cmp DWORD PTR [eax+esi], 0) with CSE of 188*idx across the second bounds check, and null fallback path; caching pMgr and pMid in locals and addressing &pMid->m_bytes[0x54] reproduces the exact mov eax,[eax+0xc] / mov ecx,eax sequence and lea ecx,[eax+0x54]. Edge cases: returns 0 immediately if idx >= m_nEntries or if the entry's subobject pointer at +0x00 is null; assumes m_pData (+0x0C), m_pMgr (+0x0C), and the result of sub_0046a570 are non-null once HasEntry(idx) succeeds.
 */

#include "je_common.h"

struct CPathInner54 {
    int32_t sub_00654ea0();
};

struct CPathMidObj {
    uint8_t m_bytes[0x54];
    CPathInner54 m_inner;
};

struct CPathMgr {
    CPathMidObj* sub_0046a570(uint32_t arg1);
};

struct CWalkMeshSubObj {
    uint8_t m_pad[0xc];
    CPathMgr* m_pMgr;
};

struct CWalkMeshEntry {
    CWalkMeshSubObj* m_pSubObj;
    uint8_t m_pad[0xBC - 4];
};

struct CWalkMeshData {
    uint8_t m_pad[0x4c];
    CWalkMeshEntry* m_pEntries;
    uint32_t m_nEntries;

    bool HasEntry(uint32_t idx) const {
        return idx < m_nEntries && m_pEntries[idx].m_pSubObj != 0;
    }
    CWalkMeshSubObj* GetEntry(uint32_t idx) const {
        return (idx < m_nEntries) ? m_pEntries[idx].m_pSubObj : 0;
    }
};

class CWalkMesh {
public:
    uint8_t m_pad[0xc];
    CWalkMeshData* m_pData;
    int32_t sub_00444e60(uint32_t arg1, uint32_t idx);
};

int32_t CWalkMesh::sub_00444e60(uint32_t arg1, uint32_t idx) {
    if (m_pData->HasEntry(idx)) {
        CPathMgr* pMgr = m_pData->GetEntry(idx)->m_pMgr;
        CPathMidObj* pMid = pMgr->sub_0046a570(arg1);
        return ((CPathInner54*)&pMid->m_bytes[0x54])->sub_00654ea0();
    }
    return 0;
}
