// Function: je_game_00481530
// Address:  0x00481530 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:33:43.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481530
/*
 * Notes:
 * NWScript Virtual Machine command handler in BioWare_GameLogic.cpp (VA 0x00481530, 135 bytes, __stdcall taking 2 unused 32-bit stack arguments nCommandId and nParameters, ret 0x8, 8-byte local stack frame). Purpose: pops a target object ID from the script VM stack, looks up the corresponding game object, checks whether it is a creature, reads an unsigned 16-bit field at offset +0x4F0 of the creature object, and pushes that zero-extended integer back onto the script VM stack. Struct layout and offsets: global GameApp pointer holds VirtualMachine* at +0x9C (cached in ebx across all calls) and GameObjectArray* at +0xA0 (reloaded after the stack pop); GameObject exposes a virtual cast/accessor (AsCreature) at vtable offset +0x18 (slot 6); the returned CreatureData stores the queried uint16_t stat/property at offset +0x4F0. ABI and codegen rationale: initializing nResult = 0 before StackPopObject causes MSVC 2003 to push and zero edi in the prologue, while shrink-wrapping push esi to the post-pop path. Constructing an explicit local ObjectHandle from nObjectId and loading GameObjectArray* into a local pointer before invoking GetGameObject (je_game_00461950) schedules the global reload into eax, the +0xA0 dereference into ecx, and the stack-slot copy before push esi, aligning scratch register allocation (edx/eax) for the two virtual calls at +0x18. The final ternary compiles to MSVC's branchless neg/sbb/and 0x63/add -99 sequence. Edge cases: returns -100 (0xFFFFFF9C, VM stack underflow) if StackPopObject (je_crt_00694ca0) fails; if the looked-up object is null or AsCreature() returns null, pushes the default 0; returns 0 on StackPushInteger (je_crt_00694940) success or -99 (0xFFFFFF9D, VM stack overflow) on failure.
 */

#include "je_common.h"

struct CreatureData {
    uint8_t m_pad000[0x4f0];
    uint16_t m_wStatValue;
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual CreatureData *AsCreature();
};

struct ObjectHandle {
    uint32_t m_nId;
    ObjectHandle(uint32_t nId) : m_nId(nId) {}
};

struct GameObjectArray {
    GameObject *GetGameObject(const ObjectHandle &rHandle);
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t *pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct GameApp {
    uint8_t m_pad00[0x9c];
    VirtualMachine *m_pVirtualMachine;
    GameObjectArray *m_pObjectArray;
};

extern GameApp *g_pGameApp;

int32_t __stdcall sub_00481530(int32_t nCommandId, int32_t nParameters) {
    VirtualMachine *pVM = g_pGameApp->m_pVirtualMachine;
    int32_t nResult = 0;
    uint32_t nObjectId;
    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }
    ObjectHandle hObj(nObjectId);
    GameObjectArray *pArray = g_pGameApp->m_pObjectArray;
    GameObject *pObject = pArray->GetGameObject(hObj);
    if (pObject != 0 && pObject->AsCreature() != 0) {
        nResult = pObject->AsCreature()->m_wStatValue;
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
