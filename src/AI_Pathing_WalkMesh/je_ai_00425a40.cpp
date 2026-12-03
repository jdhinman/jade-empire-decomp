// Function: je_ai_00425a40
// Address:  0x00425a40 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:15.379Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425a40
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp __thiscall method (VA 0x00425A40, 86 bytes, ret 0x8) on a pathing/walkmesh agent object. Calls FindTarget(0, 5, 0, 1) (je_game_004601b0) with this in ECX (preserved in EDI) and stores the returned PathObject* in ESI. If non-null, it checks HasState(9) and HasState(8) (je_game_004b81f0, returning int32_t tested via test eax,eax; jne). Only when the target exists and both state checks return 0 does it append arg1 to the 12-byte array at offset +0x1a8 and arg2 to the 12-byte array at offset +0x1b4 via je_crt_00653700 (__thiscall Add taking a 32-bit value). Any null target or non-zero state check short-circuits directly to the epilogue without modifying either array.
 */

#include "je_common.h"

struct PathObject {
    int32_t HasState(int32_t state);
};

struct IntArray {
    uint32_t m_pData;
    uint32_t m_nCount;
    uint32_t m_nAlloc;
    void Add(uint32_t val);
};

struct WalkMeshAgent {
    uint8_t m_pad00[0x1a8];
    IntArray m_arrA;
    IntArray m_arrB;

    PathObject *FindTarget(int32_t a, int32_t b, int32_t c, int32_t d);
    void sub_00425a40(uint32_t arg1, uint32_t arg2);
};

void WalkMeshAgent::sub_00425a40(uint32_t arg1, uint32_t arg2) {
    PathObject *obj = FindTarget(0, 5, 0, 1);
    if (!obj) {
        return;
    }
    if (obj->HasState(9) != 0) {
        return;
    }
    if (obj->HasState(8) != 0) {
        return;
    }
    m_arrA.Add(arg1);
    m_arrB.Add(arg2);
}
