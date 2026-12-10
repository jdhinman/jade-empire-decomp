// Function: je_game_004633b0
// Address:  0x004633b0 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:00:18.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004633b0
/*
 * Notes:
 * CTriggerVolume::CTriggerVolume (0x004633B0) is the parameterized constructor for a spatial trigger/bounding volume object, initializing its base spatial node, vector and bounding-box members, invoking same-TU Initialize(), and binding the owner pointer and target object ID.
 * 
 * Parameters (thiscall):
 * - this (ECX): CTriggerVolume* instance being constructed.
 * - oidTarget ([esp+4]): const CObjectId& target game object identifier stored at +0x80.
 * - pOwner ([esp+8]): void* owner object pointer stored at +0x08.
 * 
 * Key Structure Offsets:
 * - Base CBaseSpatialObj (+0x00..+0x0C): vptr (+0x00), m_nField04 (+0x04), m_pOwner (+0x08), m_nField0C (+0x0C).
 * - CTriggerVolume + 0x24, +0x30: two CFloatVec3 members (3 floats each).
 * - CTriggerVolume + 0x44, +0x5C: two CMinMaxBox members (`m_boxBoundsA` and `m_boxBoundsB`, each containing `m_vMin` and `m_vMax` CFloatVec3s).
 * - CTriggerVolume + 0x74, +0x84, +0x90: three CFloatVec3 members.
 * - CTriggerVolume + 0x80: CObjectId m_oidTarget (initially set to g_oidInvalid at 0x006E832C, then overwritten with oidTarget after Initialize()).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs CBaseSpatialObj (zeroing +0x04..+0x0C) and installs the CTriggerVolume vtable (0x006E86E8).
 * 2. Default-constructs all vector members, initializes `m_boxBoundsA` and `m_boxBoundsB` via `CMinMaxBox`'s default-argument constructor, and initializes `m_oidTarget` from `g_oidInvalid`.
 * 3. Calls same-TU `Initialize()` (0x00463210), then assigns `m_pOwner = pOwner` and `m_oidTarget = oidTarget`, returning `this`.
 * 
 * Compiler Codegen Notes:
 * Two subtle MSVC 7.1 codegen features produce an exact 73/73 match: (1) defining `CTriggerVolume::Initialize()` as a same-TU `__declspec(noinline)` member function lets MSVC's intra-TU register-preservation pass keep `this` in `ecx` across the call without saving to `esi`; (2) `CMinMaxBox`'s default-argument constructor `CMinMaxBox(const CFloatVec3& = CFloatVec3(0.0f), const CFloatVec3& = CFloatVec3(0.0f))` generates the exact 24-byte stack frame (`sub esp, 0x18`), dual zeroed stack temporaries, and single `esi` register reuse.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

extern CObjectId g_oidInvalid;

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CFloatVec3(float f) : x(f), y(f), z(f) {}
};

struct CMinMaxBox {
    CFloatVec3 m_vMin;
    CFloatVec3 m_vMax;

    CMinMaxBox(const CFloatVec3& vMin = CFloatVec3(0.0f), const CFloatVec3& vMax = CFloatVec3(0.0f)) {
        m_vMin = vMin;
        m_vMax = vMax;
    }
};

struct CBaseSpatialObj {
    virtual void V00();

    uint32_t m_nField04;
    void* m_pOwner;
    uint32_t m_nField0C;

    CBaseSpatialObj() {
        m_nField04 = 0;
        m_pOwner = 0;
        m_nField0C = 0;
    }
};

class CTriggerVolume : public CBaseSpatialObj {
public:
    uint8_t m_pad10[0x14];
    CFloatVec3 m_vField24;
    CFloatVec3 m_vField30;
    uint8_t m_pad3C[0x08];
    CMinMaxBox m_boxBoundsA;
    CMinMaxBox m_boxBoundsB;
    CFloatVec3 m_vField74;
    CObjectId m_oidTarget;
    CFloatVec3 m_vField84;
    CFloatVec3 m_vField90;
    uint32_t m_nField9C;
    uint32_t m_nFieldA0;

    __declspec(noinline) void Initialize();
    CTriggerVolume(const CObjectId& oidTarget, void* pOwner);
};

__declspec(noinline) void CTriggerVolume::Initialize() {
    m_nField9C = 0;
    m_nFieldA0 = 0;
}

CTriggerVolume::CTriggerVolume(const CObjectId& oidTarget, void* pOwner)
    : m_oidTarget(g_oidInvalid)
{
    Initialize();
    m_pOwner = pOwner;
    m_oidTarget = oidTarget;
}
