// Function: je_game_004b88e0
// Address:  0x004b88e0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:10:22.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b88e0
/*
 * Notes:
 * CGameActor::CanExecuteAction (BioWare_GameLogic.cpp, 58 bytes, __thiscall) determines whether a gameplay actor is permitted to execute an action based on its current action state and a status-effect check on its stats/effect controller.
 * 
 * Parameters & Key Struct Layout (CGameActor in ECX):
 * - +0x00: vtable pointer; virtual slot +0x7c (index 31, GetActorState) returns a pointer to the actor's state block (`CActorState*`), whose `m_nActionState` integer lives at offset `+0x08`.
 * - +0x620: `m_pStats` (`CActorStats*`), pointer to the actor's stats/effect component; `HasStatusEffect(int)` (VA 0x004382f0) adjusts `this` by `+0x128` and tail-jumps to the underlying effect-table query (`0x0058b910`).
 * 
 * Algorithm & Return Value:
 * 1. Initializes `bResult = 1` (action allowed by default).
 * 2. Fetches `nState = GetActorState()->m_nActionState`.
 * 3. If `nState == 5` or `nState < 0` or `nState > 8` (i.e., outside the exempt states `{0, 1, 2, 3, 4, 6, 7, 8}`), queries `m_pStats->HasStatusEffect(1)`.
 * 4. If status effect `1` is active, clears `bResult = 0`; otherwise preserves `bResult = 1` and returns it in `EAX`.
 * 
 * Compiler Codegen Notes:
 * - Initializing the local `int bResult = 1` before the branches causes MSVC 7.1 `/O2` to allocate `bResult` in `edi` (`push edi; mov edi, 1`), tail-duplicate the `bResult = 0` return path (`pop edi; xor eax, eax; pop esi; ret`), and return `mov eax, edi` on the fallthrough path, matching all 26 instructions and 58 bytes with stack_delta 0.
 */

struct CActorState {
    int m_nStateFlags;
    int m_nSubState;
    int m_nActionState;
};

class CActorStats {
public:
    int HasStatusEffect(int nEffectId);
};

class CGameActor {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual CActorState* GetActorState();

    int CanExecuteAction();

    unsigned char m_padActorData[0x61c];
    CActorStats* m_pStats;
};

int CGameActor::CanExecuteAction() {
    int bResult = 1;
    int nState = GetActorState()->m_nActionState;
    if (nState == 5 || nState < 0 || nState > 8) {
        if (m_pStats->HasStatusEffect(1)) {
            bResult = 0;
        }
    }
    return bResult;
}
