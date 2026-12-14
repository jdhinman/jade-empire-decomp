// Function: je_crt_00695540
// Address:  0x00695540 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:52:25.619Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695540
/*
 * Notes:
 * Role & Subsystem:
 * Stream/resource reset method on a runtime media/stream controller (`CAudioStreamPlayer::ResetStream`, `Engine_Runtime_CRT.cpp`), called from `0x00695600` to stop the active channel and rebind the player to an empty `CResRef`.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`) with a 16-byte stack frame (`sub esp, 0x10`) holding a temporary 16-byte `CResRef`:
 * - `this + 0x08`: `CAudioStreamChannel* m_pChannel` — polymorphic channel/backend object whose virtual slot 6 (`[eax+0x18]`) stops/resets playback.
 * - `[esp+0x4..0x13]` (after `push esi`): temporary 16-byte `CResourceRef` (`CResRef`) constructed from `""` (`0x006e1635`).
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `this` in `esi` and dispatches virtual slot 6 (`+0x18`) on `m_pChannel` (`[esi+0x8]`) with no null check.
 * 2. Constructs a local 16-byte `CResRef` initialized from the empty string literal `""` (`0x006e1635`) via `CResRef::CResRef(const char*)` (`0x00656c00`).
 * 3. Calls `LoadResource(emptyRef, 0)` (`0x00694f60`) on `this`, passing the address of the local `CResRef` and flag `0`.
 * 4. Restores `esi`, tears down the 16-byte stack frame, and returns.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the original binary omits a `/GS` security cookie because the local 16-byte `CResRef` wrapper does not trigger the `char[>=5]` buffer heuristic; no EH frame is needed since `CResRef` has a trivial destructor.
 */

struct CResourceRef {
    unsigned int m_nWords[4];
    CResourceRef(const char* szName);
};

class CAudioStreamChannel {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void StopStream();
};

class CAudioStreamPlayer {
public:
    unsigned char m_pad00[8];
    CAudioStreamChannel* m_pChannel;

    void LoadResource(const CResourceRef& resRef, int nFlags);
    void ResetStream();
};

void CAudioStreamPlayer::ResetStream() {
    m_pChannel->StopStream();
    CResourceRef emptyRef("");
    LoadResource(emptyRef, 0);
}
