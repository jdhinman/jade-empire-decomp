// Function: je_ai_00476450
// Address:  0x00476450 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:25.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476450
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp (VA 0x00476450, 82 bytes) implements a walkmesh face-adjacency predicate. Given two 32-bit face indices (faceA at entry [esp+0x4], faceB at entry [esp+0x8]) and the WalkMesh object pointer in ECX, it returns 1 if faceB appears among the 6 neighbor/edge slots queried via WalkMesh::sub_004762b0(faceA, i) for i in 0..5, and 0 otherwise. No WalkMesh struct offsets are dereferenced directly; ECX is saved in EBX and forwarded to sub_004762b0. ABI & codegen: __thiscall member method with 2 stack args (ret 0x8) returning 32-bit int32_t/BOOL (emitting xor eax,eax and mov eax,0x1, unlike C++ bool which emits 8-bit al ops). Signed int32_t loop index i in ESI with /O2 /G7 tuning produces lea ebx,[ebx+0x0] loop alignment, add esi,0x1, and signed cmp esi,0x6 / jl. Edge cases: short-circuit sentinel check (faceA == -1 || faceB == -1, i.e., 0xFFFFFFFF) exits immediately with 0 before invoking sub_004762b0, and returns 0 if all 6 edge lookups fail to match faceB.
 */

#include "je_common.h"

struct WalkMesh {
    int32_t sub_004762b0(int32_t faceIndex, int32_t edgeIndex);
    int32_t sub_00476450(int32_t faceA, int32_t faceB);
};

int32_t WalkMesh::sub_00476450(int32_t faceA, int32_t faceB) {
    if (faceA == -1 || faceB == -1) {
        return 0;
    }
    for (int32_t i = 0; i < 6; ++i) {
        if (sub_004762b0(faceA, i) == faceB) {
            return 1;
        }
    }
    return 0;
}
