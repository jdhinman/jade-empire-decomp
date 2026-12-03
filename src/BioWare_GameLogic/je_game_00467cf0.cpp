// Function: je_game_00467cf0
// Address:  0x00467cf0 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:01.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467cf0
/*
 * Notes:
 * Purpose: Guarded spatial/logic query in BioWare_GameLogic.cpp (sub_00467cf0, 89 bytes) that validates whether an object state pair differs before forwarding two 3D vectors and a 32-bit flag/parameter to a subobject method (je_game_00469400). Struct offsets on `this` (ECX): +0x30 (`m_nVal30`, 32-bit int), +0x34 (`m_pSub`, pointer to subobject whose __thiscall method is invoked), and +0x44 (`m_nVal44`, 32-bit int). ABI & Codegen Rationale: Non-static C++ member function uses __thiscall (ECX=this, 28 bytes / 7 DWORDs callee-cleaned via `ret 0x1c`). Passing two 12-byte `Vector3` structs by value plus a 4-byte `int` triggers MSVC 7.1 `sub esp, 0xc` + `mov eax, esp` bitwise dword copies in right-to-left stack order. Initializing `int res = 0` before the short-circuit `&&` and setting `res = 1` in the branch causes VC7.1 to allocate `esi` to 0 (`push esi; xor esi, esi` interleaved after loading `[ecx+0x44]`) and emit `test eax, eax; mov eax, 1; jne ...; mov eax, esi` on exit. Edge Cases: If `[this+0x44] == [this+0x30]`, the subobject pointer `[this+0x34]` is never dereferenced and 0 is returned; otherwise `m_pSub` must be non-null and its return value is normalized to 0 or 1.
 */

#include "je_common.h"

struct SubHelper {
    int Check(Vector3 a, Vector3 b, int flags);
};

struct GameLogicObj {
    uint8_t pad0[0x30];
    int m_nVal30;
    SubHelper* m_pSub;
    uint8_t pad38[0x0c];
    int m_nVal44;

    int sub_00467cf0(Vector3 v1, Vector3 v2, int flags);
};

int GameLogicObj::sub_00467cf0(Vector3 v1, Vector3 v2, int flags) {
    int res = 0;
    if (m_nVal44 != m_nVal30 && m_pSub->Check(v1, v2, flags)) {
        res = 1;
    }
    return res;
}
