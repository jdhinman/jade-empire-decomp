// Function: je_game_004b81b0
// Address:  0x004b81b0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:01:49.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b81b0
/*
 * Notes:
 * CSWGameObjectBase::QueryComponentDefaultState (BioWare_GameLogic.cpp) is a __thiscall convenience wrapper that queries a game object's polymorphic sub-component via virtual slot 51 (+0xCC) and, if present, delegates to that component's vtable slot 0 with six zero-initialized parameters.
 * 
 * Struct layout (this in ECX):
 * - +0x00: vtable pointer — slot 51 (offset +0xCC) is virtual CAurSubComponent* GetSubComponent().
 * - CAurSubComponent +0x00: vtable pointer — slot 0 (offset +0x00) is virtual int QueryDefaultState(int, int, int, int, int, int).
 * 
 * Parameters and behavior:
 * - Takes no stack arguments (plain ret) and returns a 32-bit integer in EAX.
 * - Calls GetSubComponent() first to check for a non-null component pointer.
 * - If NULL, returns 0 immediately.
 * - If non-null, calls GetSubComponent() a second time without caching the pointer and invokes QueryDefaultState(0, 0, 0, 0, 0, 0) on the returned interface, forwarding its return value.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Preserves this in ESI across the repeated virtual calls because a virtual call may have side effects and cannot be CSE-eliminated.
 * - Pushes six immediate 0x0 values for the callee-cleaned __thiscall dispatch and emits separate pop esi; ret epilogues for the non-null and null paths.
 */

#include "je_common.h"

class CAurSubComponent {
public:
    virtual int QueryDefaultState(int a0, int a1, int a2, int a3, int a4, int a5) = 0;
};

class CSWGameObjectBase {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual CAurSubComponent* GetSubComponent();

    int QueryComponentDefaultState();
};

int CSWGameObjectBase::QueryComponentDefaultState()
{
    if (GetSubComponent()) {
        return GetSubComponent()->QueryDefaultState(0, 0, 0, 0, 0, 0);
    }
    return 0;
}
