// Function: je_res_005f5560
// Address:  0x005f5560 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:17:12.762Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5560
/*
 * Notes:
 * Subsystem & Role:
 * `CResHelper::~CResHelper` scalar deleting destructor (VA `0x005f5560`, 96 bytes, `Resource_Scripting.cpp`, vtable at `0x0070bad0`) cleans up a BioWare Aurora Engine `CResHelper` resource handle and optionally deallocates the wrapper object via `operator delete`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CResHelper*` (12 bytes total):
 *   - `+0x00`: vtable pointer (restored to `0x0070bad0` on destructor entry).
 *   - `+0x04`: `int m_bAutoRequest` — non-zero when the helper holds an active demand/request reference on `m_pRes`.
 *   - `+0x08`: `CRes* m_pRes` — pointer to the managed `CRes` resource instance.
 * - `nFlags` (`[esp+4]`, `unsigned int`, compiler-synthesized deleting destructor flag): bit 0 (`0x1`) triggers `operator delete(this)` (`0x006b2306`) after the destructor body completes.
 * - Global `g_pExoResMan` (`0x0076ad7c`): global `CExoResMan*` resource manager pointer.
 * 
 * Algorithm & Side Effects:
 * If `m_pRes` is non-null:
 * 1. If `m_bAutoRequest` is non-zero, calls `m_pRes->Release()` (`0x00657890`, in `exoresman.cpp`) and clears `m_bAutoRequest = 0`.
 * 2. Calls `g_pExoResMan->Free(m_pRes)` (`0x00657dd0`, in `exoresman.cpp`) to release the resource manager's ownership/tracking of `m_pRes`.
 * 3. If `Free()` returns 0 (indicating the resource is not owned/retained by the resource manager), invokes `delete m_pRes` via its virtual scalar deleting destructor (`vtable[0](1)`) and nulls `m_pRes`.
 * Finally, if bit 0 of the deleting flag is set, calls `operator delete(this)` and returns `this` in `eax`.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2):
 * Defining `CResHelper` with a virtual destructor and a constructor (to force vtable emission) causes MSVC 7.1 to synthesize the exact scalar deleting destructor with `~CResHelper()` inlined, preserving the redundant null-check on `m_pRes` before virtual `delete m_pRes` and matching all 32 instructions with `stack_delta == 0`.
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
    int m_bAutoRequest;
    CRes* m_pRes;

    CResHelper();
    virtual ~CResHelper();
};

CResHelper::CResHelper() : m_bAutoRequest(0), m_pRes(0) {}

CResHelper::~CResHelper() {
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->Release();
            m_bAutoRequest = 0;
        }
        if (g_pExoResMan->Free(m_pRes) == 0) {
            if (m_pRes != 0) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }
}
