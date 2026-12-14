// Function: je_game_0041eea0
// Address:  0x0041eea0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:53:53.048Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041eea0
/*
 * Notes:
 * CGameLogicController::CGameLogicController (BioWare_GameLogic.cpp, 48 bytes, __thiscall) constructs a derived polymorphic game-logic controller object by invoking its base class constructor, initializing intermediate subsystem fields and an embedded array-list triplet, and installing the derived vtable pointer.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a 0x54-byte CGameLogicController instance:
 *   - +0x00..+0x37: CGameBaseSystem base subobject (vptr at +0x00, initialized via out-of-line base ctor at 0x00412450).
 *   - +0x38 (m_pContext): Context pointer argument ([esp+0x8]).
 *   - +0x3c (m_pOwner): Owner pointer argument ([esp+0x4]), also forwarded to CGameBaseSystem(pOwner).
 *   - +0x40..+0x47: Two uninitialized 32-bit fields left untouched by this constructor.
 *   - +0x48 (m_pElements), +0x4c (m_nNum), +0x50 (m_nAllocated): Array-list fields zeroed to an empty state.
 * 
 * Behavior & Invariants:
 * Calls CGameBaseSystem(pOwner), assigns m_pContext and m_pOwner, zeroes m_nAllocated, m_pElements, and m_nNum, writes the derived vtable pointer (0x006e3730) at +0x00, and returns this in EAX.
 * 
 * Codegen Notes:
 * Inlining the intermediate base constructor CGameIntermediateSystem before the derived vtable store makes MSVC 7.1 /O2 schedule xor eax, eax immediately after storing m_pContext, interleave mov [esi+0x3c], edi before zeroing +0x50/+0x48/+0x4c, and emit the vtable store after pop edi.
 */

#include "je_common.h"

class CGameBaseSystem {
public:
    CGameBaseSystem(void* pOwner);
    virtual ~CGameBaseSystem();

    uint8_t m_pad04[0x34];
};

class CGameIntermediateSystem : public CGameBaseSystem {
public:
    CGameIntermediateSystem(void* pOwner, void* pContext)
        : CGameBaseSystem(pOwner) {
        m_pContext = pContext;
        m_pOwner = pOwner;
        m_nAllocated = 0;
        m_pElements = 0;
        m_nNum = 0;
    }

    void* m_pContext;
    void* m_pOwner;
    uint32_t m_nReserved40;
    uint32_t m_nReserved44;
    void** m_pElements;
    int32_t m_nNum;
    int32_t m_nAllocated;
};

class CGameLogicController : public CGameIntermediateSystem {
public:
    CGameLogicController(void* pOwner, void* pContext);
    virtual ~CGameLogicController();
};

CGameLogicController::CGameLogicController(void* pOwner, void* pContext)
    : CGameIntermediateSystem(pOwner, pContext) {
}
