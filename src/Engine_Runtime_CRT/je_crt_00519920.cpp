// Function: je_crt_00519920
// Address:  0x00519920 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:13.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519920
/*
 * Notes:
 * sub_00519920 (je_crt_00519920, 81 bytes in Engine_Runtime_CRT.cpp) is a __stdcall helper taking one struct pointer (pNode at [esp+0x8], ret 0x4) and returning the assigned 32-bit ID in EAX. Struct layout: +0x04 is a float threshold/timer (if <= 0.0f, reset to -1.0f [0xbf800000] and clear +0x14 to 0); +0x1c holds an existing ID (if 0, allocate via post-increment of global counter g_nNextId). It then invokes global singleton g_pRegistry->__thiscall(pNode, nId) (callee je_crt_0051ae50, ecx=g_pRegistry), stores nId at +0x2c, and returns nId. Using the ternary expression pNode->m_nId ? pNode->m_nId : g_nNextId++ matches MSVC register coloring (esi=pNode, edi=nId) and the interleaved push edi / fld [esi+0x4] / fcomp 0.0f (test ah, 0x41; jp) sequence. Edge cases: NaN at +0x04 jumps past the reset; non-zero +0x1c skips incrementing g_nNextId but still calls je_crt_0051ae50 and updates +0x2c.
 */

#include "je_common.h"

struct CResourceNode {
    uint32_t m_unk00;
    float m_fValue;
    uint32_t m_unk08;
    uint32_t m_unk0c;
    uint32_t m_unk10;
    int32_t m_nFlags;
    uint32_t m_unk18;
    int32_t m_nId;
    uint32_t m_unk20;
    uint32_t m_unk24;
    uint32_t m_unk28;
    int32_t m_nAssignedId;
};

struct CNodeRegistry {
    void Register(CResourceNode* pNode, int32_t nId);
};

extern int32_t g_nNextId;
extern CNodeRegistry* g_pRegistry;

int32_t __stdcall RegisterResourceNode(CResourceNode* pNode) {
    if (pNode->m_fValue <= 0.0f) {
        pNode->m_fValue = -1.0f;
        pNode->m_nFlags = 0;
    }
    int32_t nId = pNode->m_nId ? pNode->m_nId : g_nNextId++;
    g_pRegistry->Register(pNode, nId);
    pNode->m_nAssignedId = nId;
    return nId;
}
