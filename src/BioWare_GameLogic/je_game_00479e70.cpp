// Function: je_game_00479e70
// Address:  0x00479e70 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:04:14.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479e70
/*
 * Notes:
 * Subsystem & Role:
 * Game logic entity string-accessor method in BioWare_GameLogic.cpp (CGameLogicEntity::GetCurrentStateName). Queries a polymorphic game-logic entity for its associated state-node sub-object and returns that sub-object's current active state name as a CExoString by value, falling back to an empty string when no state node is attached.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall with `this` passed in ECX and a caller-allocated hidden return-value pointer (`CExoString*`) passed on the stack at `[esp+0x04]` (cleaned by callee via `ret 0x4`). Returns the hidden `CExoString*` address in EAX after constructing the result in place.
 * 
 * Struct Layout & Virtual Dispatch:
 * - Dispatches through the entity vtable at byte offset `0x7C` (virtual slot 31, `GetStateNode()`) to retrieve a `CGameStateNode*`.
 * - The returned `CGameStateNode` delegates to `GetActiveStateName()`, which validates an internal sub-table pointer at `+0x74` and, when present, copies the active entry's `CExoString` from its array element table (`+0x08`, bounded by count `+0x04` and active index `+0x38`).
 * - `CExoString` is a 12-byte engine string type (`char* m_sString` at `+0x00`, `uint32_t m_nBufferLength` at `+0x04`, `uint32_t m_nAllocTag` at `+0x08`) with a non-trivial destructor and `CExoString(const char*)` constructor.
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Calls `this->GetStateNode()` via vtable offset `0x7C` and tests the result against NULL.
 * 2. If non-NULL, calls `this->GetStateNode()` a second time (result is not cached in a local variable) and invokes `GetActiveStateName()` on the returned pointer, forwarding the caller's hidden return slot directly so the callee constructs the `CExoString` in place.
 * 3. If NULL, constructs `CExoString("")` directly into the caller's hidden return slot using the static empty string literal.
 * Because `GetStateNode()` is invoked twice on the non-NULL path, any subclass override of slot 31 must be idempotent and side-effect free.
 * 
 * Compiler Codegen Notes:
 * Because `CExoString` has a non-trivial destructor and the function has two separate return paths, MSVC .NET 2003 (`/O2 /EHsc`) reserves a 4-byte stack slot (`push ecx`) and initializes `[esp+0x04]` to `0` as the implicit return-value construction tracking flag, while omitting an `fs:[0]` SEH registration frame because no local unwindable objects exist after return-slot construction. The non-NULL branch saves the hidden return pointer in `edi` (pushing `edi` lazily inside the branch), while the NULL branch reuses `esi` after `this` is no longer needed.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* pSource);
    ~CExoString();
};

class CGameStateNode {
public:
    CExoString GetActiveStateName();
};

class CGameLogicEntity {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CGameStateNode* GetStateNode();

    CExoString GetCurrentStateName();
};

CExoString CGameLogicEntity::GetCurrentStateName() {
    if (GetStateNode() != NULL) {
        return GetStateNode()->GetActiveStateName();
    }
    return CExoString("");
}
