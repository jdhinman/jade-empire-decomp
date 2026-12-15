// Function: je_crt_00456400
// Address:  0x00456400 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:49:09.954Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456400
/*
 * Notes:
 * CCameraTrackController::CCameraTrackController() (0x00456400, 64 B) is the default constructor for a polymorphic controller derived from `CGameComponentBase` in the Aurora engine runtime.
 * 
 * Parameters & Key Struct Offsets (`this` in ECX via `__thiscall`, returns `this` in EAX, 0 stack args):
 * - `+0x00`: Virtual table pointer (set to 0x6e6ca4 after base class initialization).
 * - `+0x04..+0x10`: Four 32-bit base-class fields (`CGameComponentBase`), zero-initialized before setting the derived vtable.
 * - `+0x14` (`uint32_t m_nTargetObjectId`): Initialized from global constant `g_nInvalidObjectId` (0x6e832c, `0xffffffff`) in the member initializer list, then overwritten in the constructor body from `g_nDefaultObjectId` (0x75b394, `0xffffffff`).
 * - `+0x18` (`float m_fBlendWeight`): Initialized to `0.5f` (`0x3f000000`).
 * - `+0x1c` (`float m_fBlendRate`): Initialized to `1.0f` (`0x3f800000`).
 * - `+0x24..+0x2c`: Embedded `CExoArrayList` header (`m_pTrackNodes`, `m_nNumTrackNodes`, `m_nTrackCapacity`), all zeroed. Note `+0x20` is left uninitialized.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2 /Oy` moves `ecx` (`this`) into `eax`, zeroes `ecx` once with `xor ecx, ecx`, and reuses `ecx` for all seven zero stores (`+0x4..+0x10` and `+0x24..+0x2c`).
 * - The base class vtable write is eliminated as a dead store before the derived vtable write (`mov [eax], 0x6e6ca4`), whereas the two stores to `+0x14` (separated by `+0x18 = 0.5f`) are both retained.
 * - Returns `this` in `eax` with 0 stack delta and no callee-saved register spills.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nDefaultObjectId;

class CGameComponentBase {
public:
    virtual ~CGameComponentBase();
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;

    CGameComponentBase()
        : m_nField04(0)
        , m_nField08(0)
        , m_nField0C(0)
        , m_nField10(0)
    {}
};

class CCameraTrackController : public CGameComponentBase {
public:
    uint32_t m_nTargetObjectId;
    float m_fBlendWeight;
    float m_fBlendRate;
    uint32_t m_nPad20;
    void* m_pTrackNodes;
    uint32_t m_nNumTrackNodes;
    uint32_t m_nTrackCapacity;

    CCameraTrackController();
    virtual ~CCameraTrackController();
};

CCameraTrackController::CCameraTrackController()
    : m_nTargetObjectId(g_nInvalidObjectId)
    , m_fBlendWeight(0.5f)
{
    m_nTargetObjectId = g_nDefaultObjectId;
    m_fBlendRate = 1.0f;
    m_pTrackNodes = 0;
    m_nNumTrackNodes = 0;
    m_nTrackCapacity = 0;
}
