// Function: je_game_004b74b0
// Address:  0x004b74b0 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:49.620Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b74b0
/*
 * Notes:
 * Purpose: CGameEntity::sub_004b74b0 queries an integer property from 2DA table ID 3 (passing a fixed column name key) and returns the fetched integer (defaulting to 0). Struct layout and offsets: `this+0x4cc` (`m_nOverrideRow`, signed `int32_t`) holds a direct row index when non-negative; when `< 0`, the function checks `this+0x1c` (`m_pStats`, pointer to `CEntityStats`), logs an assertion failure at line 1037 (`0x40d`) via `g_pAssertHost->m_pLogger` (`+0x08`, `je_res_006531f0`) if null, and reads the fallback row index from `m_pStats+0xe8` (`m_nDefaultRow`). It then invokes `g_pTableHost->m_pProvider` (`+0x00`) method `QueryInt(3, row, &key, &result)` (`je_crt_0065e030`) and immediately calls `Release()` (`je_res_00658620`) on the returned handle. ABI & codegen rationale: MSVC .NET 2003 (`/O2 /EHsc`) installs a standard `fs:0` EH record (`0x1c` total unwind) because `CLookupKey` (12 bytes, ctor `je_crt_006534b0`, dtor `je_render_005a1a50`) has a non-trivial destructor. Keeping `CLookupKey` inside an inner block ensures `~CLookupKey()` runs before `return result;` loads `[esp+0x4]` directly into `eax` without spilling `result` to `esi`. Binding `CTableProvider* pProvider = g_pTableHost->m_pProvider` before the call introduces the sequence point that loads `edx` and `ecx` ahead of pushing `&result` and `&key`. Edge cases: if `m_nOverrideRow < 0` and `m_pStats` is null, the assertion logs and execution still dereferences `m_pStats+0xe8`.
 */

#include "je_common.h"

struct CAssertLogger {
    void Log(int32_t line, const char* file, const char* expr);
};

struct CAssertHost {
    uint32_t m_pad0;
    uint32_t m_pad4;
    CAssertLogger* m_pLogger;
};

extern CAssertHost* g_pAssertHost;

struct CQueryResult {
    void Release();
};

struct CLookupKey {
    uint32_t m_nField0;
    char* m_pText;
    uint32_t m_nLength;
    CLookupKey(const char* text);
    ~CLookupKey();
};

struct CTableProvider {
    CQueryResult* QueryInt(int32_t tableId, int32_t row, const CLookupKey* key, int32_t* outValue);
};

struct CTableHost {
    CTableProvider* m_pProvider;
};

extern CTableHost* g_pTableHost;

struct CEntityStats {
    uint8_t m_pad0[0xe8];
    int32_t m_nDefaultRow;
};

struct CGameEntity {
    uint8_t m_pad0[0x1c];
    CEntityStats* m_pStats;
    uint8_t m_pad20[0x4ac];
    int32_t m_nOverrideRow;

    int32_t sub_004b74b0();
};

int32_t CGameEntity::sub_004b74b0() {
    int32_t result = 0;
    {
        CLookupKey key("Column");
        int32_t row = m_nOverrideRow;
        if (row < 0) {
            if (m_pStats == 0) {
                g_pAssertHost->m_pLogger->Log(0x40d, "BioWare_GameLogic.cpp", "m_pStats != NULL");
            }
            row = m_pStats->m_nDefaultRow;
        }
        CTableProvider* pProvider = g_pTableHost->m_pProvider;
        pProvider->QueryInt(3, row, &key, &result)->Release();
    }
    return result;
}
