// Function: je_crt_004fba30
// Address:  0x004fba30 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:31.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fba30
/*
 * Notes:
 * Purpose: Bounds-checked __thiscall accessor (78 bytes at 0x004FBA30 in Engine_Runtime_CRT.cpp) on a sub-object container that fetches a 32-bit ObjectId at a signed index or falls back to g_InvalidObjectId. Struct offsets: +0x28 holds volatile int32_t m_nCount (element count), and +0x30 holds ObjectId* m_pData (array buffer pointer). ABI and codegen rationale: takes `this` in ECX, `ObjectId* out` at [esp+0x4], and `int32_t index` at [esp+0x8], returning `out` in EAX with callee stack cleanup (`ret 0x8`). Pre-initializing `tmp = g_InvalidObjectId` emits `mov ecx, ds:<addr>` before `jle`; `volatile int32_t m_nCount` with `m_nCount > index` prevents MSVC from hoisting `+0x28` or folding the inlined `GetAt` check (`index < 0 || index >= m_nCount`), which invokes `g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0)` (je_res_006531f0) on failure. `ObjectId::operator=` checks `this != &other`, causing MSVC to compare `out` against `&tmp` (reusing the dead `index` slot at `[esp+0x10]`) before writing `*out`. Edge cases: if `index >= m_nCount`, `g_InvalidObjectId` is returned without asserting; if `index < 0`, the assertion fires and `m_pData[index]` is still indexed afterward.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct ObjectId {
    uint32_t m_id;
    ObjectId &operator=(const ObjectId &other) {
        if (this != &other) {
            m_id = other.m_id;
        }
        return *this;
    }
};

extern ObjectId g_InvalidObjectId;

struct SubObj {
    uint8_t pad00[0x28];
    volatile int32_t m_nCount;
    uint32_t pad2c;
    ObjectId *m_pData;

    ObjectId GetAt(int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[index];
    }

    ObjectId *sub_004fba30(ObjectId *out, int32_t index);
};

ObjectId *SubObj::sub_004fba30(ObjectId *out, int32_t index) {
    ObjectId tmp = g_InvalidObjectId;
    if (m_nCount > index) {
        tmp = GetAt(index);
    }
    *out = tmp;
    return out;
}
