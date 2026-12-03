// Function: je_crt_0055ed30
// Address:  0x0055ed30 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:16.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ed30
/*
 * Notes:
 * Purpose: ActorComponent::sub_0055ed30 (VA 0x0055ed30, 143 bytes) is a null-guarded forwarding method called by je_crt_0055edc0 and je_crt_00561cd0. It queries the actor's animation controller via an inline getter and, if present, forwards a 12-byte non-trivial value parameter (AnimDescriptor) to je_anim_0056dff0.
 * 
 * Struct offsets & virtual calls:
 * - ActorComponent +0x28: pointer to ActorProvider interface; vtable slot 0 (+0x00) returns ActorObject*.
 * - ActorObject +0x8c: pointer to CharacterState sub-object.
 * - CharacterState +0x17c: pointer to AnimController target (null-checked before dispatch).
 * - Callees: je_crt_00653540 is the 12-byte AnimDescriptor copy constructor (__thiscall), je_anim_0056dff0 is AnimController::ApplyAnim(AnimDescriptor) (__thiscall, ret 0xc), and je_render_005a1a50 is ~AnimDescriptor() (__thiscall).
 * 
 * ABI & SEH codegen rationale: Under MSVC .NET 2003 (/O2 /EHsc), the callee destroys by-value class arguments (ret 0xc), establishing an fs:0x0 SEH frame with EH state 0 at entry and unwinding anim via ~AnimDescriptor at exit (state -1). Using an inline getter GetAnimController() explains both the redundant second virtual call to GetActor() and the exact EH state transition (0 -> 1 before GetActor(), 1 -> 0 before ApplyAnim) protecting the stack-allocated temporary copy tracked at [esp+0x10].
 * 
 * Edge cases: If m_pAnimController is null, the function skips copy-construction and dispatch and directly destroys the incoming AnimDescriptor parameter. Callers must ensure m_pProvider, the returned ActorObject*, and m_pState are non-null, as only m_pAnimController (+0x17c) is checked.
 */

#include "je_common.h"

struct AnimDescriptor {
    uint32_t m_field00;
    uint32_t m_field04;
    uint32_t m_field08;

    AnimDescriptor(const AnimDescriptor& other);
    ~AnimDescriptor();
};

struct AnimController {
    void ApplyAnim(AnimDescriptor anim);
};

struct CharacterState {
    uint8_t m_pad00[0x17c];
    AnimController* m_pAnimController;
};

struct ActorObject {
    uint8_t m_pad00[0x8c];
    CharacterState* m_pState;
};

struct ActorProvider {
    virtual ActorObject* GetActor() = 0;
};

struct ActorComponent {
    uint8_t m_pad00[0x28];
    ActorProvider* m_pProvider;

    AnimController* GetAnimController() const {
        return m_pProvider->GetActor()->m_pState->m_pAnimController;
    }

    void sub_0055ed30(AnimDescriptor anim);
};

void ActorComponent::sub_0055ed30(AnimDescriptor anim) {
    if (GetAnimController() != 0) {
        GetAnimController()->ApplyAnim(anim);
    }
}
