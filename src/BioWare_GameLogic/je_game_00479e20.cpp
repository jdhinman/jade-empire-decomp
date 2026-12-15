// Function: je_game_00479e20
// Address:  0x00479e20 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:03:04.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479e20
/*
 * Notes:
 * Retrieves a display name string (`CExoString` returned by value) from a game object's associated stats/delegate sub-object (`CGameObject::GetDisplayName`), falling back to an empty `CExoString("")` if the object has no stats sub-object attached.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGameObject` with a virtual method table at `+0x00`.
 *   - Virtual slot 31 (`vtable + 0x7c`, `GetStatsObject`): returns a pointer to the associated `CGameObjectStats*` sub-object, or null if absent.
 * - Hidden return-value buffer (`[esp+0x4]` on entry, `ret 0x4`): caller-allocated `CExoString` storage pointer (`sret`), returned in `eax` upon exit.
 * 
 * Algorithm & Side Effects:
 * - Invokes `this->GetStatsObject()` via `vtable + 0x7c`.
 * - If the returned pointer is non-null, invokes `this->GetStatsObject()` a second time and delegates directly to `CGameObjectStats::GetDisplayName()`, passing the caller's hidden `CExoString` return buffer so the callee constructs the result in place.
 * - Otherwise constructs an empty `CExoString("")` directly in the caller's return buffer via `CExoString::CExoString(const char*)`.
 * 
 * Compiler Codegen:
 * - Because `CExoString` has a non-trivial destructor and is returned by value across two return paths, MSVC 7.1 reserves a 4-byte stack slot (`push ecx; mov DWORD PTR [esp+4], 0`) for its internal return-object construction flag while omitting an SEH frame since no local `CExoString` requires destruction inside this function.
 */

#include "je_common.h"

class CExoStringVal {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringVal(const char* sText);
    ~CExoStringVal();
};

class CGameObjectStats {
public:
    CExoStringVal GetDisplayName();
};

class CGameObject {
public:
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual CGameObjectStats* GetStatsObject() { return 0; }

    CExoStringVal GetDisplayName();
};

CExoStringVal CGameObject::GetDisplayName() {
    if (GetStatsObject() != 0) {
        return GetStatsObject()->GetDisplayName();
    }
    return CExoStringVal("");
}
