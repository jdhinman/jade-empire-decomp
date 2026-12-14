// Function: je_crt_00500e40
// Address:  0x00500e40 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:24.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500e40
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CCutsceneActor::Reset` in the BioWare cutscene/runtime subsystem (adjacent to cutscene track strings `Base`, `BasePos`, `BaseOrient`, `Name`, `Time`, `Speed`, `Flags`, and `talk`). It resets the actor's bound Aurora scene object if present, then tail-calls the base actor state reset routine.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CCutsceneActor*`) passed in `ecx` and no stack parameters (`jmp` tail-call).
 * - `this + 0x90`: `CAuroraSceneObject* m_pSceneObject` (nullable pointer whose vtable slot 92 at offset `+0x170` is `virtual void ResetTransform()`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Checks whether `m_pSceneObject` at `[esi+0x90]` is non-null (`cmp DWORD PTR [esi+0x90], 0; je`).
 * 3. If non-null, loads `m_pSceneObject` into `ecx`, fetches its vtable pointer into `eax`, and calls `m_pSceneObject->ResetTransform()` via `call DWORD PTR [eax+0x170]`.
 * 4. Restores `ecx = esi`, pops `esi`, and tail-calls `CCutsceneActor::ResetActorState()` (at VA 0x004FFB90).
 * 
 * Edge cases and compiler codegen:
 * Null `m_pSceneObject` skips the virtual call cleanly while still executing `ResetActorState()`. Under MSVC 7.1 `/O2 /Oy`, the final 0-argument member call is tail-call optimized into `pop esi; jmp <rel>`, yielding 10 instructions cleanly.
 */

class CAuroraSceneObject {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual void ReservedSlot65();
    virtual void ReservedSlot66();
    virtual void ReservedSlot67();
    virtual void ReservedSlot68();
    virtual void ReservedSlot69();
    virtual void ReservedSlot70();
    virtual void ReservedSlot71();
    virtual void ReservedSlot72();
    virtual void ReservedSlot73();
    virtual void ReservedSlot74();
    virtual void ReservedSlot75();
    virtual void ReservedSlot76();
    virtual void ReservedSlot77();
    virtual void ReservedSlot78();
    virtual void ReservedSlot79();
    virtual void ReservedSlot80();
    virtual void ReservedSlot81();
    virtual void ReservedSlot82();
    virtual void ReservedSlot83();
    virtual void ReservedSlot84();
    virtual void ReservedSlot85();
    virtual void ReservedSlot86();
    virtual void ReservedSlot87();
    virtual void ReservedSlot88();
    virtual void ReservedSlot89();
    virtual void ReservedSlot90();
    virtual void ReservedSlot91();
    virtual void ResetTransform();
};

class CCutsceneActor {
public:
    unsigned char m_pad00[0x90];
    CAuroraSceneObject* m_pSceneObject;

    void ResetActorState();
    void Reset();
};

void CCutsceneActor::Reset() {
    if (m_pSceneObject != 0) {
        m_pSceneObject->ResetTransform();
    }
    ResetActorState();
}
