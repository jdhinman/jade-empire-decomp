// Function: je_game_004b6ae0
// Address:  0x004b6ae0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:18.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6ae0
/*
 * Notes:
 * Game object state reset helper in `BioWare_GameLogic.cpp` (`CSWGameCreature::ResetPendingControllerState`) that clears a pending integer field at offset +0x71c and removes entry ID `0x1f50` (8016) from the sub-controller returned by virtual vtable slot 33 (+0x84).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, takes no stack arguments, returns `void` (`ret`).
 * 
 * Algorithm and side effects:
 * 1. Clears `this->m_nPendingState` at offset +0x71c to 0.
 * 2. Evaluates `GetController()->RemoveById(0x1f50)`:
 *    - Calls virtual `GetController()` at vtable offset +0x84 (slot 33) with zero stack arguments, returning a `CSWSubController*` in EAX.
 *    - Moves that pointer into ECX and calls `CSWSubController::RemoveById(0x1f50)` (`__thiscall`, 1 `unsigned short` stack argument cleaned by callee via `ret 0x4`).
 * 
 * Edge cases and codegen notes:
 * - Under MSVC 7.1 `/O2`, the compiler evaluates the argument `0x1f50` (`push 0x1f50`) BEFORE calling the zero-argument `GetController()` virtual method; because `GetController()` cleans 0 bytes, `0x1f50` remains at the top of the stack for `RemoveById(0x1f50)`, which also prevents tail-call conversion.
 * - Assumes `GetController()` returns a valid non-null pointer. Exact 31-byte, 7-instruction match (`stack_delta=0`).
 */

class CSWSubController {
public:
    void RemoveById(unsigned short nId);
};

class CSWGameCreature {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual CSWSubController* GetController();

    unsigned char m_pad04[0x718];
    int m_nPendingState;

    void ResetPendingControllerState();
};

void CSWGameCreature::ResetPendingControllerState() {
    m_nPendingState = 0;
    GetController()->RemoveById(0x1f50);
}
