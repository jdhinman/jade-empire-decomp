// Function: je_game_0068d610
// Address:  0x0068d610 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:41:15.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068d610
/*
 * Notes:
 * BioWare_GameLogic.cpp derived event/state handler CMiniGameController::HandleEvent at VA 0x0068d610 (96 bytes, 38 instructions) that guards delegation to base handler je_game_0068ccc0 against active/busy states across 5 tracked polymorphic sub-objects before broadcasting a 2.0f parameter update to all 5 units. Calling convention: __thiscall with `this` in ECX, 1 stack argument `void* pEvent` at [esp+0x4] (callee-cleaned via `ret 0x4`), returning `bool` in AL. Struct layouts: CMiniGameController holds an array of 5 polymorphic object pointers `CSubUnit* m_apUnits[5]` at offset +0x168 (`lea esi, [ecx+0x168]`). Each CSubUnit has its vtable pointer at +0x00 and an integer state field `m_nState` at +0x04; vtable slot 9 (byte offset +0x24) is `virtual void SetValue(float fVal)` (invoked with IEEE-754 2.0f == 0x40000000). Algorithm, callees, and invariants: initializes `bOpened = false` (pre-zeroing AL before the first loop) and scans `m_apUnits[0..4]` for any unit with `m_nState` equal to 1, 2, or 4. If any unit is in a busy state, it exits early returning `false` without invoking `HandleEventBase` (je_game_0068ccc0). If all 5 units are ready, it calls `je_game_0068ccc0(pEvent)` (which handles the base event, shows TLK 0x1D28A overlay/VO, and starts a 2.0s timer); only if `HandleEventBase` returns `true` does it iterate all 5 units invoking vtable+0x24 with 2.0f, then returns the saved boolean result. All 5 pointers in `m_apUnits[0..4]` are dereferenced unconditionally without null checks, so callers/modders must ensure all 5 slots are populated before invoking this handler. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: declaring `int i = 0` outside the `for` header and loading `CSubUnit* pUnit = m_apUnits[i]` inside the loop breaks the `/G7` register-allocator tie between `ebx` (loop counter `i`, incremented via `add ebx, 1`) and `edi` (strength-reduced pointer `&m_apUnits[i]`, advanced via `add edi, 4`), while the single-exit `bOpened`/`bReady` control flow preserves `xor al, al` before loop 1, `mov bl, al; test bl, bl; je` after `je_game_0068ccc0`, and the down-counting `sub edi, 1; jne` second loop.
 */

class CSubUnit {
public:
    int m_nState;

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void SetValue(float fVal);
};

class CMiniGameController {
public:
    unsigned char m_pad00[0x168];
    CSubUnit* m_apUnits[5];

    bool HandleEventBase(void* pEvent);
    bool HandleEvent(void* pEvent);
};

bool CMiniGameController::HandleEvent(void* pEvent) {
    bool bOpened = false;
    bool bReady = true;
    int i = 0;
    for (; i < 5; i++) {
        CSubUnit* pUnit = m_apUnits[i];
        if (pUnit->m_nState == 1 || pUnit->m_nState == 2 || pUnit->m_nState == 4) {
            bReady = false;
            break;
        }
    }
    if (bReady) {
        bOpened = HandleEventBase(pEvent);
        if (bOpened) {
            for (int j = 0; j < 5; j++) {
                m_apUnits[j]->SetValue(2.0f);
            }
        }
    }
    return bOpened;
}
