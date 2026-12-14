// Function: je_crt_004d8f40
// Address:  0x004d8f40 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:11:38.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8f40
/*
 * Notes:
 * CGameEntity::EvaluateAICondition (VA 0x004d8f40, 44 bytes) is a __thiscall forwarding wrapper in `Engine_Runtime_CRT.cpp` (invoked by AI subsystem caller VA 0x004dcfb0) that safely delegates a condition/query check to an entity's virtual AI controller subobject.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to a polymorphic game entity (`CGameEntity`) whose vtable slot 31 (offset `0x7c`) implements `GetAIController()`.
 * - `nConditionId` (`[esp+0x4]` on entry, callee-cleaned via `ret 0x4`): 32-bit integer argument forwarded to `CAIController::CheckCondition(int)` (VA 0x004dd080).
 * 
 * Algorithm and Side Effects:
 * 1. Saves `this` in `esi` and calls the virtual getter at vtable offset `0x7c` (`GetAIController()`).
 * 2. If the returned pointer is null, returns `1` immediately via an inline early-return epilogue (`mov eax, 1; pop esi; ret 0x4`).
 * 3. Otherwise invokes `GetAIController()` a second time and forwards `nConditionId` to `CAIController::CheckCondition(nConditionId)`, returning its integer result directly.
 * 
 * Compiler Codegen:
 * - Calling `GetAIController()` directly in both the `if (!GetAIController())` guard and the `return GetAIController()->CheckCondition(nConditionId);` expression reproduces MSVC 7.1's exact double virtual dispatch and right-to-left evaluation order (pushing `nConditionId` before invoking the second virtual call).
 */

class CAIController {
public:
    int CheckCondition(int nConditionId);
};

class CGameEntity {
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
    virtual CAIController* GetAIController();

    int EvaluateAICondition(int nConditionId);
};

int CGameEntity::EvaluateAICondition(int nConditionId) {
    if (!GetAIController()) {
        return 1;
    }
    return GetAIController()->CheckCondition(nConditionId);
}
