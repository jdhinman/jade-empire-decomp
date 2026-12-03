// Function: je_crt_00530770
// Address:  0x00530770 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:34.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530770
/*
 * Notes:
 * Function je_crt_00530770 (sub_00530770, 148 bytes, Engine_Runtime_CRT.cpp) is a __thiscall member method taking a single 32-bit argument (stack cleanup ret 0x4) on an owner class that embeds a container sub-object at offset 0x173c (accessed via lea edi, [esi+0x173c]). It first queries the container's signed item count via je_game_006540a0 and enforces a hard capacity cap of 20 (0x14) entries; if the count is >= 20, the function exits immediately without constructing any locals or modifying state. When count < 20, it constructs a named 12-byte local object at [esp+0x8] via je_crt_006534b0(value) (transitioning the /EHsc SEH state from -1 to 0), passes that local by reference to the container lookup/transform method je_crt_00653c70 which returns a second 12-byte temporary by value in the hidden return slot at [esp+0x14] (SEH state 0 to 1), and forwards the returned reference (in eax) to the owner's member method je_crt_0052fb50. Both 12-byte objects are then destroyed in reverse construction order via je_render_005a1a50 (temporary at [esp+0x14] first with SEH state 1->0, then named local at [esp+0x8] with SEH state 0->-1). Keeping the first object as a named local instead of an inline temporary is essential for exact MSVC 7.1 stack layout and to avoid constructor eax reuse; modders raising the 20-item limit should patch the cmp eax, 0x14 threshold and verify the backing container capacity at offset 0x173c.
 */

#include "je_common.h"

struct RuntimeItem {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;

    RuntimeItem(uint32_t value);
    ~RuntimeItem();
};

struct RuntimeContainer {
    int32_t GetCount();
    RuntimeItem Lookup(const RuntimeItem& item);
};

class RuntimeManager {
public:
    uint8_t m_pad[0x173c];
    RuntimeContainer m_container;

    void AddItem(const RuntimeItem& item);
    void sub_00530770(uint32_t value);
};

void RuntimeManager::sub_00530770(uint32_t value) {
    if (m_container.GetCount() < 20) {
        RuntimeItem key(value);
        AddItem(m_container.Lookup(key));
    }
}
