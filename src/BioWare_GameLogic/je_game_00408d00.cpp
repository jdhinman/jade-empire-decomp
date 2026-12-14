// Function: je_game_00408d00
// Address:  0x00408d00 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:46:37.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408d00
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor for a 0x6c-byte gameplay state record (`CGameStateRecord::CGameStateRecord`, `BioWare_GameLogic.cpp`), called from `0x0040d9b0` to initialize a record containing an embedded sub-buffer/array object and scalar ID/state fields.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`) and returns `this` in `EAX` per the MSVC constructor ABI:
 * - `this + 0x00`: `int m_nState` — initialized to `1`.
 * - `this + 0x04`: `int m_nPrimaryId` — initialized to `-1`.
 * - `this + 0x08`: `int m_nSecondaryId` — initialized to `-1`.
 * - `this + 0x0c`: `int m_nFlags` — initialized to `0`.
 * - `this + 0x10`: `int m_nCurrentIndex` — initialized to `-1`.
 * - `this + 0x14..0x20`: `CGameSubBuffer m_subBuffer` — embedded sub-object whose inlined constructor zeroes dwords at `+0x14`, `+0x18`, `+0x1c` and byte flag at `+0x20`.
 * - `this + 0x24..0x5f`: uninitialized 0x3c-byte region (e.g., fixed buffer or POD payload).
 * - `this + 0x60`: `int m_nTargetId` — initialized to `-1`.
 * - `this + 0x64`: `int m_nElapsedTime` — initialized to `0`.
 * - `this + 0x68`: `int m_nSubState` — initialized to `0`.
 * 
 * Algorithm & Compiler Codegen:
 * Moves `this` to `eax`, zeroes `ecx` (`xor ecx, ecx`), and runs the inlined sub-object constructor on `+0x14..+0x20` before setting `edx = -1` via `or edx, 0xffffffff` and storing the remaining body initializers in source order. No heap allocation, vtable pointer write, or side effects outside `this`.
 */

struct CGameSubBuffer {
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;
    unsigned char m_bInitialized;

    CGameSubBuffer() : m_pElements(0), m_nCount(0), m_nAllocated(0), m_bInitialized(0) {}
};

class CGameStateRecord {
public:
    int m_nState;
    int m_nPrimaryId;
    int m_nSecondaryId;
    int m_nFlags;
    int m_nCurrentIndex;
    CGameSubBuffer m_subBuffer;
    unsigned char m_pad24[0x3c];
    int m_nTargetId;
    int m_nElapsedTime;
    int m_nSubState;

    CGameStateRecord();
};

CGameStateRecord::CGameStateRecord() {
    m_nCurrentIndex = -1;
    m_nPrimaryId = -1;
    m_nSecondaryId = -1;
    m_nFlags = 0;
    m_nTargetId = -1;
    m_nState = 1;
    m_nElapsedTime = 0;
    m_nSubState = 0;
}
