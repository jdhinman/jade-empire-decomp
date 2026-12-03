// Function: je_res_00664fe0
// Address:  0x00664fe0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:46.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664fe0
/*
 * Notes:
 * Purpose: CResourceScripting::sub_00664fe0 (Resource_Scripting.cpp) resolves a scaled resource/script slot offset (in 64-byte or 512-byte units) from an indexed entry in a resource table object. Struct Offsets: arg1 (SubObj* pObj) has int32_t* m_pTable at +0x50 and int32_t m_bDirect at +0x54; this (CResourceScripting*) has SubObj* m_pSub at +0x228, whose own m_pTable is also at +0x50. ABI & Codegen: __thiscall member function taking two 32-bit stack arguments (ret 0x8). Because this->m_pSub is only needed when m_bDirect == 0, MSVC defers loading [ecx+0x228] past the je branch, freeing ecx to hold nIndex in the fast path. Signed division and remainder by 8 emit cdq/and/add/sar and 0x80000007 mask with negative fixup, folded into lea eax, [esi+eax*8+8] and shl eax, 6. Edge Cases: Neither pObj, m_pSub, nor array bounds on nIndex or nVal/8 are checked; negative nVal values use C signed truncation toward zero.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad0[0x50];
    int32_t* m_pTable;
    int32_t m_bDirect;
};

struct CResourceScripting {
    uint8_t pad0[0x228];
    SubObj* m_pSub;

    int32_t sub_00664fe0(SubObj* pObj, int32_t nIndex);
};

int32_t CResourceScripting::sub_00664fe0(SubObj* pObj, int32_t nIndex) {
    if (pObj->m_bDirect != 0) {
        return (pObj->m_pTable[nIndex] + 1) << 9;
    }
    int32_t nVal = pObj->m_pTable[nIndex];
    return ((m_pSub->m_pTable[nVal / 8] + 1) * 8 + (nVal % 8)) << 6;
}
