// Function: je_res_0069b160
// Address:  0x0069b160 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:58:15.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b160
/*
 * Notes:
 * Virtual destructor for a BioWare Aurora/Odyssey `CResHelper<T>` template specialization (`CResScriptHelper::~CResScriptHelper`, VA `0x0069b160`, 76 bytes, invoked by its scalar deleting destructor at `0x69b1b0`).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` in `ECX`, no stack arguments).
 * - Offset `0x00`: vtable pointer (`0x715530`, distinct specialization vtable from other `CResHelper<T>` instantiations).
 * - Offset `0x04`: `int m_bAutoRequest` — tracks whether this helper currently holds an active resource demand/request.
 * - Offset `0x08`: `CRes* m_pRes` — pointer to the managed `CRes` object registered with `g_pExoResMan` (`0x76ad7c`).
 * 
 * Algorithm & Side Effects:
 * 1. Restores the specialization's vtable pointer (`0x715530`) on `this`.
 * 2. If `m_pRes` is non-null:
 *    - If `m_bAutoRequest` is non-zero, calls `m_pRes->Release()` (`0x657890`) to cancel/release the active demand through `g_pExoResMan` and clears `m_bAutoRequest = 0`.
 *    - Calls `g_pExoResMan->ReleaseResObject(m_pRes)` (`0x657dd0`), which decrements the `CRes` reference count at `+0x1c` and returns non-zero while other holders remain.
 *    - If `ReleaseResObject` returns `0`, deletes `m_pRes` via its virtual scalar deleting destructor (`vtable[0](1)`) with a null guard and clears `m_pRes = NULL`.
 * 
 * Edge Cases & Codegen:
 * - Safe when `m_pRes == NULL` (returns immediately after resetting the vtable).
 * - MSVC 7.1 `/O2` schedules the load of `m_pRes` into `ECX` before storing the vtable pointer so `m_pRes->Release()` reuses `ECX` directly, then reloads `[esi+0x8]` after the call to account for potential aliasing.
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

class CResScriptHelper {
public:
    virtual ~CResScriptHelper();

    int m_bAutoRequest;
    CRes* m_pRes;
};

CResScriptHelper::~CResScriptHelper() {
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
