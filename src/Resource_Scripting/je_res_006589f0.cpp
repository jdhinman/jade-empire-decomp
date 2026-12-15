// Function: je_res_006589f0
// Address:  0x006589f0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:40:12.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006589f0
/*
 * Notes:
 * Destructor for `CResHelper` (`CResHelper::~CResHelper`), the BioWare Aurora Engine smart-handle base class for asynchronous and on-demand resource management.
 * 
 * Role and Subsystem:
 * `CResHelper` wraps a `CRes*` pointer managed by the global resource manager (`g_pExoResMan`) in the resource/scripting subsystem (`Resource_Scripting.cpp`). When a helper instance is destroyed, it cancels any pending automatic load request and releases the resource from `g_pExoResMan`, deleting the `CRes` object if no remaining references or cache ownership keep it alive.
 * 
 * Object Layout and Field Offsets:
 * - `0x00`: vtable pointer (reset to `CResHelper` vtable on destructor entry)
 * - `0x04`: `int m_bAutoRequest` (non-zero if an asynchronous resource request was issued by this helper)
 * - `0x08`: `CRes* m_pRes` (pointer to the managed `CRes` instance, or `NULL` if unbound)
 * 
 * Algorithm and Side Effects:
 * 1. Installs the `CResHelper` vtable at `[this]` and tests `m_pRes != NULL`. If `m_pRes` is `NULL`, returns immediately.
 * 2. If `m_bAutoRequest != 0`, calls `m_pRes->CancelRequest()` (with `m_pRes` already loaded in `ECX`) and clears `m_bAutoRequest = 0`.
 * 3. Calls `g_pExoResMan->Release(m_pRes)` to decrement/release resource manager tracking.
 * 4. If `Release` returns `0` (indicating the resource is no longer held by the resource manager), invokes the virtual scalar deleting destructor (`delete m_pRes`, `vtable[0](1)`) with a null guard and clears `m_pRes = NULL`.
 * 
 * Edge Cases and Invariants:
 * - Safe when `m_pRes == NULL` (no-op fast exit).
 * - Safe when `m_pRes` is still referenced elsewhere (`g_pExoResMan->Release` returns non-zero, skipping `delete`).
 * - Leaves `m_bAutoRequest` and `m_pRes` zeroed when fully torn down.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2 /EHsc`) preserves `this` in `esi`, loads `m_pRes` into `ecx` before the null check so `m_pRes->CancelRequest()` reuses `ecx` directly without a reload, and emits the standard null-checked virtual scalar deleting destructor sequence (`push 1; call DWORD PTR [edx]`) for `delete m_pRes`.
 */

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    virtual ~CResHelper();
};

CResHelper::~CResHelper() {
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (g_pExoResMan->Release(m_pRes) == 0) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}
