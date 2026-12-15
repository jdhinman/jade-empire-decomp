// Function: je_game_0045c5b0
// Address:  0x0045c5b0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:43:37.131Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c5b0
/*
 * Notes:
 * CJEActorController::GetTargetPosition (0x0045c5b0, BioWare_GameLogic.cpp) is a 63-byte virtual __thiscall method on an actor/AI controller that retrieves the 3D world-space position of the controller's current target object, returning a CVector3 by value.
 * 
 * Layout & Parameters:
 * - Implicit `this` in ECX points to `CJEActorController` with creature proxy pointer `m_pCreature` at offset +0x90.
 * - Because `CVector3` (12 bytes) is returned by value, MSVC x86 `__thiscall` passes a hidden return-buffer pointer at `[esp+0x8]` (`ret 0x4`) and returns that pointer in EAX.
 * - `CJECreatureProxy::GetTargetObject` is called through vtable offset +0x28 (slot 10) returning `CJEGameObject*`.
 * - `CJEGameObject::GetPosition` is called through vtable offset +0x15c (slot 87), receiving the forwarded hidden output pointer.
 * 
 * Algorithm & Edge Cases:
 * - If `m_pCreature` is null, or `m_pCreature->GetTargetObject()` returns null, writes `(0.0f, 0.0f, 0.0f)` into the hidden return buffer and returns.
 * - Otherwise forwards the return buffer directly to `pTarget->GetPosition()`.
 * 
 * Codegen Notes:
 * - A 3-float `CVector3` constructor enables MSVC 7.1 RVO directly into `[esp+0x8]` (`stack_delta == 0`).
 * - Two separate early-return null checks cause MSVC 7.1 to merge both zero-vector returns into one block before the `GetPosition` call, reusing `xor esi, esi` for comparisons and stores.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CJEGameObject {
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
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual CVector3 GetPosition(); // +0x15c (slot 87)
};

class CJECreatureProxy {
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
    virtual CJEGameObject* GetTargetObject(); // +0x28 (slot 10)
};

class CJEActorController {
public:
    unsigned char m_pad00[0x90];
    CJECreatureProxy* m_pCreature; // +0x90

    CVector3 GetTargetPosition();
};

CVector3 CJEActorController::GetTargetPosition()
{
    if (m_pCreature == 0) {
        return CVector3(0.0f, 0.0f, 0.0f);
    }
    CJEGameObject* pTarget = m_pCreature->GetTargetObject();
    if (pTarget == 0) {
        return CVector3(0.0f, 0.0f, 0.0f);
    }
    return pTarget->GetPosition();
}
