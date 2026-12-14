// Function: je_game_00436a40
// Address:  0x00436a40 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:56:20.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436a40
/*
 * Notes:
 * CGameActorEntity::GetSecondaryTargetHandle (0x00436a40, BioWare_GameLogic.cpp) is a companion typed-handle accessor to 0x00408b00 that extracts a type-2 handle from the embedded CGameTypedHandleSlot member at offset +0x58c.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGameActorEntity* (ECX); takes a single stack parameter pOutHandle (CGameSecondaryHandle*, ret 0x4) and returns pOutHandle in EAX (matching MSVC 7.1's hidden sret ABI for non-POD 4-byte handle wrappers).
 * - Invoked from gameplay and combat/AI routines (0x00439110, 0x004709c0, 0x004c2720, and 0x004cd3a0).
 * 
 * Struct Offsets and Algorithm:
 * 1. Saves ESI and loads pOutHandle from [esp+0x8] into ESI.
 * 2. Adjusts ECX by +0x58c to point to m_cTargetHandleSlot and invokes ExtractSecondaryHandle (0x0046f370) with pOutHandle.
 * 3. The callee verifies whether the slot's 16-bit type tag at +0x4 equals 2; if so, it copies the 32-bit handle value from +0x0 into *pOutHandle (guarding against self-assignment), otherwise it writes the invalid handle sentinel from 0x0075b394 (0xffffffff).
 * 4. Moves ESI to EAX, restores ESI, and returns via ret 0x4.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) holds pOutHandle in ESI across the inner member call to avoid reloading the argument for the return value and adjusts this in place via add ecx, 0x58c.
 */

#include "je_common.h"

struct CGameSecondaryHandle {
    uint32_t m_nHandleValue;
};

class CGameTypedHandleSlot {
public:
    void ExtractSecondaryHandle(CGameSecondaryHandle* pOutHandle);
};

class CGameActorEntity {
public:
    unsigned char m_pad000[0x58c];
    CGameTypedHandleSlot m_cTargetHandleSlot;

    CGameSecondaryHandle* GetSecondaryTargetHandle(CGameSecondaryHandle* pOutHandle);
};

CGameSecondaryHandle* CGameActorEntity::GetSecondaryTargetHandle(CGameSecondaryHandle* pOutHandle) {
    m_cTargetHandleSlot.ExtractSecondaryHandle(pOutHandle);
    return pOutHandle;
}
