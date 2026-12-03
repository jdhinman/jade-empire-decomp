// Function: je_render_00604b50
// Address:  0x00604b50 (1094 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:51.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00604b50
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp Verlet particle/cloth integration step (sub_00604b50, VA 0x00604B50, 1094 bytes, __thiscall with 0 stack args, plain ret, 0x50-byte local frame). Purpose: Advances a cloth or dangly-mesh particle simulation by one frame using damped Verlet integration and then double-buffer swaps the current and previous vertex position arrays. Struct layout & offsets: `this` (ClothSimulation, in ECX/ESI) holds `ClothMeshData* m_pMeshData` at +0x04, `SceneInterface* m_pScene` at +0x38, `Vec3* m_pCurrPositions` at +0x80, and `Vec3* m_pPrevPositions` at +0x88. `ClothMeshData` (EBP) holds signed 16-bit vertex count `m_nNumVerts` at +0xEC, base drag coefficient `m_fDrag` at +0x120, and `Vec3* m_pAccelerations` at +0x184. `SceneInterface` has virtual `float GetFrameTime()` at vtable slot 119 (+0x1DC) and nullable `AreaSimParams* m_pAreaParams` at +0x24C, whose drag multiplier `m_fDragScale` resides at +0x4C. Math & constants: Queries frame time `dt`, scales by 0.03333334f (~1/30 s) and squares it (`dtSq`), then computes `damping = 1.0f - dt * (m_fDragScale * m_fDrag)` when `m_pAreaParams` is non-null or `1.0f - dt * m_fDrag` otherwise, and scales `dtSq *= 0.09f`. For each vertex `i` in `[0, numVerts)`, updates `prev[i] = curr[i] + (curr[i] - prev[i]) * damping + accel[i] * dtSq`, then swaps `m_pCurrPositions` (+0x80) and `m_pPrevPositions` (+0x88). ABI & codegen rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /G7). Computing `1.0f - dt * ...` in both branches lets the compiler tail-merge `fsubr 1.0f` and keep `damping` resident in x87 ST(0) across both loops until the epilogue `fstp st(0)`. Binding local `Vec3&` references `vPrev`, `vCurr`, and `vAcc` inside the single `for` loop triggers MSVC 7.1 automatic 4x loop unrolling plus remainder cleanup with exact register allocation (`ebp` = mesh data, `ebx` = vertex count, `edx` = byte stride) and constructor-returning `Vec3` operators that reuse five 12-byte stack temporaries (`[esp+0x24..0x5c]`). Edge cases: If `m_nNumVerts <= 0` (sign-extended from `int16_t`), both the 4x unrolled loop (`< 4` check) and remainder loop are skipped, and only the current/previous position pointers are swapped. If `m_pAreaParams` (+0x24C) is null, the fallback drag path avoids dereferencing it.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator+(const Vec3 &o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
};

struct AreaSimParams {
    uint8_t pad00[0x4c];
    float m_fDragScale;
};

