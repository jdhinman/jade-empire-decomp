// Function: je_render_00636df0
// Address:  0x00636df0 (1318 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:32:19.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00636df0
/*
 * Notes:
 * Updates a mesh-vertex particle emitter in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`), synchronizing active particle count to `(int)m_fBirthRate` clamped by the emitter mesh vertex count, positioning newly spawned particles at rotated world-space mesh vertices, and trimming excess particles.
 * 
 * Signature & Key Structures:
 * - `__thiscall void CAuroraEmitter::UpdateMeshEmitter(float fDeltaTime)` (`ret 0x4`).
 * - `CAuroraEmitter`: `m_pData` (`CAuroraEmitterData*`) at `+0x04`, `m_fBirthRate` at `+0xA4`, `m_vPosition` (`Vector3`) at `+0x184`, `m_qOrientation` (`Quaternion` in WXYZ layout) at `+0x19C`, `m_aParticles` (`CExoArrayList<CAuroraParticle*>`) at `+0x1C0`.
 * - `CAuroraEmitterData`: `m_pVertices` (`Vector3*`) at `+0x1D8`, `m_nNumVertices` at `+0x1DC`.
 * - `CAuroraParticle`: `m_vPosition` (`Vector3`) at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Truncates `m_fBirthRate` to `int nTargetCount` via inline x87 `fnstcw`/`fldcw`/`fistp`.
 * 2. If `nTargetCount == 0`, removes and kills all existing particles from back to front via `m_aParticles.DelIndex` and `KillParticle` (`0x00635810`).
 * 3. If `m_aParticles.num == 0`: when `m_nNumVertices != 0`, spawns `min(nTargetCount, m_nNumVertices)` particles via `SpawnParticle(fDeltaTime, 1.0f)` (`0x00633fb0`), placing each at `m_qOrientation.RotateVector(m_pVertices[i]) + m_vPosition` and appending to `m_aParticles`; otherwise spawns a single particle.
 * 4. If `m_aParticles.num != 0`: when `m_nNumVertices != 0`, clamps `nDesired = min(nTargetCount, m_nNumVertices)`, spawns missing particles from `nCurCount..nDesired-1` (positioning at rotated vertices) or kills surplus particles from back to front, then updates all active particles via `UpdateParticles(fDeltaTime)` (`0x00635a50`).
 * 
 * Codegen Notes:
 * `Quaternion::RotateVector` uses `if (w == 1.0f || w == -1.0f)` (which MSVC 7.1 `/O2 /G7` compiles to integer `cmp DWORD PTR [esi+0x19c], 0x3f800000 / 0xbf800000`) and returns `Vector3(...)` directly to avoid an extra 12-byte stack temporary.
 */

struct Vector3 {
    float x, y, z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vector3 operator+(const Vector3& rhs) const {
        return Vector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct Quaternion {
    float w, x, y, z;

    __forceinline Vector3 RotateVector(const Vector3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float wx = w * x;
        float yz = z * y;
        float wy = w * y;
        float wz = w * z;

        return Vector3(
            ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) * 2.0f + v.x,
            ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f + v.y,
            ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) * 2.0f + v.z
        );
    }
};

template <class T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    void Allocate(int nSize);

    void Add(const T& t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }

    __forceinline void DelIndex(int idx) {
        num--;
        while (idx < num) {
            element[idx] = element[idx + 1];
            ++idx;
        }
    }
};

struct CAuroraParticle {
    unsigned char m_pad00[0x8];
    Vector3 m_vPosition;
};

struct CAuroraEmitterData {
    unsigned char m_pad00[0x1d8];
    Vector3* m_pVertices;
    int m_nNumVertices;
};

class CAuroraEmitter {
public:
    unsigned char m_pad00[0x4];
    CAuroraEmitterData* m_pData;
    unsigned char m_pad08[0x9c];
    float m_fBirthRate;
    unsigned char m_padA8[0xdc];
    Vector3 m_vPosition;
    unsigned char m_pad190[0xc];
    Quaternion m_qOrientation;
    unsigned char m_pad1AC[0x14];
    CExoArrayList<CAuroraParticle*> m_aParticles;

    CAuroraParticle* SpawnParticle(float fDeltaTime, float fScale);
    void KillParticle(CAuroraParticle* pParticle);
    void UpdateParticles(float fDeltaTime);

    void UpdateMeshEmitter(float fDeltaTime);
};

void CAuroraEmitter::UpdateMeshEmitter(float fDeltaTime) {
    CAuroraEmitterData* pData = m_pData;
    int nCurCount = m_aParticles.num;
    int nTargetCount = (int)m_fBirthRate;

    if (nTargetCount != 0) {
        int nNumVerts = pData->m_nNumVertices;
        CAuroraParticle* pNewPart;
        if (nCurCount == 0) {
            if (nNumVerts != 0) {
                int nSpawn = (nTargetCount < nNumVerts) ? nTargetCount : nNumVerts;
                for (int i = 0; i < nSpawn; ++i) {
                    CAuroraParticle* pPart = SpawnParticle(fDeltaTime, 1.0f);
                    if (pPart) {
                        pPart->m_vPosition = m_qOrientation.RotateVector(pData->m_pVertices[i]) + m_vPosition;
                        m_aParticles.Add(pPart);
                    }
                }
            } else {
                pNewPart = SpawnParticle(fDeltaTime, 1.0f);
                if (pNewPart) {
                    m_aParticles.Add(pNewPart);
                }
            }
        } else {
            if (nNumVerts != 0) {
                int nDesired = (nTargetCount < nNumVerts) ? nTargetCount : nNumVerts;
                if (nCurCount < nDesired) {
                    for (int i = nCurCount; i < nDesired; ++i) {
                        pNewPart = SpawnParticle(fDeltaTime, 1.0f);
                        if (pNewPart) {
                            pNewPart->m_vPosition = m_qOrientation.RotateVector(pData->m_pVertices[i]) + m_vPosition;
                            m_aParticles.Add(pNewPart);
                        }
                    }
                } else if (nCurCount > nDesired) {
                    while (nCurCount > nDesired) {
                        CAuroraParticle* pPart = m_aParticles.element[nCurCount - 1];
                        m_aParticles.DelIndex(nCurCount - 1);
                        KillParticle(pPart);
                        --nCurCount;
                    }
                }
            }
            UpdateParticles(fDeltaTime);
        }
    } else {
        while (nCurCount > 0) {
            CAuroraParticle* pPart = m_aParticles.element[nCurCount - 1];
            m_aParticles.DelIndex(nCurCount - 1);
            KillParticle(pPart);
            --nCurCount;
        }
    }
}
