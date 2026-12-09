// Function: je_crt_004d6470
// Address:  0x004d6470 (819 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:21:08.165Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d6470
/*
 * Notes:
 * CSteeringAgent::ComputeWalkmeshAvoidance(int bReverse) belongs to the Aurora AI steering subsystem and computes a planar walkmesh-boundary avoidance vector returned by value via hidden sret pointer.
 * 
 * Parameters and struct layout:
 * - `this` (`CSteeringAgent*` in `ecx`/`esi`): `m_vPosition` (+0x00), `m_vVelocity` (+0x18), `m_vRight` (+0x30), `m_vForward` (+0x3C), all `CVec3`.
 * - `bReverse` (`int`): when 0, `fSign = 1.0f`; otherwise `fSign = -1.0f`.
 * - `CArea` (via `g_pApp->m_pObjectManager->GetCurrentArea()` at `CClientExoApp+0xA0`): embedded `CWalkMeshGrid m_walkMeshGrid` (+0x1DC) and `uint8_t* m_pGridMaterials` (+0x1F0).
 * 
 * Algorithm and edge cases:
 * 1. Sets `nMaterial = 0xFE`, zeros `vAvoid`, and default-constructs a local 108-byte `CPathfindInfo` (`[esp+0x38]`). Returns zero if `GetCurrentArea()` is null.
 * 2. Probes ahead at `((g_fAvoidProbeScale * m_vForward) * fSign) + m_vPosition` (`g_fAvoidProbeScale = 2.0f`) via `CWalkMeshGrid::GetCellIndex(x, y, 0)`, reading `m_pGridMaterials[nCell]` when `nCell != -1`.
 * 3. Material IDs `0xFE`/`0xFF` mark unwalkable cells. If blocked, probes lateral whiskers `((m_vRight * 1.0f) * fSign) + m_vForward + m_vPosition` and, if still blocked, `((m_vRight * -1.0f) * fSign) + m_vForward + m_vPosition`.
 * 4. In the avoidance branch, adds `-m_vForward` (if still blocked) or `(-m_vForward) * fSign`, subtracts `fSign * m_vVelocity` via `CVec3::operator-=`, zeros `vAvoid.z`, and returns `vAvoid`.
 * 
 * Codegen: Declaring `nMaterial` before `vAvoid` and `pathInfo` places `mov ebx, 0xFE` before the zero stores, and passing `CVec3` by value into `CArea::GetCellAt` matches the exact `0x94` frame and x87 sequence.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    CVec3& operator-=(const CVec3& rhs);

    __forceinline CVec3 operator-() const {
        return CVec3(-x, -y, -z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3& operator+=(const CVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

static __forceinline CVec3 operator*(const CVec3& v, float s) {
    return CVec3(v.x * s, v.y * s, v.z * s);
}

static __forceinline CVec3 operator*(float s, const CVec3& v) {
    return CVec3(s * v.x, s * v.y, s * v.z);
}

struct CPathfindInfo {
    uint32_t m_data[27];
    CPathfindInfo();
};

struct CWalkMeshGrid {
    int GetCellIndex(float fX, float fY, int bClamp);
};

struct CArea {
    uint8_t m_pad00[0x1DC];
    CWalkMeshGrid m_walkMeshGrid; // +0x1DC
    uint8_t m_pad1DD[0x13];
    uint8_t* m_pGridMaterials;    // +0x1F0

    __forceinline CWalkMeshGrid* GetWalkMeshGrid() {
        return &m_walkMeshGrid;
    }
    __forceinline int GetCellAt(CVec3 vPos) {
        return m_walkMeshGrid.GetCellIndex(vPos.x, vPos.y, 0);
    }
};

struct CObjectManager {
    CArea* GetCurrentArea();
};

struct CClientExoApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager;
};

extern CClientExoApp* g_pApp;
extern float g_fAvoidProbeScale;

struct CSteeringAgent {
    CVec3 m_vPosition;     // +0x00
    uint8_t m_pad0C[0x0C];
    CVec3 m_vVelocity;     // +0x18
    uint8_t m_pad24[0x0C];
    CVec3 m_vRight;        // +0x30
    CVec3 m_vForward;      // +0x3C

    CVec3 ComputeWalkmeshAvoidance(int bReverse);
};

CVec3 CSteeringAgent::ComputeWalkmeshAvoidance(int bReverse) {
    int nMaterial = 0xFE;
    CVec3 vAvoid(0.0f, 0.0f, 0.0f);
    CPathfindInfo pathInfo;

    float fSign = -1.0f;
    if (bReverse == 0) {
        fSign = 1.0f;
    }

    CArea* pArea = g_pApp->m_pObjectManager->GetCurrentArea();
    if (!pArea) {
        return CVec3(0.0f, 0.0f, 0.0f);
    }

    if (pArea->GetWalkMeshGrid()) {
        int nCell = pArea->GetCellAt(((g_fAvoidProbeScale * m_vForward) * fSign) + m_vPosition);
        if (nCell != -1) {
            nMaterial = pArea->m_pGridMaterials[nCell];
        }
    }

    if (nMaterial == 0xFE || nMaterial == 0xFF) {
        if (pArea->GetWalkMeshGrid()) {
            int nCell = pArea->GetCellAt((((m_vRight * 1.0f) * fSign) + m_vForward) + m_vPosition);
            if (nCell != -1) {
                nMaterial = pArea->m_pGridMaterials[nCell];
            }
        }

        if (nMaterial == 0xFE || nMaterial == 0xFF) {
            if (pArea->GetWalkMeshGrid()) {
                int nCell = pArea->GetCellAt((((m_vRight * -1.0f) * fSign) + m_vForward) + m_vPosition);
                if (nCell != -1) {
                    nMaterial = pArea->m_pGridMaterials[nCell];
                }
            }
        }

        if (nMaterial == 0xFE || nMaterial == 0xFF) {
            vAvoid += -m_vForward;
        } else {
            vAvoid += (-m_vForward) * fSign;
        }

        vAvoid -= fSign * m_vVelocity;
    }

    vAvoid.z = 0.0f;
    return vAvoid;
}