struct SceneInterface {
    virtual void vfn_000(); virtual void vfn_001(); virtual void vfn_002(); virtual void vfn_003();
    virtual void vfn_004(); virtual void vfn_005(); virtual void vfn_006(); virtual void vfn_007();
    virtual void vfn_008(); virtual void vfn_009(); virtual void vfn_010(); virtual void vfn_011();
    virtual void vfn_012(); virtual void vfn_013(); virtual void vfn_014(); virtual void vfn_015();
    virtual void vfn_016(); virtual void vfn_017(); virtual void vfn_018(); virtual void vfn_019();
    virtual void vfn_020(); virtual void vfn_021(); virtual void vfn_022(); virtual void vfn_023();
    virtual void vfn_024(); virtual void vfn_025(); virtual void vfn_026(); virtual void vfn_027();
    virtual void vfn_028(); virtual void vfn_029(); virtual void vfn_030(); virtual void vfn_031();
    virtual void vfn_032(); virtual void vfn_033(); virtual void vfn_034(); virtual void vfn_035();
    virtual void vfn_036(); virtual void vfn_037(); virtual void vfn_038(); virtual void vfn_039();
    virtual void vfn_040(); virtual void vfn_041(); virtual void vfn_042(); virtual void vfn_043();
    virtual void vfn_044(); virtual void vfn_045(); virtual void vfn_046(); virtual void vfn_047();
    virtual void vfn_048(); virtual void vfn_049(); virtual void vfn_050(); virtual void vfn_051();
    virtual void vfn_052(); virtual void vfn_053(); virtual void vfn_054(); virtual void vfn_055();
    virtual void vfn_056(); virtual void vfn_057(); virtual void vfn_058(); virtual void vfn_059();
    virtual void vfn_060(); virtual void vfn_061(); virtual void vfn_062(); virtual void vfn_063();
    virtual void vfn_064(); virtual void vfn_065(); virtual void vfn_066(); virtual void vfn_067();
    virtual void vfn_068(); virtual void vfn_069(); virtual void vfn_070(); virtual void vfn_071();
    virtual void vfn_072(); virtual void vfn_073(); virtual void vfn_074(); virtual void vfn_075();
    virtual void vfn_076(); virtual void vfn_077(); virtual void vfn_078(); virtual void vfn_079();
    virtual void vfn_080(); virtual void vfn_081(); virtual void vfn_082(); virtual void vfn_083();
    virtual void vfn_084(); virtual void vfn_085(); virtual void vfn_086(); virtual void vfn_087();
    virtual void vfn_088(); virtual void vfn_089(); virtual void vfn_090(); virtual void vfn_091();
    virtual void vfn_092(); virtual void vfn_093(); virtual void vfn_094(); virtual void vfn_095();
    virtual void vfn_096(); virtual void vfn_097(); virtual void vfn_098(); virtual void vfn_099();
    virtual void vfn_100(); virtual void vfn_101(); virtual void vfn_102(); virtual void vfn_103();
    virtual void vfn_104(); virtual void vfn_105(); virtual void vfn_106(); virtual void vfn_107();
    virtual void vfn_108(); virtual void vfn_109(); virtual void vfn_110(); virtual void vfn_111();
    virtual void vfn_112(); virtual void vfn_113(); virtual void vfn_114(); virtual void vfn_115();
    virtual void vfn_116(); virtual void vfn_117(); virtual void vfn_118();
    virtual float GetFrameTime();

    uint8_t pad04[0x248];
    AreaSimParams *m_pAreaParams;
};

struct ClothMeshData {
    uint8_t pad00[0xec];
    int16_t m_nNumVerts;
    uint8_t padEE[0x32];
    float m_fDrag;
    uint8_t pad124[0x60];
    Vec3 *m_pAccelerations;
};

struct ClothSimulation {
    uint8_t pad00[0x4];
    ClothMeshData *m_pMeshData;
    uint8_t pad08[0x30];
    SceneInterface *m_pScene;
    uint8_t pad3C[0x44];
    Vec3 *m_pCurrPositions;
    uint8_t pad84[0x4];
    Vec3 *m_pPrevPositions;

    void sub_00604b50();
};

void ClothSimulation::sub_00604b50() {
    ClothMeshData *pData = m_pMeshData;
    int32_t numVerts = pData->m_nNumVerts;
    float dt = m_pScene->GetFrameTime();
    float scaledDt = dt * 0.03333334f;
    float dtSq = scaledDt * scaledDt;
    float damping;
    if (m_pScene->m_pAreaParams) {
        damping = 1.0f - dt * (m_pScene->m_pAreaParams->m_fDragScale * pData->m_fDrag);
    } else {
        damping = 1.0f - dt * pData->m_fDrag;
    }
    dtSq *= 0.09f;

    for (int32_t i = 0; i < numVerts; ++i) {
        Vec3 &vPrev = m_pPrevPositions[i];
        Vec3 &vCurr = m_pCurrPositions[i];
        Vec3 &vAcc = pData->m_pAccelerations[i];
        vPrev = vCurr + (vCurr - vPrev) * damping + vAcc * dtSq;
    }

    Vec3 *pTmp = m_pCurrPositions;
    m_pCurrPositions = m_pPrevPositions;
    m_pPrevPositions = pTmp;
}
