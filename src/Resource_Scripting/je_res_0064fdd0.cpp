// Function: je_res_0064fdd0
// Address:  0x0064fdd0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:55:09.760Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fdd0
/*
 * Notes:
 * Subsystem & Role:
 * `CResScriptHelper::~CResScriptHelper` is a `CResHelper<T>` template specialization virtual destructor in `Resource_Scripting.cpp` (with its own vtable at `0x70f72c`). It manages the lifetime of a scripting/resource `CRes` object, releasing any demand lock, returning the resource to `CExoResMan`, and deleting standalone unmanaged instances.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` virtual destructor taking no stack arguments (`ret`).
 * - `CResScriptHelper` layout:
 *   - `+0x00`: vtable pointer (reset to `0x70f72c` upon destructor entry)
 *   - `+0x04`: `int m_bDemanded` (flag indicating whether the underlying resource is currently demanded)
 *   - `+0x08`: `CRes* m_pRes` (pointer to the wrapped Aurora resource object)
 * - Global resource manager: `CExoResMan* g_pExoResMan` (`0x76ad7c`).
 * - Callees: `CRes::Release()` (`0x657890`), `CExoResMan::Free(CRes*)` (`0x657dd0`), and virtual scalar deleting destructor (`vtable +0x00` with delete flag `1`).
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Restores the class vtable pointer and returns immediately if `m_pRes == NULL`.
 * - When `m_bDemanded` is non-zero, calls `m_pRes->Release()` and resets `m_bDemanded = 0`.
 * - Invokes `g_pExoResMan->Free(m_pRes)`; if it returns 0 (resource not tracked by `CExoResMan`), executes `delete m_pRes` via its virtual deleting destructor and clears `m_pRes = NULL`.
 * - MSVC 7.1 `/O2` interleaves the vtable assignment with the `m_pRes` null test, holds `this` in `esi`, and emits the standard null-checked virtual deleting destructor call (`push 1; call DWORD PTR [edx]`) for `delete m_pRes`.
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

class CResScriptHelper {
public:
    int m_bDemanded;
    CRes* m_pRes;

    virtual ~CResScriptHelper();
};

CResScriptHelper::~CResScriptHelper() {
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
