// Function: je_crt_00500e10
// Address:  0x00500e10 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:45.724Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500e10
/*
 * Notes:
 * Subsystem & Role:
 * Virtual shutdown/cleanup method (`CStalk::ShutdownEffect`, vtable entry `0x006f47f4`, adjacent to `talk`, `CStalk`, and `visualeffect`) in `Engine_Runtime_CRT.cpp` that stops the attached visual effect target at offset `+0x90` (if present) and tail-calls the base shutdown handler (`0x004ffb70`).
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, tail-call return):
 * - `this + 0x90` (`m_pEffectTarget`): pointer to polymorphic `CAurVisualEffectTarget` whose virtual slot 91 (`+0x16c`) stops the effect.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Compares `m_pEffectTarget` (`[esi+0x90]`) against `NULL`. If non-null, loads it into `ECX`, loads its vtable pointer `[ecx]` into `EAX`, and dispatches virtual slot 91 (`call DWORD PTR [eax+0x16c]`).
 * 3. Restores `ECX = ESI`, pops `ESI`, and tail-calls `CStalkBase::OnShutdown()` (`jmp 0x004ffb70`).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, `if (m_pEffectTarget != 0) m_pEffectTarget->StopVisualEffect(); CStalkBase::OnShutdown();` emits `cmp DWORD PTR [esi+0x90], 0x0` followed by a sibling tail-call `jmp`, matching all 10 instructions (34 bytes) with zero stack delta.
 */

class CAurVisualEffectTarget {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot90() = 0;
    virtual void StopVisualEffect() = 0;
};

class CStalkBase {
public:
    void OnShutdown();
};

class CStalk : public CStalkBase {
public:
    unsigned char m_pad00[0x90];
    CAurVisualEffectTarget* m_pEffectTarget;

    void ShutdownEffect();
};

void CStalk::ShutdownEffect() {
    if (m_pEffectTarget != 0) {
        m_pEffectTarget->StopVisualEffect();
    }
    CStalkBase::OnShutdown();
}
