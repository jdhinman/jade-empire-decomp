// Function: je_crt_00470e10
// Address:  0x00470e10 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:45:49.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470e10
/*
 * Notes:
 * Role & Subsystem: Four-output accessor method in Engine_Runtime_CRT.cpp (VA 0x00470E10, 47 bytes). Exports a node's 32-bit type/identifier and 8-byte 2D coordinate/pair payload via output pointers while resetting two auxiliary output index/handle parameters to the invalid sentinel -1 (0xFFFFFFFF).
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, callee cleans 16 bytes via ret 0x10) with four pointer/reference output parameters: int32* pOutNodeType ([esp+0x4]), Vector2* pOutPosition ([esp+0x8]), int32* pOutPrevIndex ([esp+0xC]), and int32* pOutNextIndex ([esp+0x10]). The owning object stores m_nNodeType at offset +0x0C and the 8-byte Vector2 (or 2-dword pair) m_vPosition at offsets +0x10 and +0x14.
 * 
 * Algorithm, Side Effects & Edge Cases: Pure read-only query on `this` with four direct memory writes to the caller-supplied output pointers: `*pOutNodeType = m_nNodeType`, `*pOutPosition = m_vPosition`, `*pOutPrevIndex = -1`, and `*pOutNextIndex = -1`. Performs no null checks on any output pointer, so callers must pass valid non-null storage for all four arguments.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 schedules the loads and stores without callee-saved spills (using only EAX, ECX, EDX), copies the 8-byte struct via two 32-bit integer register moves rather than x87 FPU instructions, interleaves loading the third output pointer before storing `pOutPosition->y`, and writes immediate `0xFFFFFFFF` to the last two outputs before `ret 0x10`.
 */

#include "je_common.h"

class CPathNodeBase {
public:
    uint8_t m_pad00[0x0C];
    int32_t m_nNodeType;
    Vector2 m_vPosition;

    void GetNodeInfo(int32_t* pOutNodeType, Vector2* pOutPosition, int32_t* pOutPrevIndex, int32_t* pOutNextIndex);
};

void CPathNodeBase::GetNodeInfo(int32_t* pOutNodeType, Vector2* pOutPosition, int32_t* pOutPrevIndex, int32_t* pOutNextIndex) {
    *pOutNodeType = m_nNodeType;
    *pOutPosition = m_vPosition;
    *pOutPrevIndex = -1;
    *pOutNextIndex = -1;
}
