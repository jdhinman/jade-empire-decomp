// Function: je_res_004743c0
// Address:  0x004743c0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:00:50.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_004743c0
/*
 * Notes:
 * Role & Subsystem: Free __cdecl script-property setter wrapper in Resource_Scripting.cpp that performs a read-modify-write update on a paired property of a polymorphic scriptable target object, replacing only the second component while preserving the first.
 * 
 * Parameters & Struct Layout: Uses __cdecl (caller cleans stack; returns void via plain ret). Takes nNewSecond (32-bit value at [esp+0x4] on entry) and pTarget (CScriptPropertyTarget* at [esp+0x8] on entry). Dispatches two __thiscall virtual methods through pTarget's vtable at offset +0x0: slot 14 (+0x38, GetPropertyPair(int&, int&)) and slot 15 (+0x3c, SetPropertyPair(int, int)).
 * 
 * Algorithm & Side Effects: Declares two local 32-bit integers (nFirst, nSecond), calls pTarget->GetPropertyPair(nFirst, nSecond) to fetch the existing pair, discards nSecond, and calls pTarget->SetPropertyPair(nFirst, nNewSecond) to commit the updated pair back to pTarget.
 * 
 * Edge Cases & Invariants: pTarget is dereferenced unconditionally without a null check. Because vtable pointer [esi] is reloaded before the second virtual call, GetPropertyPair may legally mutate state on pTarget without stale vtable assumptions, though pTarget itself must remain valid.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) allocates only 4 bytes of local stack space via push ecx (for nSecond at [esp+0x4]) and copies pTarget into ESI, freeing pTarget's dead incoming stack slot ([esp+0x10] after push ecx/push esi) so nFirst is packed directly into it (lea edx, [esp+0x14] after push ecx for &nSecond). Both virtual calls are __thiscall callee-cleaned (8 bytes each), ending with pop esi, pop ecx, ret.
 */

#include "je_common.h"

class CScriptPropertyTarget {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void GetPropertyPair(int& nFirst, int& nSecond) = 0;
    virtual void SetPropertyPair(int nFirst, int nSecond) = 0;
};

void __cdecl UpdateSecondPropertyValue(int nNewSecond, CScriptPropertyTarget* pTarget) {
    int nFirst;
    int nSecond;
    pTarget->GetPropertyPair(nFirst, nSecond);
    pTarget->SetPropertyPair(nFirst, nNewSecond);
}
