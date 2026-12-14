// Function: je_crt_006426c0
// Address:  0x006426c0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:36:07.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006426c0
/*
 * Notes:
 * Function role and subsystem:
 * Guarded resource accessor `FCFontMetricsResource::GetMetricsTable` in the BioWare Font Cache (`FC`) subsystem sibling to `FCFontMetricsResource::GetMetricsData` (VA 0x00642690). It verifies that the owned resource handle is non-null and reports a loaded size of at least 1 byte before tail-calling the underlying payload getter.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`FCFontMetricsResource*`) passed in `ecx` and no stack parameters (`ret`).
 * - `this + 0x08`: `CResDataHandle* m_pResHandle` (nullable pointer to the underlying Aurora resource handle).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi`, copies `this` (`ecx`) into `esi`, and loads `m_pResHandle` from `[esi+0x08]` into `ecx`.
 * 2. If `m_pResHandle` is null (`test ecx, ecx; je`), jumps to the failure path returning `0`.
 * 3. Calls `CResDataHandle::GetLoadedSize()` (at VA 0x006554D0) and compares the result against `1` (`cmp eax, 0x1; jl`).
 * 4. If the size is at least 1, reloads `m_pResHandle` into `ecx`, restores `esi`, and tail-calls `FetchPayload()` (at VA 0x00664DA0) via `jmp`.
 * 5. Otherwise zeroes `eax`, restores `esi`, and returns `0`.
 * 
 * Edge cases and compiler codegen:
 * Null handles or unloaded/empty resources (`size < 1`) safely return `0`. Under MSVC 7.1 `/O2 /Oy`, the final 0-argument member call is tail-call optimized into `pop esi; jmp <rel>`, yielding 14 instructions cleanly.
 */

class CResDataHandle {
public:
    int GetLoadedSize();
    void* FetchPayload();
};

class FCFontMetricsResource {
public:
    int m_nPad00;
    int m_nPad04;
    CResDataHandle* m_pResHandle;

    void* GetMetricsTable();
};

void* FCFontMetricsResource::GetMetricsTable() {
    if (m_pResHandle != 0 && m_pResHandle->GetLoadedSize() >= 1) {
        return m_pResHandle->FetchPayload();
    }
    return 0;
}
