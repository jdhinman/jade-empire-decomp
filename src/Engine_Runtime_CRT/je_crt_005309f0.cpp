// Function: je_crt_005309f0
// Address:  0x005309f0 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:07.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005309f0
/*
 * Notes:
 * Purpose: sub_005309f0 (je_crt_005309f0, called by je_game_006678e0) is an event/notification handler method on a large controller object. It inspects its second stack parameter (eventId) while ignoring the first stack parameter; if eventId equals 1 or matches a specific static/global identifier address, it queries the embedded sub-manager at this+0xe3e4 via je_game_006540a0. When the returned count is strictly less than 20 (0x14), it constructs a 12-byte token/string object (je_crt_006534b0) from a static string pointer, passes it by const reference to je_crt_00653c70 on this+0xe3e4 to produce a second 12-byte object returned by value, passes that temporary by reference to this->submitToken (je_crt_005303d0), and then destroys both 12-byte objects in reverse order via je_render_005a1a50.
 * 
 * Struct & Frame Layout: The receiver class embeds the queried sub-manager at byte offset +0xe3e4 (58340). The local stack frame is 0x18 bytes (two 12-byte non-POD objects) below the 12-byte MSVC /EHsc registration record (_$EHRec at -0x0c). Specifically, the named local key occupies -0x24..-0x19 (esp_base+0x00) and the hidden by-value return temporary occupies -0x18..-0x0d (esp_base+0x0c).
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) as a __thiscall member function taking 2 stack arguments (ret 0x8). Declaring key as a named local variable while leaving createToken(key)'s return value as a temporary is essential: putting both in a single expression swaps the two 12-byte slots and reuses the constructor's EAX return value instead of emitting lea eax,[esp+0x8], whereas naming both locals also reverses the slot allocation and adds an extra lea/push. With key named and the return value temporary, MSVC emits the exact 4-step EH state updates (-1 -> 0 as DWORD, 0 -> 1 as BYTE, 1 -> 0 as BYTE, 0 -> -1 as DWORD).
 * 
 * Edge Cases: If eventId matches neither 1 nor the tag address, the function skips saving edi and returns cleanly after restoring fs:0x0. If the pool count is >= 20, the function skips constructing both 12-byte objects and pops edi before unwinding fs:0x0. Because both local objects have non-trivial destructors, the /EHsc frame guarantees proper reverse-order cleanup if createToken or submitToken throws an exception.
 */

#include "je_common.h"

struct RuntimeToken {
    uint32_t m_data[3];
    RuntimeToken(const char* name);
    ~RuntimeToken();
};

struct RuntimePool {
    int getCount();
    RuntimeToken createToken(const RuntimeToken& key);
};

extern const char g_tokenName[];
extern int g_eventTag;

struct RuntimeController {
    uint8_t m_pad[0xe3e4];
    RuntimePool m_pool;

    void submitToken(const RuntimeToken& token);
    void sub_005309f0(uint32_t unusedParam, uint32_t eventId);
};

void RuntimeController::sub_005309f0(uint32_t unusedParam, uint32_t eventId) {
    (void)unusedParam;
    if (eventId == 1 || eventId == reinterpret_cast<uint32_t>(&g_eventTag)) {
        if (m_pool.getCount() < 20) {
            RuntimeToken key(g_tokenName);
            submitToken(m_pool.createToken(key));
        }
    }
}
