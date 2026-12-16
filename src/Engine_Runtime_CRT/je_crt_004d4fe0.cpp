// Function: je_crt_004d4fe0
// Address:  0x004d4fe0 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:34:13.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d4fe0
/*
 * Notes:
 * Subsystem & Purpose: CCrowdObject::Init() (VA 0x004d4fe0, 279 bytes, Engine_Runtime_CRT.cpp / BioWare crowd simulation) initializes a CCrowdObject instance derived from CGameObject by delegating to CGameObject::Init() (je_game_004d80d0) and resetting its crowd polygon vertices, spawn anchor, heading vector, crowd vehicle counters, object IDs, and flags. Calling Convention & Registers: __thiscall (this in ECX, preserved in ESI; 0 stack arguments; void return; plain ret; 12-byte local stack frame for CFloatVec3 temporaries). Struct Layout & Relationships: CGameObject base has vtable pointer (+0x00) and CObjectFlags m_flags (+0x04, cleared via bit 0 mask 0x1). CCrowdObject adds m_avPolyVertices[6] (+0x40..+0x87, six 12-byte 3D vectors), m_vSpawnAnchor (+0x88), m_nPolyVertexCount (+0x94 = 0), m_nSpawnMode (+0x98 = 0), m_vHeading (+0x9c), m_fHalfScale (+0xa8 = 0.5f), followed by the embedded CCrowdVehicle array (stride 0x74, torn down by sibling CCrowdObject::UnloadAppearance at 0x004d5150), m_nVehicleCount (+0x1f24 = 0), m_nActiveGoalIndex (+0x1f28 = -1), m_bLoadedAppearance (+0x1f2c = 0), m_bActiveSpawn (+0x1f2d = 0), m_oidPrimary (+0x1f30) and m_oidSecondary (+0x1f34) loaded from external default-ID globals, m_nMaxCrowdSize (+0x1f38 = 5), m_nCurrentState (+0x1f3c = 0), m_nSpawnCounter (+0x1f40 = 0), and m_fStepThreshold (+0x1f44 = 0.1f, read by getter 0x004d77a0). Edge Cases & Invariants: Assumes this is non-null and leaves the embedded vehicle slots untouched because m_nVehicleCount is reset to 0. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen: Assigning CFloatVec3(0,0,0) in a 6-iteration do-while pointer loop reproduces the rolled loop and stack-temporary store/load pattern; wrapping +0x04 in CObjectFlags with inline Clear(uint32_t) (matching CCreature::Init at 0x004b64e0) prevents the scheduler from hoisting `and [esi+4], ~1` ahead of `mov [esi+0x1f34], ecx`, yielding a 100% byte-identical match.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CObjectFlags {
    uint32_t m_bits;
    void Clear(uint32_t mask) { m_bits &= ~mask; }
};

extern uint32_t g_nCrowdDefaultIdA;
extern uint32_t g_nCrowdDefaultIdB;

class CGameObject {
public:
    uint32_t m_pVtbl;
    CObjectFlags m_flags;

    void Init();
};

class CCrowdObject : public CGameObject {
public:
    uint8_t m_pad08[0x38];
    CFloatVec3 m_avPolyVertices[6];
    CFloatVec3 m_vSpawnAnchor;
    int32_t m_nPolyVertexCount;
    int32_t m_nSpawnMode;
    CFloatVec3 m_vHeading;
    float m_fHalfScale;
    uint8_t m_padAC[0x1E78];
    int32_t m_nVehicleCount;
    int32_t m_nActiveGoalIndex;
    uint8_t m_bLoadedAppearance;
    uint8_t m_bActiveSpawn;
    uint8_t m_pad1F2E[2];
    uint32_t m_oidPrimary;
    uint32_t m_oidSecondary;
    int32_t m_nMaxCrowdSize;
    int32_t m_nCurrentState;
    int32_t m_nSpawnCounter;
    float m_fStepThreshold;

    void Init();
};

void CCrowdObject::Init() {
    CGameObject::Init();
    m_nSpawnMode = 0;
    CFloatVec3* pVertex = m_avPolyVertices;
    int32_t nRemaining = 6;
    do {
        *pVertex++ = CFloatVec3(0.0f, 0.0f, 0.0f);
    } while (--nRemaining);
    m_vSpawnAnchor = CFloatVec3(0.0f, 0.0f, 0.0f);
    m_nPolyVertexCount = 0;
    m_vHeading = CFloatVec3(0.0f, 0.0f, 0.0f);
    m_fHalfScale = 0.5f;
    m_bLoadedAppearance = 0;
    m_nVehicleCount = 0;
    m_nMaxCrowdSize = 5;
    m_nCurrentState = 0;
    m_oidPrimary = g_nCrowdDefaultIdA;
    m_oidSecondary = g_nCrowdDefaultIdB;
    m_flags.Clear(1u);
    m_nActiveGoalIndex = -1;
    m_nSpawnCounter = 0;
    m_fStepThreshold = 0.1f;
    m_bActiveSpawn = 0;
}
