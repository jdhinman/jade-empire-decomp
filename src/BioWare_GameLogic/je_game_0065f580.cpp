// Function: je_game_0065f580
// Address:  0x0065f580 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:41:22.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f580
/*
 * Notes:
 * Destructor for `CResHelperGameData` (`CResHelperGameData::~CResHelperGameData`), a BioWare Aurora Engine `CResHelper` template instantiation used in `BioWare_GameLogic.cpp` to manage game-data resource handles.
 * 
 * Role and Subsystem:
 * `CResHelperGameData` wraps a `CRes*` resource pointer owned or referenced through the global resource manager (`g_pExoResMan`). Upon destruction, it tears down any pending asynchronous load request and releases the resource reference back to `g_pExoResMan`, deleting the `CRes` object if no remaining references keep it alive.
 * 
 * Object Layout and Field Offsets:
 * - `0x00`: vtable pointer (reinstalled to `CResHelperGameData` vtable at destructor entry)
 * - `0x04`: `int m_bAutoRequest` (non-zero when an automatic/asynchronous request is active on `m_pRes`)
 * - `0x08`: `CRes* m_pRes` (pointer to the underlying `CRes` instance, or `NULL` when unbound)
 * 
 * Algorithm and Side Effects:
 * 1. Installs the `CResHelperGameData` vtable at `[this]` and checks `m_pRes != NULL`. If `NULL`, returns immediately.
 * 2. If `m_bAutoRequest != 0`, invokes `m_pRes->CancelRequest()` (reusing `m_pRes` already loaded in `ECX`) and resets `m_bAutoRequest = 0`.
 * 3. Calls `g_pExoResMan->Release(m_pRes)` to release the resource manager reference.
 * 4. If `Release` returns `0`, executes `delete m_pRes` via the virtual scalar deleting destructor (`vtable[0](1)`) with a null guard and clears `m_pRes = NULL`.
 * 
 * Edge Cases and Invariants:
 * - No-op fast exit when `m_pRes == NULL`.
 * - Preserves live shared resources when `g_pExoResMan->Release` returns non-zero.
 * - Leaves `m_bAutoRequest` and `m_pRes` cleared when the resource is freed.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2 /EHsc`) preserves `this` in `esi`, loads `m_pRes` into `ecx` prior to the null check so `CancelRequest()` reuses `ecx` directly, and emits the standard null-guarded virtual scalar deleting destructor call (`push 1; call DWORD PTR [edx]`) for `delete m_pRes`.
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

class CResHelperGameData {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    virtual ~CResHelperGameData();
};

CResHelperGameData::~CResHelperGameData() {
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
