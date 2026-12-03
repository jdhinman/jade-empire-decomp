// Function: je_res_00660ae0
// Address:  0x00660ae0 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:48.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660ae0
/*
 * Notes:
 * Purpose: CResScript::sub_00660ae0 (Resource_Scripting.cpp) serves as the resource-freeing callback (OnResourceFreed pattern) for compiled script resources. Struct offsets: On CResScript (`this` in ECX), +0x18 holds `CScriptData* m_pData`, +0x1C holds `int32_t m_nDemands` (active demand/ref count), and +0x20 holds `int32_t m_bLoaded` (loaded state flag). On the global manager pointer `g_pExoResMan`, offset +0x08 holds the `CDebugLog* m_pLog` pointer. ABI & codegen rationale: Declared as a non-static C++ member function so MSVC .NET 2003 emits __thiscall (`this` in ECX, 0 stack args, plain `ret`), preserving `esi` for `this` and shrink-wrapping `push edi` / `pop edi` exclusively around the `m_bLoaded != 0` block. Declaring `~CScriptData()` as a non-virtual destructor causes `delete m_pData` inside `if (m_pData != 0)` to emit a direct destructor call (`je_res_0065b670`) followed by `operator delete` (`je_crt_006b2306`) and `add esp, 4`, with `m_pData = 0` inside the null-check branch so `je` skips directly to `m_bLoaded = 0`. Edge cases: If `m_nDemands >= 1`, it logs a warning/diagnostic with line number 0xB64 (2916) and continues freeing rather than aborting; if `m_bLoaded == 0`, it skips deallocation and returns 1; if `m_bLoaded != 0` while `m_pData == nullptr`, it skips `delete` and still resets `m_bLoaded` to 0 before returning 1.
 */

#include "je_common.h"

struct CDebugLog {
    void LogError(int32_t line, const char* file, const char* msg);
};

struct CExoResMan {
    uint8_t pad0[8];
    CDebugLog* m_pLog;
};

extern CExoResMan* g_pExoResMan;

struct CScriptData {
    ~CScriptData();
};

class CResScript {
public:
    uint8_t pad0[0x18];
    CScriptData* m_pData;
    int32_t m_nDemands;
    int32_t m_bLoaded;

    int32_t sub_00660ae0();
};

int32_t CResScript::sub_00660ae0() {
    if (m_nDemands >= 1) {
        g_pExoResMan->m_pLog->LogError(0xb64, "Resource_Scripting.cpp", "m_nDemands >= 1");
    }
    if (m_bLoaded != 0) {
        if (m_pData != 0) {
            delete m_pData;
            m_pData = 0;
        }
        m_bLoaded = 0;
    }
    return 1;
}
