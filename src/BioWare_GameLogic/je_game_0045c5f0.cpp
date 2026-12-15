// Function: je_game_0045c5f0
// Address:  0x0045c5f0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:42:48.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c5f0
/*
 * Notes:
 * CGameObject::GetTargetPosition (BioWare_GameLogic.cpp, VA 0x0045C5F0) is a __thiscall method returning a 12-byte 3D position vector (CVector3) by value via MSVC's hidden return-struct pointer (__$ReturnUdt at [esp+4], callee-cleaned with `ret 0x4`).
 * 
 * Layout and parameters:
 * - `this` (ECX): pointer to a game object holding a controller pointer `m_pController` at offset `+0x90`.
 * - Hidden return pointer (`[esp+4]` on entry): caller-allocated `CVector3` destination buffer; also returned in EAX.
 * 
 * Algorithm and side effects: if `m_pController` (+0x90) is null, writes `(0.0f, 0.0f, 0.0f)` into the return buffer and returns it. Otherwise, performs a virtual call through `m_pController` vtable slot 10 (`+0x28`, `GetControlledEntity()`) to obtain a `CGameEntity*`. If that entity pointer is null, it likewise returns the zero vector. When non-null, it forwards the hidden return pointer to the entity's virtual `GetPosition()` method at vtable slot 88 (`+0x160`) and returns the populated buffer pointer in EAX.
 * 
 * Edge cases and invariants: safely handles both detached controllers (`m_pController == NULL`) and controllers without a bound entity by returning a zeroed 3D vector without dereferencing null pointers.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): `esi` is zeroed once (`xor esi, esi`) and shared across both null checks and the three 32-bit zero stores (IEEE-754 `0.0f` is bit-pattern 0). Early-return structure places the zero-vector block directly after `jne` before the delegated `GetPosition()` tail, eliminating redundant return-value copies via RVO.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

#define VTABLE_PAD_1(p) virtual void Pad_##p() = 0;
#define VTABLE_PAD_4(p) VTABLE_PAD_1(p##_0) VTABLE_PAD_1(p##_1) VTABLE_PAD_1(p##_2) VTABLE_PAD_1(p##_3)
#define VTABLE_PAD_16(p) VTABLE_PAD_4(p##_0) VTABLE_PAD_4(p##_1) VTABLE_PAD_4(p##_2) VTABLE_PAD_4(p##_3)

class CGameEntity {
public:
    VTABLE_PAD_16(a)
    VTABLE_PAD_16(b)
    VTABLE_PAD_16(c)
    VTABLE_PAD_16(d)
    VTABLE_PAD_16(e)
    VTABLE_PAD_4(f)
    VTABLE_PAD_4(g)
    virtual CVector3 GetPosition() = 0; // slot 88 (0x160)
};

class CGameController {
public:
    VTABLE_PAD_4(a)
    VTABLE_PAD_4(b)
    VTABLE_PAD_1(c0)
    VTABLE_PAD_1(c1)
    virtual CGameEntity* GetControlledEntity() = 0; // slot 10 (0x28)
};

class CGameObject {
public:
    unsigned char m_pad00[0x90];
    CGameController* m_pController;

    CVector3 GetTargetPosition();
};

CVector3 CGameObject::GetTargetPosition() {
    if (m_pController == 0) {
        return CVector3();
    }
    CGameEntity* pEntity = m_pController->GetControlledEntity();
    if (pEntity == 0) {
        return CVector3();
    }
    return pEntity->GetPosition();
}
