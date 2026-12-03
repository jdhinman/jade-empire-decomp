// Function: je_crt_0043b190
// Address:  0x0043b190 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:12:02.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b190
/*
 * Notes:
 * Purpose: Threshold-gated event dispatch method in Engine_Runtime_CRT.cpp (VA 0x0043b190, 131 bytes). It checks whether the owner object has a valid sub-state pointer at +0x524 and, if the scaled threshold (m_pOwner->m_pSubState->m_fThreshold * g_pPhysicsConfig->m_fScale) does not exceed the input float parameter, constructs a 24-byte event payload (type=1, subType=0, value=fInput, position=Vector3(0,0,0)) and dispatches it through the controller dispatcher at +0x80.
 * Struct layout: CRuntimeController holds m_pOwner at +0x04 and m_pDispatcher at +0x80. SOwnerObject holds m_pSubState at +0x524. SSubState holds float m_fThreshold at +0x44. Global g_pPhysicsConfig holds float m_fScale at +0x20. SEventPayload is 24 bytes: int32_t m_nType (+0x00), int32_t m_nSubType (+0x04), float m_fValue (+0x08), Vector3 m_vPos (+0x0C..+0x14).
 * Calling convention: 32-bit x86 __thiscall taking one 32-bit float stack parameter (`ret 0x4`).
 * VC7.1 codegen: Under MSVC .NET 2003 (/O2 /Oy), writing the full dereference chain `this->m_pOwner->m_pSubState->m_fThreshold * g_pPhysicsConfig->m_fScale > fInput` gives the left operand higher AST complexity so VC7.1 emits `fld DWORD PTR [eax+0x44]` (reusing `eax` from the null check via CSE) before `mov edx, ds:<addr>; fmul DWORD PTR [edx+0x20]`, followed by `fcomp [esp+0x28]; fnstsw ax; test ah, 0x41; je exit`. Returning a zero Vector3 from an inline helper materializes the 12-byte stack temporary at [esp+0x00..0x08] alongside the 24-byte payload at [esp+0x0C..0x23] (total 0x24 stack frame).
 */

#include "je_common.h"

struct SPhysicsConfig {
    uint8_t pad00[0x20];
    float m_fScale;
};

extern SPhysicsConfig* g_pPhysicsConfig;

struct SSubState {
    uint8_t pad00[0x44];
    float m_fThreshold;
};

struct SOwnerObject {
    uint8_t pad00[0x524];
    SSubState* m_pSubState;
};

struct SEventPayload {
    int32_t m_nType;
    int32_t m_nSubType;
    float m_fValue;
    Vector3 m_vPos;

    SEventPayload(int32_t nType, int32_t nSubType, float fValue, const Vector3& vPos)
        : m_nType(nType), m_nSubType(nSubType), m_fValue(fValue), m_vPos(vPos) {}
};

struct SEventDispatcher {
    void DispatchEvent(SEventPayload* pPayload);
};

class CRuntimeController {
public:
    uint8_t pad00[0x04];
    SOwnerObject* m_pOwner;
    uint8_t pad08[0x78];
    SEventDispatcher* m_pDispatcher;

    void sub_0043b190(float fInput);
};

static inline Vector3 MakeZeroVec() {
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return v;
}

void CRuntimeController::sub_0043b190(float fInput) {
    if (this->m_pOwner->m_pSubState != 0) {
        if (!(this->m_pOwner->m_pSubState->m_fThreshold * g_pPhysicsConfig->m_fScale > fInput)) {
            Vector3 vZero = MakeZeroVec();
            SEventPayload payload(1, 0, fInput, vZero);
            this->m_pDispatcher->DispatchEvent(&payload);
        }
    }
}
