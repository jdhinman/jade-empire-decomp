// Function: je_game_004f6230
// Address:  0x004f6230 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:16:10.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f6230
/*
 * Notes:
 * CGameControllerHolder::`scalar deleting destructor'(unsigned int __flags) is a 51-byte compiler-generated __thiscall virtual deleting destructor (callee cleans 1 stack argument via ret 0x4) in BioWare_GameLogic.cpp.
 * 
 * Object Layout (ECX = this):
 * - +0x0: vtable pointer (set to 0x006f3398 on destructor entry).
 * - +0x4: m_pController (owning pointer to a polymorphic CGameController subobject whose vtable slot +0x0 is its scalar deleting destructor).
 * - __flags ([esp+0x4] on entry): MSVC deleting-destructor bitmask; bit 0 (0x1) requests freeing this via global operator delete (0x006b2306).
 * 
 * Algorithm & Side Effects:
 * Restores the CGameControllerHolder vtable pointer at [this+0x0], checks m_pController (+0x4) for non-null, and if non-null invokes its virtual scalar deleting destructor with flag 1. Clears m_pController to NULL (+0x4 = 0). If (__flags & 1) is set, frees this via operator delete, then returns this in EAX.
 * 
 * Codegen Notes:
 * Defining ~CGameControllerHolder() out-of-line in the same TU enables MSVC 7.1 (/O2 /Ob2 /Oy) to inline the destructor body directly into the compiler-generated scalar deleting destructor, scheduling test BYTE PTR [esp+0x8], 1 ahead of mov DWORD PTR [esi+0x4], 0 and matching all 18 instructions with zero stack delta.
 */

#include "je_common.h"

class CGameController {
public:
    virtual ~CGameController();
};

class CGameControllerHolder {
public:
    CGameController* m_pController;

    CGameControllerHolder();
    virtual ~CGameControllerHolder();
};

CGameControllerHolder::CGameControllerHolder() : m_pController(0) {}

CGameControllerHolder::~CGameControllerHolder() {
    delete m_pController;
    m_pController = 0;
}
