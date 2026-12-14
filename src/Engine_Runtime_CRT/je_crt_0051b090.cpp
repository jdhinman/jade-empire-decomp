// Function: je_crt_0051b090
// Address:  0x0051b090 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:07:55.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b090
/*
 * Notes:
 * BioWare Aurora Engine runtime dispatch helper (Engine_Runtime_CRT.cpp, VA 0x0051b090, 38 bytes): `void DispatchCurrentTimestamp(CTimeObserver* pObserver)`, a `__cdecl` helper that queries a 64-bit value from the global application context's provider at `+0xd0` and forwards it to a virtual observer callback.
 * 
 * Parameters & Layout:
 * - `CTimeObserver* pObserver` (`[esp+0x04]`): nullable interface pointer whose vtable slot `+0x08` (slot 2) exposes `virtual void UpdateTimestamp(uint64_t nTimestamp)`.
 * - `g_pAppContext` (VA 0x0076c924): global application context pointer; field `m_pTimeProvider` at offset `+0xd0` points to `CTimeProvider`.
 * - `CTimeProvider::GetCurrentTimestamp()` (VA 0x004a5750): `__thiscall` method returning a 64-bit value (`uint64_t` or 8-byte POD struct) in `edx:eax`.
 * 
 * Algorithm & Side Effects:
 * - If `pObserver` is null, returns immediately with no side effects.
 * - Otherwise, loads `g_pAppContext->m_pTimeProvider`, calls `GetCurrentTimestamp()` to obtain the 64-bit value in `edx:eax`, and passes it to `pObserver->UpdateTimestamp(nTimestamp)` via vtable slot `+0x08`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Saves `esi` in the prologue and checks `test esi, esi; je` to skip the body when null.
 * - Shrink-wraps `push edi` / `pop edi` inside the non-null branch: `edi` holds `pObserver`'s vtable pointer across the `push edx; push eax; mov ecx, esi; call DWORD PTR [edi+0x8]` sequence without needing an extra stack frame.
 */

class CTimeProvider {
public:
    uint64_t GetCurrentTimestamp();
};

class CAppContext {
public:
    unsigned char m_pad00[0xd0];
    CTimeProvider* m_pTimeProvider;
};

extern CAppContext* g_pAppContext;

class CTimeObserver {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void UpdateTimestamp(uint64_t nTimestamp) = 0;
};

void DispatchCurrentTimestamp(CTimeObserver* pObserver) {
    if (pObserver != 0) {
        uint64_t nTimestamp = g_pAppContext->m_pTimeProvider->GetCurrentTimestamp();
        pObserver->UpdateTimestamp(nTimestamp);
    }
}
