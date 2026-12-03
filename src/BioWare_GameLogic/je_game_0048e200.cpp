// Function: je_game_0048e200
// Address:  0x0048e200 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:13.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e200
/*
 * Notes:
 * NWScript virtual machine command handler (CVirtualMachineCmdImplementer::__thiscall, ret 0x8 taking nCommandId and nParameters) in BioWare_GameLogic.cpp. Purpose: pops a target object handle (uint32_t) via CVirtualMachine::StackPopObject (je_crt_00694ca0) and a signed 32-bit integer value via CVirtualMachine::StackPopInteger (je_crt_006948f0) from the global game engine's VM pointer at CGameEngine+0x9c. If either stack pop returns 0, the handler aborts immediately with VM stack-underflow error code -100 (0xFFFFFF9C). Otherwise it copies the popped object ID to a local lookup variable, retrieves the CGameObjectArray pointer at CGameEngine+0xa0, and resolves the target CGameObject* via je_game_004611b0. When the lookup returns a non-null object, it invokes virtual method slot 61 (vtable offset +0xf4) with the raw int32_t value, then converts that signed integer to float via x87 fild/fstp and calls member function je_crt_004bb980(floatValue, 1). If the object ID does not resolve to an active object, both calls are skipped and the handler still returns 0 (success). Codegen rationale: separate early-return checks produce MSVC 13.10's tail-merged inline -100 return block (je/jne around L17-L20), and binding CGameObjectArray* pArray alongside a local lookupId preserves the exact ecx/edx allocation and store-before-push instruction schedule at L21-L26.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPopInteger(int32_t* outValue);
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc31() = 0;
    virtual void VFunc32() = 0;
    virtual void VFunc33() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual void VFunc36() = 0;
    virtual void VFunc37() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc39() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc41() = 0;
    virtual void VFunc42() = 0;
    virtual void VFunc43() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc45() = 0;
    virtual void VFunc46() = 0;
    virtual void VFunc47() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc49() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc51() = 0;
    virtual void VFunc52() = 0;
    virtual void VFunc53() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc55() = 0;
    virtual void VFunc56() = 0;
    virtual void VFunc57() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc59() = 0;
    virtual void VFunc60() = 0;
    virtual void ApplyIntValue(int32_t value) = 0;

    void ApplyFloatValue(float value, int32_t flag);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObjectById(uint32_t* objectId);
};

struct CGameEngine {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CGameEngine* g_pGameEngine;

class CVirtualMachineCmdImplementer {
public:
    int32_t sub_0048e200(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCmdImplementer::sub_0048e200(int32_t nCommandId, int32_t nParameters) {
    uint32_t objectId;
    int32_t value;
    CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
    if (!pVM->StackPopObject(&objectId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&value)) {
        return -100;
    }
    uint32_t lookupId = objectId;
    CGameObjectArray* pArray = g_pGameEngine->m_pObjectArray;
    CGameObject* pObject = pArray->GetGameObjectById(&lookupId);
    if (pObject) {
        pObject->ApplyIntValue(value);
        pObject->ApplyFloatValue((float)value, 1);
    }
    return 0;
}
