// Function: je_game_004f5610
// Address:  0x004f5610 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:44:45.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5610
/*
 * Notes:
 * CSWAIActionFollow::CSWAIActionFollow() is a polymorphic derived class default constructor in the BioWare game logic subsystem that inlines its base class constructor (`CSWAIActionBase`) and initializes follow-action state fields.
 * 
 * Calling convention and object layout:
 * - Implicit `this` passed in `ECX` and returned in `EAX` (`__thiscall`, 0 stack arguments).
 * - `+0x00`: vtable pointer (set first to base vtable `0x6f3398`, then overwritten with derived vtable `0x6f33c4`).
 * - `+0x04`: `m_nActionType` (`0`).
 * - `+0x08..+0x10`: embedded 12-byte `CExoObjectList` (`m_nCount`, `m_nAllocated`, `m_pElements`), zero-initialized first by its member constructor.
 * - `+0x14`, `+0x18`, `+0x20`: `m_nFlags`, `m_nSubState`, `m_pUserData` (all zeroed).
 * - `+0x24`: `m_oidOwner` initialized from global invalid object ID `g_oidInvalid` (`0x6e832c`, value `0xffffffff`).
 * - `+0x28`: `m_oidTarget` initialized from `g_oidInvalid` (`0x6e832c`).
 * - `+0x30`: `m_fFollowDistance` initialized to `0.5f` (`0x3f000000`).
 * 
 * Codegen notes:
 * MSVC .NET 2003 (`/O2`) keeps `this` in `EAX` and zero in `ECX`, writing the base vtable and the three list fields before loading `g_oidInvalid` into `EDX` for `+0x24`, clearing the remaining base fields, installing the derived vtable, reloading `g_oidInvalid` into `ECX` for `+0x28` (non-const global reload across pointer stores), and storing `0x3f000000` directly to `[eax+0x30]`.
 */

#include "je_common.h"

extern uint32_t g_oidInvalid;

struct CExoObjectList
{
    int m_nCount;
    int m_nAllocated;
    void* m_pElements;

    CExoObjectList()
        : m_nCount(0)
        , m_nAllocated(0)
        , m_pElements(0)
    {
    }
};

class CSWAIActionBase
{
public:
    int m_nActionType;          // +0x04
    CExoObjectList m_aTargets;  // +0x08..+0x10
    int m_nFlags;               // +0x14
    int m_nSubState;            // +0x18
    int m_nReserved1C;          // +0x1C
    void* m_pUserData;          // +0x20
    uint32_t m_oidOwner;        // +0x24

    CSWAIActionBase()
    {
        m_oidOwner = g_oidInvalid;
        m_nActionType = 0;
        m_nFlags = 0;
        m_nSubState = 0;
        m_pUserData = 0;
    }

    virtual ~CSWAIActionBase();
};

class CSWAIActionFollow : public CSWAIActionBase
{
public:
    uint32_t m_oidTarget;       // +0x28
    int m_nReserved2C;          // +0x2C
    float m_fFollowDistance;    // +0x30

    CSWAIActionFollow();
    virtual ~CSWAIActionFollow();
};

CSWAIActionFollow::CSWAIActionFollow()
{
    m_oidTarget = g_oidInvalid;
    m_fFollowDistance = 0.5f;
}
