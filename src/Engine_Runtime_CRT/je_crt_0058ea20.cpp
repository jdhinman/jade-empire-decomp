// Function: je_crt_0058ea20
// Address:  0x0058ea20 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:15.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ea20
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x0058EA20, 182 bytes, ret 0xC) that scans an internal dynamic pointer array for entries matching a by-value 12-byte string identifier and invokes a per-index handler on every match. ABI & SEH rationale: passing the 12-byte string object by value places it at [esp+0x1C] (cleanup via ret 0xC) and causes MSVC .NET 2003 (/EHsc) to install an fs:0x0 SEH frame transitioning try-state from -1 to 0 before calling GetLength (je_game_006540a0) and back to -1 right before destroying the parameter via je_render_005a1a50 on exit. Struct layout: the receiver object embeds an array header at +0x898 (int32_t m_count), +0x89C (capacity), and +0x8A0 (ItemEntry** m_items); each ItemEntry stores its 12-byte name string at offset +0x2F8. Behavior & edge cases: if name.GetLength() <= 0 or m_count <= 0, the loop is skipped cleanly and the parameter is destroyed. Otherwise, m_count is cached in ebx as the loop upper bound while each iteration checks (i < 0 || i >= this->m_count) against the live field at +0x898—firing the global assertion logger ([g_assertSystem+0x8]->ReportAssert at source line 0x72B / 1835 via je_res_006531f0) if an earlier match callback (je_crt_0058c900) mutated/shrunk the array during iteration—before comparing &m_items[i]->m_name via je_game_00654780.
 */

#include "je_common.h"

struct AssertLogger {
    void ReportAssert(int32_t line, const char* file, int32_t flag);
};

struct AssertSystem {
    uint8_t m_pad[0x8];
    AssertLogger* m_logger;
};

extern AssertSystem* g_assertSystem;

struct Str12 {
    uint32_t m_words[3];
    ~Str12();
    int32_t GetLength() const;
    int32_t Matches(const Str12& other) const;
};

struct ItemEntry {
    uint8_t m_pad[0x2f8];
    Str12 m_name;
};

struct ItemManager {
    uint8_t m_pad[0x898];
    int32_t m_count;
    int32_t m_capacity;
    ItemEntry** m_items;

    void HandleMatch(int32_t index);
    void sub_0058ea20(Str12 name);
};

void ItemManager::sub_0058ea20(Str12 name) {
    if (name.GetLength() <= 0) {
        return;
    }
    int32_t count = m_count;
    for (int32_t i = 0; i < count; ++i) {
        if (i < 0 || i >= m_count) {
            g_assertSystem->m_logger->ReportAssert(0x72b, "array.h", 0);
        }
        if (name.Matches(m_items[i]->m_name)) {
            HandleMatch(i);
        }
    }
}
