// Function: je_game_00444b60
// Address:  0x00444b60 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:12:45.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444b60
/*
 * Notes:
 * CGameObject::VisualEffect_CreateInArea (VA 0x00444b60, 95 bytes, BioWare_GameLogic.cpp, originally inline in c:\backup\bioware\jadepc\warriors\cgameobject.h:308) creates a visual effect within the area currently containing this CGameObject by delegating to the area's visual effect factory.
 * 
 * Parameters and object layout:
 * - this (ECX): CGameObject* instance. Vtable slot 33 (offset +0x84) is virtual CGameArea* GetArea().
 * - 6 stack arguments (24 bytes total, callee-cleaned via ret 0x18): forwarded directly in order to CGameArea::VisualEffect_Create (VA 0x004e4150).
 * - g_pExoBase (at 0x0076c588): global CExoBase* holding CExoDebug* m_pDebug at offset +0x08.
 * 
 * Algorithm and side effects:
 * 1. Calls virtual GetArea() (vtable +0x84) on this.
 * 2. If GetArea() returns NULL, invokes g_pExoBase->m_pDebug->Assert (VA 0x006531f0) with line 0x134 (308), file path "c:\backup\bioware\jadepc\warriors\cgameobject.h", and message starting with "CGameObject::VisualEffect_CreateInArea() Object ".
 * 3. Calls virtual GetArea() a second time (since the assertion macro evaluates GetArea() independently of the forwarding expression) and invokes CGameArea::VisualEffect_Create (VA 0x004e4150) on the returned CGameArea*, passing all 6 incoming arguments and returning its result in EAX.
 * 
 * Edge cases and invariants:
 * - The object is expected to belong to a valid CGameArea before calling VisualEffect_CreateInArea; if GetArea() is NULL and assertion handling continues, dereferencing NULL inside VisualEffect_Create would fault.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Because GetArea() is a virtual call, MSVC cannot CSE the two calls across the assertion check and emits both call dword ptr [reg+0x84] instructions.
 * - Before the second GetArea() call, MSVC interleaves loads and pushes of all 6 stack arguments using edx/eax/ecx so they sit directly on top of the stack for the subsequent __thiscall to CGameArea::VisualEffect_Create.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    int m_nReserved0;
    int m_nReserved4;
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGameArea {
public:
    uint32_t VisualEffect_Create(
        uint32_t nEffectId,
        uint32_t nArg1,
        uint32_t nArg2,
        uint32_t nArg3,
        uint32_t nArg4,
        uint32_t nArg5);
};

class CGameObject {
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
    virtual void VFunc31();
    virtual void VFunc32();
    virtual CGameArea* GetArea();

    uint32_t VisualEffect_CreateInArea(
        uint32_t nEffectId,
        uint32_t nArg1,
        uint32_t nArg2,
        uint32_t nArg3,
        uint32_t nArg4,
        uint32_t nArg5);
};

uint32_t CGameObject::VisualEffect_CreateInArea(
    uint32_t nEffectId,
    uint32_t nArg1,
    uint32_t nArg2,
    uint32_t nArg3,
    uint32_t nArg4,
    uint32_t nArg5)
{
    if (GetArea() == 0) {
        g_pExoBase->m_pDebug->Assert(
            0x134,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::VisualEffect_CreateInArea() Object is not in an area.");
    }
    return GetArea()->VisualEffect_Create(nEffectId, nArg1, nArg2, nArg3, nArg4, nArg5);
}
