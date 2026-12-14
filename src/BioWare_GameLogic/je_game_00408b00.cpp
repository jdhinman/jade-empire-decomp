// Function: je_game_00408b00
// Address:  0x00408b00 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:55:40.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408b00
/*
 * Notes:
 * CGameCreature::GetTargetObjectId (0x00408b00, BioWare_GameLogic.cpp) is a thin accessor forwarding to the embedded tagged object-handle member at offset +0x58c to extract a 32-bit game object ID.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGameCreature* (ECX); takes a single stack parameter pOutId (CGameObjectId*, ret 0x4) and returns pOutId in EAX. In MSVC 7.1 C++, this ABI also matches a method returning a non-POD 4-byte handle value via hidden sret pointer.
 * - Called from multiple gameplay, AI, and UI routines (including 0x00414fd0, 0x004340c0, 0x00439110, 0x0043efa0, 0x0044c4a0, and 0x0045c980).
 * 
 * Struct Offsets and Algorithm:
 * 1. Preserves ESI on the stack and loads pOutId from [esp+0x8] into ESI.
 * 2. Offsets ECX by +0x58c to obtain the address of m_cTargetHandleRef (CGameObjectHandleRef) and invokes its member accessor (0x0046f240), passing pOutId.
 * 3. The callee checks whether the embedded handle's type tag at +0x4 equals 1; if valid it writes the stored uint32_t object ID from +0x0 into *pOutId, otherwise it writes INVALID_OBJECT_ID (0xffffffff).
 * 4. Moves ESI into EAX, restores ESI, and returns via ret 0x4.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) caches pOutId in callee-saved ESI across the member call so it can both push the argument and return it in EAX without reloading from the stack, adjusting ECX in place with add ecx, 0x58c.
 */

#include "je_common.h"

struct CGameObjectId {
    uint32_t m_nId;
};

class CGameObjectHandleRef {
public:
    void GetObjectId(CGameObjectId* pOutId);
};

class CGameCreature {
public:
    unsigned char m_pad000[0x58c];
    CGameObjectHandleRef m_cTargetHandleRef;

    CGameObjectId* GetTargetObjectId(CGameObjectId* pOutId);
};

CGameObjectId* CGameCreature::GetTargetObjectId(CGameObjectId* pOutId) {
    m_cTargetHandleRef.GetObjectId(pOutId);
    return pOutId;
}
