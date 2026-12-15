// Function: je_game_0047a150
// Address:  0x0047a150 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:43:51.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a150
/*
 * Notes:
 * Server object owner-ID accessor (`CServerObject::GetControllerOwnerId`) in `BioWare_GameLogic.cpp`, called by the NWScript VM command dispatcher (opcode `0x162`) to push the active object's controller owner ID onto the script stack.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): `CServerObject*`, holding `CGameObjectController* m_pController` at `+0x1f8`.
 * - Hidden sret (`[esp+4]`): pointer to caller-allocated `CExoObjectID` (4-byte non-POD wrapper with user-defined constructors), returned in `eax`.
 * - `CGameObjectController`: virtual `GetObjectState()` at vtable offset `+0x7c` (slot 31) returns `CGameObjectState*`.
 * - `CGameObjectState`: holds `CGameObjectRef* m_pOwner` at `+0x74`.
 * - `CGameObjectRef`: holds `uint32_t m_nObjectId` at `+0x58`.
 * - `g_InvalidObjectId`: external global `CExoObjectID` (`0xffffffff`).
 * 
 * Algorithm & Edge Cases:
 * If `m_pController` is null, returns `g_InvalidObjectId` directly from global data. Otherwise calls `m_pController->GetObjectState()`, checks `m_pOwner != 0`, and constructs `CExoObjectID` from either `m_pOwner->m_nObjectId` or `0xffffffffu`.
 * 
 * Compiler Codegen:
 * Because `CExoObjectID` defines user constructors, MSVC 7.1 passes a hidden sret buffer at `[esp+4]` (`ret 0x4`). Constructing `CExoObjectID` from the inlined `uint32_t` ternary produces `or eax, 0xffffffff` on the null-owner branch and uniform `mov ecx, [esp+4]; mov [ecx], eax; mov eax, ecx` epilogues on both inner paths.
 */

#include "je_common.h"

struct CExoObjectID {
    uint32_t m_nId;

    CExoObjectID() : m_nId(0xffffffffu) {}
    CExoObjectID(uint32_t nId) : m_nId(nId) {}
};

extern const CExoObjectID g_InvalidObjectId;

struct CGameObjectRef {
    unsigned char m_pad00[0x58];
    uint32_t m_nObjectId;
};

struct CGameObjectState {
    unsigned char m_pad00[0x74];
    CGameObjectRef* m_pOwner;

    uint32_t GetOwnerId() {
        return m_pOwner ? m_pOwner->m_nObjectId : 0xffffffffu;
    }
};

class CGameObjectController {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual CGameObjectState* GetObjectState() = 0;
};

class CServerObject {
public:
    unsigned char m_pad00[0x1f8];
    CGameObjectController* m_pController;

    CExoObjectID GetControllerOwnerId();
};

CExoObjectID CServerObject::GetControllerOwnerId() {
    if (m_pController != 0) {
        return CExoObjectID(m_pController->GetObjectState()->GetOwnerId());
    }
    return g_InvalidObjectId;
}
