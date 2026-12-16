// Function: je_crt_004d5a60
// Address:  0x004d5a60 (455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:14:38.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d5a60
/*
 * Notes:
 * CCrowdObject::SpawnAndKill() (VA 0x004d5a60, 455 bytes, Engine_Runtime_CRT.cpp) handles crowd vehicle despawn-and-respawn cycling in BioWare's ambient crowd steering subsystem (called from CCrowdObject::Update at 0x004d7e70). ABI & Register Mapping: __thiscall member function receiving CCrowdObject* this in ECX (saved to ESI), 0 stack arguments, returning void, with a 0x3c-byte local stack frame preserving EBX, EBP, ESI, and EDI. Loop index i lives in EBX, vehicle base pointer in EDI, inner goal index j at [esp+0x10], cached vehicle array offset at [esp+0x18], and fRadius spill at [esp+0x14] ([esp+0x18] after push ecx). Struct Layouts & Callees: CCrowdObject holds m_aGoals[30] at +0xac (CCrowdGoal, stride 0x1c: uint8_t m_nType at +0x00, Vector m_vPosition at +0x04, float m_fRadius at +0x10), m_aVehicles[60] at +0x3f4 (CCrowdVehicle, stride 0x74: Vector m_vPosition at +0x00, Vector m_vTargetPosition at +0x0c, uint8_t m_nState at +0x49, CCrowdGoal* m_pCurrentGoal at +0x5c), int m_nNumVehicles at +0x1f24, int m_nSelectedVehicle at +0x1f28, and uint8_t m_nNumGoals at +0x1f2c. For each active vehicle whose m_pCurrentGoal has m_nType == 3 (kill/despawn goal) and whose Euclidean distance to the goal (via VectorLength at 0x005c09a0) is less than m_fRadius, it iterates all goals of m_nType == 2 (spawn goal), snaps the vehicle via CCrowdVehicle::SetPosition (0x004d4830), resets heading to (1,0,0) via CCrowdVehicle::SetForward (0x004d42e0), sets m_nState = 2, and assigns the target goal pointer and m_vTargetPosition. Edge Cases & Invariants: Assumes every active vehicle has a non-null m_pCurrentGoal and m_nNumGoals > 0 when any goal triggers; note the while (m_aGoals[nNext].m_nType != 2) loop is a guard that terminates immediately when entered from the m_nType == 2 branch. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Declaring Vector vDiff outside the outer vehicle loop and assigning vDiff.x/y/z directly causes &vDiff to escape across iterations into VectorLength, creating the exact memory-alias barrier that prevents c2.dll from hoisting mov eax, [eax+0x10] above fstp [esp+0x4c], achieving a 100% verbatim 126/126 instruction match.
 */

#include "je_common.h"

struct Vector {
    float x, y, z;
    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern float VectorLength(const Vector& rVec);

struct CCrowdGoal {
    uint8_t m_nType;
    unsigned char m_pad01[0x3];
    Vector m_vPosition;
    float m_fRadius;
    unsigned char m_pad14[0x8];
};

struct CCrowdVehicle {
    Vector m_vPosition;
    Vector m_vTargetPosition;
    unsigned char m_pad18[0x31];
    uint8_t m_nState;
    unsigned char m_pad4A[0x12];
    CCrowdGoal* m_pCurrentGoal;
    unsigned char m_pad60[0x14];

    void SetPosition(Vector vPos);
    void SetForward(Vector vDir);
};

class CCrowdObject {
public:
    unsigned char m_pad00[0xac];
    CCrowdGoal m_aGoals[30];
    CCrowdVehicle m_aVehicles[60];
    int m_nNumVehicles;
    int m_nSelectedVehicle;
    uint8_t m_nNumGoals;

    void SpawnAndKill();
};

void CCrowdObject::SpawnAndKill() {
    Vector vDiff;
    for (int i = 0; i < m_nNumVehicles; i++) {
        CCrowdGoal* pGoal = m_aVehicles[i].m_pCurrentGoal;
        if (pGoal->m_nType == 3) {
            CCrowdVehicle* pVehicle = &m_aVehicles[i];
            Vector vPos = pVehicle->m_vPosition;
            Vector vGoalPos = pGoal->m_vPosition;
            vDiff.x = vGoalPos.x - vPos.x;
            vDiff.y = vGoalPos.y - vPos.y;
            vDiff.z = vGoalPos.z - vPos.z;
            float fRadius = pGoal->m_fRadius;
            if (VectorLength(vDiff) < fRadius) {
                for (int j = 0; j < m_nNumGoals; j++) {
                    if (m_aGoals[j].m_nType == 2) {
                        pVehicle->SetPosition(m_aGoals[j].m_vPosition);
                        pVehicle->SetForward(Vector(1.0f, 0.0f, 0.0f));
                        m_aVehicles[i].m_nState = 2;
                        int nNext = j;
                        while (m_aGoals[nNext].m_nType != 2) {
                            nNext = (nNext + i + 1) % m_nNumGoals;
                        }
                        CCrowdGoal* pNext = &m_aGoals[nNext];
                        pVehicle->m_pCurrentGoal = pNext;
                        pVehicle->m_vTargetPosition = pNext->m_vPosition;
                    }
                }
            }
        }
    }
}
