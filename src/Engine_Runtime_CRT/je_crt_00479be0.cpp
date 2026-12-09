// Function: je_crt_00479be0
// Address:  0x00479be0 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:27:35.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479be0
/*
 * Notes:
 * CGameObject::AddAction (0x00479be0, 164 bytes, __thiscall, 26 stack args, ret 0x68) is a virtual-dispatch forwarding wrapper in the Aurora object action-queue subsystem that enqueues a parameterized game action onto the object's action queue if one exists.
 * 
 * Parameters & object layout:
 * - 26 four-byte stack parameters (0x68 bytes total): nActionID, nGroupID, followed by twelve (nTypeN, pParamN) action parameter pairs matching BioWare's CNWSObject::AddAction ABI.
 * - CGameObject vtable slot 31 (+0x7C): virtual CActionQueue* GetActionQueue().
 * - CActionQueue::AddAction (0x004da480): destination __thiscall method accepting the identical 26-argument signature.
 * 
 * Algorithm & side effects:
 * 1. Calls this->GetActionQueue() through vtable offset +0x7C.
 * 2. If NULL, returns immediately without modifying game state.
 * 3. Otherwise pushes all 26 arguments onto the stack, re-invokes this->GetActionQueue() via vtable offset +0x7C to obtain the receiver pointer, and forwards directly to CActionQueue::AddAction.
 * 
 * Compiler codegen:
 * - Because the result of the null-check call is not cached in a local variable, MSVC 7.1 emits all 26 right-to-left stack argument pushes in a rotating EAX/ECX/EDX pipeline (`mov reg, [esp+0x64]; push reg`) prior to the second virtual call to GetActionQueue().
 * - Zero local stack frame is needed; only ESI is preserved to hold `this` across the two virtual calls.
 */

#include "je_common.h"

struct CActionQueue {
    void AddAction(
        uint32_t nActionID, uint32_t nGroupID,
        uint32_t nType1, void* pParam1,
        uint32_t nType2, void* pParam2,
        uint32_t nType3, void* pParam3,
        uint32_t nType4, void* pParam4,
        uint32_t nType5, void* pParam5,
        uint32_t nType6, void* pParam6,
        uint32_t nType7, void* pParam7,
        uint32_t nType8, void* pParam8,
        uint32_t nType9, void* pParam9,
        uint32_t nType10, void* pParam10,
        uint32_t nType11, void* pParam11,
        uint32_t nType12, void* pParam12);
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CActionQueue* GetActionQueue(); // +0x7C (slot 31)

    void AddAction(
        uint32_t nActionID, uint32_t nGroupID,
        uint32_t nType1, void* pParam1,
        uint32_t nType2, void* pParam2,
        uint32_t nType3, void* pParam3,
        uint32_t nType4, void* pParam4,
        uint32_t nType5, void* pParam5,
        uint32_t nType6, void* pParam6,
        uint32_t nType7, void* pParam7,
        uint32_t nType8, void* pParam8,
        uint32_t nType9, void* pParam9,
        uint32_t nType10, void* pParam10,
        uint32_t nType11, void* pParam11,
        uint32_t nType12, void* pParam12);
};

void CGameObject::AddAction(
    uint32_t nActionID, uint32_t nGroupID,
    uint32_t nType1, void* pParam1,
    uint32_t nType2, void* pParam2,
    uint32_t nType3, void* pParam3,
    uint32_t nType4, void* pParam4,
    uint32_t nType5, void* pParam5,
    uint32_t nType6, void* pParam6,
    uint32_t nType7, void* pParam7,
    uint32_t nType8, void* pParam8,
    uint32_t nType9, void* pParam9,
    uint32_t nType10, void* pParam10,
    uint32_t nType11, void* pParam11,
    uint32_t nType12, void* pParam12)
{
    if (GetActionQueue() != 0) {
        GetActionQueue()->AddAction(
            nActionID, nGroupID,
            nType1, pParam1,
            nType2, pParam2,
            nType3, pParam3,
            nType4, pParam4,
            nType5, pParam5,
            nType6, pParam6,
            nType7, pParam7,
            nType8, pParam8,
            nType9, pParam9,
            nType10, pParam10,
            nType11, pParam11,
            nType12, pParam12);
    }
}
