// Function: je_ai_004df1d0
// Address:  0x004df1d0 (629 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:57.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004df1d0
/*
 * Notes:
 * CAIPathingWalkMesh::sub_004df1d0 (AI_Pathing_WalkMesh.cpp) deserializes walkmesh AI pathing state from a GFF resource struct (CResGFF / CResStruct) and computes a deterministic AI pathing timer stagger from the owning actor's object ID.
 * 
 * Purpose & Stagger Algorithm:
 * Before reading serialized GFF fields, the function reads m_pOwner->m_idObject (CGameObject offset +0x08) and extracts two bitfields selected by the global object-ID format flag (g_nObjIdFlag). The first 8-bit field is converted into a van der Corput (bit-reversed) stagger over a 6000 ms (0x1770) period via an 8-iteration loop accumulating ((nBits & 1) * 6000) >> i for i = 1..8, added to m_nTimer (+0x30). A second bitfield is then extracted from m_pOwner->m_idObject and scaled by (nBits2 * 23) >> 4 (sub-dividing the 23 ms bucket = 6000 >> 8) and added to m_nTimer (+0x30). This distributes AI pathing updates evenly across frames when actors are loaded.
 * 
 * Struct Layout (CAIPathingWalkMesh):
 * - +0x00: CGameObject* m_pOwner (m_idObject at +0x08)
 * - +0x04: int32_t m_nField04 (ReadFieldINT, defaults to current m_nField04)
 * - +0x08: int32_t m_nField08 (ReadFieldINT, default 5)
 * - +0x0C: uint32_t m_nField0C (ReadFieldDWORD, default 0)
 * - +0x24: uint32_t m_nField24 (ReadFieldDWORD, default 0)
 * - +0x28: uint32_t m_nField28 (ReadFieldDWORD, default 0)
 * - +0x2C: uint32_t m_nField2C (ReadFieldDWORD, defaults to current m_nField2C)
 * - +0x30: uint32_t m_nTimer (ReadFieldDWORD, defaults to newly staggered m_nTimer)
 * - +0x54: uint32_t m_nField54 (ReadFieldDWORD, default g_nObjectInvalid; 0 normalized to g_nObjectInvalid)
 * - +0x58: uint32_t m_nField58 (ReadFieldDWORD, default 0)
 * - +0x10C: uint32_t m_nField10C (ReadFieldBYTE zero-extended, default 0)
 * 
 * ABI, Codegen & Edge Cases:
 * Uses __thiscall member ABI with two pointer stack arguments (ret 0x8) and an 8-byte local stack frame (bSuccess initialized to 1 at -0x4 and CResStruct localStruct initialized to -1 at -0x8). Mutating nBits in place with a separate nShift variable keeps the object ID in eax for direct memory-operand bitwise AND and tail-merged shr eax, cl. Writing the 8-step stagger as for (int i = 1; i <= 8; ++i) lets MSVC 2003 (/O2 /Ob2) fully unroll the loop and emit the exact register/scheduling sequence for iterations 7 and 8 (add eax, ecx; add eax, edi). If GetStructFromStruct fails to find the nested child struct, localStruct falls back to copying *pParentStruct (supporting legacy/flat GFF layouts). Any 0 value read for m_nField54 is sanitized to g_nObjectInvalid. Finally, LoadSubData (je_ai_004dd6c0) loads nested pathing sub-data and the function returns 1.
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nID;
    CResStruct() : m_nID(-1) {}
};

struct CResGFF {
    int32_t GetStructFromStruct(CResStruct* pDest, CResStruct* pSrc, const char* szField);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint32_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, int32_t nDefault);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint8_t nDefault);
};

struct CGameObject {
    uint32_t pad00[2];
    uint32_t m_idObject;
};

extern uint32_t g_nObjIdFlag;
extern uint32_t g_nObjIdMask1A;
extern uint32_t g_nObjIdShift1A;
extern uint32_t g_nObjIdMask1B;
extern uint32_t g_nObjIdShift1B;
extern uint32_t g_nObjIdMask2A;
extern uint32_t g_nObjIdShift2A;
extern uint32_t g_nObjIdMask2B;
extern uint32_t g_nObjIdShift2B;
extern uint32_t g_nObjectInvalid;

struct CAIPathingWalkMesh {
    CGameObject* m_pOwner;
    int32_t m_nField04;
    int32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t pad10[5];
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2C;
    uint32_t m_nTimer;
    uint32_t pad34[8];
    uint32_t m_nField54;
    uint32_t m_nField58;
    uint32_t pad5C[44];
    uint32_t m_nField10C;

    void LoadSubData(CResGFF* pResGFF, CResStruct* pStruct);
    int32_t sub_004df1d0(CResGFF* pResGFF, CResStruct* pParentStruct);
};

int32_t CAIPathingWalkMesh::sub_004df1d0(CResGFF* pResGFF, CResStruct* pParentStruct) {
    int32_t bSuccess = 1;
    CResStruct localStruct;

    uint32_t nBits = m_pOwner->m_idObject;
    uint32_t nShift;
    if (nBits & g_nObjIdFlag) {
        nBits &= g_nObjIdMask1A;
        nShift = g_nObjIdShift1A;
    } else {
        nBits &= g_nObjIdMask1B;
        nShift = g_nObjIdShift1B;
    }
    nBits >>= nShift;

    uint32_t nStagger = 0;
    for (int i = 1; i <= 8; ++i) {
        nStagger += ((nBits & 1) * 6000) >> i;
        nBits >>= 1;
    }
    m_nTimer += nStagger;

    uint32_t nBits2 = m_pOwner->m_idObject;
    if (nBits2 & g_nObjIdFlag) {
        nBits2 &= g_nObjIdMask2A;
        nShift = g_nObjIdShift2A;
    } else {
        nBits2 &= g_nObjIdMask2B;
        nShift = g_nObjIdShift2B;
    }
    nBits2 >>= nShift;
    m_nTimer += (nBits2 * 23) >> 4;

    if (!pResGFF->GetStructFromStruct(&localStruct, pParentStruct, "Pathing")) {
        localStruct = *pParentStruct;
    }

    m_nField0C = pResGFF->ReadFieldDWORD(&localStruct, "Field0C", &bSuccess, 0);
    m_nField58 = pResGFF->ReadFieldDWORD(&localStruct, "Field58", &bSuccess, 0);
    m_nField04 = pResGFF->ReadFieldINT(&localStruct, "Field04", &bSuccess, m_nField04);
    m_nField08 = pResGFF->ReadFieldINT(&localStruct, "Field08", &bSuccess, 5);
    m_nField24 = pResGFF->ReadFieldDWORD(&localStruct, "Field24", &bSuccess, 0);
    m_nField28 = pResGFF->ReadFieldDWORD(&localStruct, "Field28", &bSuccess, 0);
    m_nField2C = pResGFF->ReadFieldDWORD(&localStruct, "Field2C", &bSuccess, m_nField2C);
    m_nTimer = pResGFF->ReadFieldDWORD(&localStruct, "Field30", &bSuccess, m_nTimer);
    m_nField54 = pResGFF->ReadFieldDWORD(&localStruct, "Field54", &bSuccess, g_nObjectInvalid);
    if (m_nField54 == 0) {
        m_nField54 = g_nObjectInvalid;
    }
    m_nField10C = pResGFF->ReadFieldBYTE(&localStruct, "Field10C", &bSuccess, 0);
    LoadSubData(pResGFF, &localStruct);
    return 1;
}
