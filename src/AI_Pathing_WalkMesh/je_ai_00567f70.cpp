// Function: je_ai_00567f70
// Address:  0x00567f70 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:18.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00567f70
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp class destructor (VA 0x00567f70, 153 bytes, 37 instructions, __thiscall with this in ECX and 0 stack arguments), called by je_ai_00567f50 (0x20 bytes earlier, consistent with an MSVC scalar deleting destructor wrapper). The class layout consists of five contiguous non-trivial subobjects with zero inter-member padding: (1) WalkMeshBase at +0x0000 (size 0x00d4 / 212 bytes, destroyed last via je_crt_0051e490 at EH state -1); (2) primary WalkMeshLayer at +0x00d4 (size 0x01f0 / 496 bytes, destroyed via je_game_00513df0 at EH state 0); (3) WalkMeshLayer m_layersA[7] at +0x02c4 (7 * 0x1f0 = 0x0d90 bytes, torn down in reverse order via CRT eh vector destructor iterator je_crt_006b2816 at EH state 1); (4) WalkMeshLayer m_layersB[7] at +0x1054 (7 * 0x1f0 = 0x0d90 bytes, torn down via je_crt_006b2816 at EH state 2); and (5) WalkMeshFooter at +0x1de4 (destroyed first via je_crt_00517f60 at EH state 3). Under MSVC .NET 2003 /O2 /Oy /EHsc, the empty destructor body emits an fs:0x0 SEH registration frame, spills this to [esp+0x4] for EH unwind funclets, initializes the EH state DWORD to 3, narrows the transitions 2, 1, and 0 to single-byte writes, and resets state to 0xffffffff before the final base-class teardown. Modders altering WalkMeshLayer size (0x1f0) or array count (7) must keep all offsets (+0xd4, +0x2c4, +0x1054, +0x1de4) consistent across constructors, destructors, and deleting thunks; exception safety relies on each subobject destructor remaining unwind-tracked via /EHsc.
 */

#include "je_common.h"

struct WalkMeshBase {
    uint8_t m_storage[0xd4];
    ~WalkMeshBase();
};

struct WalkMeshLayer {
    uint8_t m_storage[0x1f0];
    ~WalkMeshLayer();
};

struct WalkMeshFooter {
    uint32_t m_data;
    ~WalkMeshFooter();
};

struct CWalkMeshPathing : public WalkMeshBase {
    WalkMeshLayer m_primaryLayer;
    WalkMeshLayer m_layersA[7];
    WalkMeshLayer m_layersB[7];
    WalkMeshFooter m_footer;

    ~CWalkMeshPathing();
};

CWalkMeshPathing::~CWalkMeshPathing() {
}
