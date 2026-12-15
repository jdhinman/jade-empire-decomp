// Function: je_res_0069b320
// Address:  0x0069b320 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:58:41.515Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b320
/*
 * Notes:
 * Subsystem & Role:
 * `CResNCSHelper::~CResNCSHelper` is a `CResHelper<T>` template specialization virtual destructor in `Resource_Scripting.cpp` (vtable `0x71552c`, called from `0x69c4e0` in the compiled NWScript VM/resource subsystem). It releases any active demand on its managed `CRes` object, returns the resource to `CExoResMan`, and destroys standalone unmanaged `CRes` instances.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` virtual destructor taking no stack arguments (`ret`).
 * - `CResNCSHelper` layout:
 *   - `+0x00`: vtable pointer (reset to `0x71552c` on destructor entry)
 *   - `+0x04`: `int m_bDemanded` (non-zero while the underlying script resource is demanded)
 *   - `+0x08`: `CRes* m_pRes` (pointer to the wrapped `CRes` object)
 * - Global resource manager: `CExoResMan* g_pExoResMan` (`0x76ad7c`).
 * - Callees: `CRes::Release()` (`0x657890`), `CExoResMan::Free(CRes*)` (`0x657dd0`), and virtual scalar deleting destructor (`vtable +0x00`, flag `1`).
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Restores the class vtable pointer and exits early when `m_pRes == NULL`.
 * - If `m_bDemanded` is set, calls `m_pRes->Release()` and zeroes `m_bDemanded`.
 * - Calls `g_pExoResMan->Free(m_pRes)`; if it returns 0 (indicating the resource is not owned by the resource manager cache), invokes `delete m_pRes` via its virtual deleting destructor and sets `m_pRes = NULL`.
 * - MSVC 7.1 `/O2` schedules the vtable store across the `m_pRes` null check, preserves `this` in `esi`, and emits the standard null-guarded virtual deleting destructor sequence (`push 1; call DWORD PTR [edx]`) for `delete m_pRes`.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void Release();
};

class CExoResMan {
public:
    int Free(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResNCSHelper {
public:
    int m_bDemanded;
    CRes* m_pRes;

    virtual ~CResNCSHelper();
};

CResNCSHelper::~CResNCSHelper() {
    if (m_pRes != 0) {
        if (m_bDemanded) {
            m_pRes->Release();
            m_bDemanded = 0;
        }
        if (!g_pExoResMan->Free(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}
