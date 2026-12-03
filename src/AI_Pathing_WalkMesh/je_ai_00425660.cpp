// Function: je_ai_00425660
// Address:  0x00425660 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:31:22.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425660
/*
 * Notes:
 * Synchronizes animated/interpolated environment or lighting state properties on an area/environment controller object. In the first loop (indices 0..25), it compares GetFloat(i) (0x00424E10) against the target float array at +0x240; for any mismatch it allocates a 0x2C-byte float transition task (0x00455BB0) with (i, m_fValues[i], nArg1, nArg2) and invokes Execute() (0x00455CE0). In the second loop (indices 0..4), it compares GetVector(j) (0x00425490) against the target Vector3 array at +0x2A8 via operator== (0x005C2930); for any mismatch it allocates a 0x44-byte vector transition task (0x00455C20) and executes it. Modders tuning area lighting, fog, or weather transitions can inspect the 26 float slots at +0x240 and 5 vector slots at +0x2A8.
 */

typedef int int32_t;
typedef unsigned short uint16_t;

struct Vector3;
extern int32_t __cdecl operator==(const Vector3& a, const Vector3& b);

struct Vector3 {
    float x, y, z;

    int32_t operator!=(const Vector3& rhs) const {
        return !(*this == rhs);
    }
};

struct CTaskBase {
    void Execute();
};

struct CFloatTask : public CTaskBase {
    char m_pad[0x2c];

    CFloatTask(uint16_t nIdx, float fVal, int32_t nArg1, int32_t nArg2);
};

struct CVecTask : public CTaskBase {
    char m_pad[0x44];

    CVecTask(uint16_t nIdx, const Vector3& vVal, int32_t nArg1, int32_t nArg2);
};

struct CEnvState {
    char m_pad0[0x240];
    float m_fValues[0x1a];
    Vector3 m_vValues[5];

    float GetFloat(int32_t nIdx);
    Vector3 GetVector(int32_t nIdx);
    void SyncChanges(int32_t nArg1, int32_t nArg2);
};

void CEnvState::SyncChanges(int32_t nArg1, int32_t nArg2) {
    for (uint16_t i = 0; i < 0x1a; i++) {
        if (GetFloat(i) != m_fValues[i]) {
            CFloatTask* pTask = new CFloatTask(i, m_fValues[i], nArg1, nArg2);
            pTask->Execute();
        }
    }
    for (uint16_t j = 0; j < 5; j++) {
        if (GetVector(j) != m_vValues[j]) {
            CVecTask* pTask = new CVecTask(j, m_vValues[j], nArg1, nArg2);
            pTask->Execute();
        }
    }
}
