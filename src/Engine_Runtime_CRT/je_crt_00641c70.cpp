// Function: je_crt_00641c70
// Address:  0x00641c70 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:54:31.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641c70
/*
 * Notes:
 * Virtual destructor for BioWare's Aurora/Odyssey resource helper class (`CResHelper::~CResHelper`, VA `0x00641c70`, 76 bytes), which manages the lifetime of a `CRes` handle registered with the global resource manager `g_pExoResMan` (`0x76ad7c`).
 * 
 * Layout & Parameters:
 * - `__thiscall` (`this` in `ECX`, no stack arguments).
 * - Offset `0x00`: vtable pointer (`0x70e938`, whose slot 0 is the scalar deleting destructor at `0x641fd0`).
 * - Offset `0x04`: `int m_bAutoRequest` — boolean flag indicating whether this helper currently holds an active demand/request on the resource.
 * - Offset `0x08`: `CRes* m_pRes` — pointer to the managed `CRes` resource object.
 * 
 * Algorithm & Side Effects:
 * 1. Restores the `CResHelper` vtable pointer on `this`.
 * 2. If `m_pRes` is non-null:
 *    - If `m_bAutoRequest` is non-zero, calls `m_pRes->Release()` (`0x657890`, which dispatches through `g_pExoResMan` in `exoresman.cpp`) and clears `m_bAutoRequest = 0`.
 *    - Calls `g_pExoResMan->ReleaseResObject(m_pRes)` (`0x657dd0`), which decrements the resource reference count at `CRes+0x1c` and returns non-zero if references remain.
 *    - If `ReleaseResObject` returns 0 (last reference released), invokes `delete m_pRes` via `CRes`'s virtual scalar deleting destructor (`vtable[0](1)`) with a null guard, then clears `m_pRes = 0`.
 * 
 * Edge Cases & Codegen:
 * - Safe on empty helpers (`m_pRes == NULL` returns immediately after setting the vtable).
 * - MSVC 7.1 `/O2` schedules the initial load of `m_pRes` into `ECX` before writing the vtable pointer so that `m_pRes->Release()` can reuse `ECX` directly without reloading `[esi+0x8]`, then reloads `m_pRes` after `Release()` due to potential aliasing.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void Release();
};

class CExoResMan {
public:
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    virtual ~CResHelper();

    int m_bAutoRequest;
    CRes* m_pRes;
};

CResHelper::~CResHelper() {
    if (m_pRes) {
        if (m_bAutoRequest) {
            m_pRes->Release();
            m_bAutoRequest = 0;
        }
        if (!g_pExoResMan->ReleaseResObject(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}
