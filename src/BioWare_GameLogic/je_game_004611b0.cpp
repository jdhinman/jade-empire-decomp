// Function: je_game_004611b0
// Address:  0x004611b0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:49:42.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004611b0
/*
 * Notes:
 * Subsystem & Purpose: CObjectStorage::GetProjectile(const CObjectId& oid) in Jade Empire BioWare_GameLogic / cobjectstorage.cpp (VA 0x004611b0, 75 bytes, 36 instructions). Resolves a CObjectId handle through the object storage table and safely downcasts the resulting CGameObject* to a CProjectile* via virtual dispatch, returning NULL if lookup fails, the slot is empty, or the object is not a projectile. Callers include render/combat/scripting helpers at 0x0040eef0, 0x00410d30, 0x004132a0, 0x00413610, 0x00413ea0, and 0x00414fd0.
 * 
 * Calling Convention & Registers: __thiscall member function (this = CObjectStorage* in ECX, 1 stack argument const CObjectId& oid at [esp+0x4], callee cleans 4 bytes via ret 0x4, returns CProjectile* in EAX). Reserves 4 bytes on the stack (`push ecx`) for address-taken local `CGameObject* pObject`, holds `pRet = NULL` in EDI (`xor edi, edi`), and shrink-wraps ESI (`push esi`) around the non-null post-lookup dereference path.
 * 
 * Struct Layouts, Offsets & Relationships: `CObjectId` wraps a 32-bit `uint32_t m_nId` (+0x00). `CObjectStorage::GetGameObject` (callee VA 0x004610b0, same translation unit `cobjectstorage.cpp`) takes `(const CObjectId&, CGameObject**)` and returns `uint8_t` (0 on success, non-zero error code on failure). `CGameObject` exposes virtual `AsCProjectile()` at vtable offset `+0x18` (slot 6), returning `CProjectile*` or NULL.
 * 
 * Edge Cases & Invariants: Initializes `pObject = NULL` before invoking `GetGameObject`; any non-zero status code immediately short-circuits to return NULL without pushing ESI. If `pObject == NULL` or `pObject->AsCProjectile() == NULL`, cleans up ESI and returns NULL. Because `AsCProjectile()` is queried twice on the success path (once for validation, once for return), overrides must be side-effect-free.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Defining `GetGameObject` as `__declspec(noinline)` in the same translation unit replicates `cobjectstorage.cpp` intra-TU register-preservation analysis, causing MSVC 7.1 to allocate EDI for `pRet = 0` (reused to zero `pObject` and test `cmp esi, edi`) and shrink-wrap `push esi` after `test al, al; jne`. Writing the validation as a single flat `&&` chain (`GetGameObject(...) == 0 && pObject != 0 && pObject->AsCProjectile() != 0`) causes shrink-wrapping to emit the non-`pop esi` epilogue (`mov eax, edi; pop edi; pop ecx; ret 0x4`) at L27 BEFORE the `pop esi` epilogue at L31, achieving a 100% 36/36 instruction match.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

class CProjectile;
class CGameObject {
public:
    virtual ~CGameObject();
    virtual void ResetUpdateTimes(uint32_t nTime, uint32_t nSubTime);
    virtual void SetId(uint32_t nId);
    virtual void* AIUpdate();
    virtual void* AsCContainer();
    virtual void* AsCCreature();
    virtual CProjectile* AsCProjectile();
};

class CObjectStorage {
public:
    __declspec(noinline) uint8_t GetGameObject(const CObjectId& oid, CGameObject** ppObject) {
        *ppObject = (CGameObject*)oid.m_nId;
        return oid.m_nId != 0;
    }
    CProjectile* GetProjectile(const CObjectId& oid);
};

CProjectile* CObjectStorage::GetProjectile(const CObjectId& oid) {
    CProjectile* pRet = 0;
    CGameObject* pObject = 0;
    if (GetGameObject(oid, &pObject) == 0 && pObject != 0 && pObject->AsCProjectile() != 0) {
        pRet = pObject->AsCProjectile();
    }
    return pRet;
}
