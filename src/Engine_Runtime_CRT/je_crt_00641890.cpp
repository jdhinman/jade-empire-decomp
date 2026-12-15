// Function: je_crt_00641890
// Address:  0x00641890 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:54:09.176Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641890
/*
 * Notes:
 * Subsystem & Role:
 * `CResHelper::~CResHelper` is the virtual destructor of BioWare Aurora's resource helper wrapper class in `Engine_Runtime_CRT.cpp`. It releases any active demand lock on its managed `CRes` object, returns the resource to the global `CExoResMan`, and destroys the `CRes` instance directly if it was not managed/freed by the resource manager.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` virtual destructor taking no stack arguments (`ret`).
 * - `CResHelper` layout:
 *   - `+0x00`: vtable pointer (reset to `CResHelper` vtable at `0x70e930` on destructor entry)
 *   - `+0x04`: `int m_bDemanded` (non-zero if the resource is currently demanded/locked)
 *   - `+0x08`: `CRes* m_pRes` (pointer to the underlying Aurora resource object)
 * - Global resource manager: `CExoResMan* g_pExoResMan` (`0x76ad7c`).
 * - Callees: `CRes::Release()` (`0x657890`), `CExoResMan::Free(CRes*)` (`0x657dd0`), and virtual scalar deleting destructor (`vtable +0x00` with flag `1`).
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Restores the `CResHelper` vtable pointer and checks `m_pRes != NULL`.
 * - If `m_pRes != NULL` and `m_bDemanded != 0`, calls `m_pRes->Release()` and clears `m_bDemanded = 0`.
 * - Calls `g_pExoResMan->Free(m_pRes)`; if that returns 0 (indicating the resource is unmanaged/standalone rather than owned by the cache), invokes `delete m_pRes` via its virtual deleting destructor and nulls `m_pRes`.
 * - MSVC 7.1 `/O2` emits the vtable write interleaved with the `m_pRes` null check, preserves `this` in `esi`, and automatically emits the null-guarded virtual deleting destructor sequence (`push 1; call [edx]`) for `delete m_pRes`.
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

class CResHelper {
public:
    int m_bDemanded;
    CRes* m_pRes;

    virtual ~CResHelper();
};

CResHelper::~CResHelper() {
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
