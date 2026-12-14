// Function: je_crt_004ffb70
// Address:  0x004ffb70 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:18.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffb70
/*
 * Notes:
 * CObjectProxy::TriggerPrimaryAction (0x004ffb70, 18 B) is a null-guarded virtual forwarding thunk that delegates a zero-argument action call to an attached delegate object stored at offset +0x40.
 * 
 * Parameters & struct layout:
 * - `__thiscall` taking no arguments (`this` in `ecx`, `ret` with 0 stack cleanup).
 * - `CObjectProxy`: holds `CObjectDelegate* m_pDelegate` at offset `+0x40`.
 * - `CObjectDelegate`: virtual method `OnActionPrimary()` at vtable offset `+0x16c` (slot 91).
 * 
 * Algorithm & side effects:
 * 1. Checks `m_pDelegate != NULL` (`cmp DWORD PTR [ecx+0x40], 0`).
 * 2. If non-null, loads `this = m_pDelegate`, fetches its vtable pointer into `eax`, and tail-jumps directly to `vtable[0x16c]`.
 * 3. If null, returns immediately with no side effects.
 * 
 * Codegen notes:
 * Under MSVC 7.1 `/O2`, a void-returning null-guarded virtual call with identical stack frame compiles to a tail call (`jmp DWORD PTR [eax+0x16c]`), avoiding any stack frame or callee-saved register spills. Paired with sibling forwarder `0x004ffb90` (vtable `+0x170`).
 */

struct CObjectDelegate {
    virtual void Pad000();
    virtual void Pad004();
    virtual void Pad008();
    virtual void Pad00c();
    virtual void Pad010();
    virtual void Pad014();
    virtual void Pad018();
    virtual void Pad01c();
    virtual void Pad020();
    virtual void Pad024();
    virtual void Pad028();
    virtual void Pad02c();
    virtual void Pad030();
    virtual void Pad034();
    virtual void Pad038();
    virtual void Pad03c();
    virtual void Pad040();
    virtual void Pad044();
    virtual void Pad048();
    virtual void Pad04c();
    virtual void Pad050();
    virtual void Pad054();
    virtual void Pad058();
    virtual void Pad05c();
    virtual void Pad060();
    virtual void Pad064();
    virtual void Pad068();
    virtual void Pad06c();
    virtual void Pad070();
    virtual void Pad074();
    virtual void Pad078();
    virtual void Pad07c();
    virtual void Pad080();
    virtual void Pad084();
    virtual void Pad088();
    virtual void Pad08c();
    virtual void Pad090();
    virtual void Pad094();
    virtual void Pad098();
    virtual void Pad09c();
    virtual void Pad0a0();
    virtual void Pad0a4();
    virtual void Pad0a8();
    virtual void Pad0ac();
    virtual void Pad0b0();
    virtual void Pad0b4();
    virtual void Pad0b8();
    virtual void Pad0bc();
    virtual void Pad0c0();
    virtual void Pad0c4();
    virtual void Pad0c8();
    virtual void Pad0cc();
    virtual void Pad0d0();
    virtual void Pad0d4();
    virtual void Pad0d8();
    virtual void Pad0dc();
    virtual void Pad0e0();
    virtual void Pad0e4();
    virtual void Pad0e8();
    virtual void Pad0ec();
    virtual void Pad0f0();
    virtual void Pad0f4();
    virtual void Pad0f8();
    virtual void Pad0fc();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10c();
    virtual void Pad110();
    virtual void Pad114();
    virtual void Pad118();
    virtual void Pad11c();
    virtual void Pad120();
    virtual void Pad124();
    virtual void Pad128();
    virtual void Pad12c();
    virtual void Pad130();
    virtual void Pad134();
    virtual void Pad138();
    virtual void Pad13c();
    virtual void Pad140();
    virtual void Pad144();
    virtual void Pad148();
    virtual void Pad14c();
    virtual void Pad150();
    virtual void Pad154();
    virtual void Pad158();
    virtual void Pad15c();
    virtual void Pad160();
    virtual void Pad164();
    virtual void Pad168();
    virtual void OnActionPrimary(); // +0x16c
};

struct CObjectProxy {
    unsigned char m_pad00[0x40];
    CObjectDelegate* m_pDelegate; // +0x40

    void TriggerPrimaryAction();
};

void CObjectProxy::TriggerPrimaryAction() {
    if (m_pDelegate != 0) {
        m_pDelegate->OnActionPrimary();
    }
}
