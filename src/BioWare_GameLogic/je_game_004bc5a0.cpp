// Function: je_game_004bc5a0
// Address:  0x004bc5a0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:37.939Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc5a0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method sub_004bc5a0 (VA 0x004BC5A0, 186 bytes, 0 stack args, ret) on a game actor/entity object. Purpose: conditionally dispatches an alternate or default scripted/combat action when state flag 0x11 (17) is active. Struct offsets: +0x008 holds a 4-byte ObjectHandle wrapper (passed by value to two __cdecl helpers, je_crt_00502e30 and je_crt_005037c0) whose copy constructor contains a self-assignment guard (if (this != &other)), producing the inlined cmp eax, esi / je / mov copy pattern and MSVC 2003's compiler temp spill at [esp_body+0x08]; +0x678 holds an embedded state-tracker subobject queried via je_crt_0058b910(0x11). Control flow & edge cases: returns immediately without constructing the local 12-byte tag object if HasState(0x11) is zero or if QueryActionAvailable(m_handle, actionId, 1) returns zero. Otherwise selects actionId 0x8D (141) by default or 0xBE (190) when IsAltMode() (je_game_004b74b0) returns non-zero—initialized before the call to match MSVC's mov edi, 0x8d scheduling rather than branchless sbb from a ternary. Inside the inner branch, constructs a named 12-byte stack object (je_crt_006534b0) with a non-trivial destructor (je_render_005a1a50), which yields the 0x10-byte local frame (4-byte EH argument temp + 12-byte LocalTag) and standard /EHsc fs:0x0 SEH registration with state 0 spanning DispatchAction(m_handle, actionId, tag, 0) and reset to -1 before destruction.
 */

#include "je_common.h"

struct ObjectHandle {
    uint32_t m_nId;
    ObjectHandle(const ObjectHandle &other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct LocalTag {
    uint32_t m_nField0;
    uint32_t m_nField4;
    uint32_t m_nField8;
    LocalTag(const char *name);
    ~LocalTag();
};

struct StateTracker {
    int32_t HasState(int32_t stateId);
};

int32_t __cdecl QueryActionAvailable(ObjectHandle handle, int32_t actionId, int32_t flag);
void __cdecl DispatchAction(ObjectHandle handle, int32_t actionId, const LocalTag &tag, int32_t param);

extern const char g_szActionTag[];

struct GameActor {
    uint8_t m_pad00[0x8];
    ObjectHandle m_handle;
    uint8_t m_pad0C[0x66c];
    StateTracker m_state;

    int32_t IsAltMode();
    void sub_004bc5a0();
};

void GameActor::sub_004bc5a0() {
    if (m_state.HasState(0x11) == 0) {
        return;
    }
    int32_t actionId = 0x8d;
    if (IsAltMode() != 0) {
        actionId = 0xbe;
    }
    if (QueryActionAvailable(m_handle, actionId, 1) != 0) {
        LocalTag tag(g_szActionTag);
        DispatchAction(m_handle, actionId, tag, 0);
    }
}
