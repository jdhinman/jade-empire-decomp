// Function: je_res_0064ccf0
// Address:  0x0064ccf0 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:59:13.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ccf0
/*
 * Notes:
 * Updates active area environment zones, weights and sorts candidate zones by normalized 2D distance, blends the active zone, and applies the resulting environment state (`Resource_Scripting.cpp`).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CEnvironmentManager*` (vtable +0x20 `UpdateZones`, +0x40 `PreUpdate`, +0x44 `ApplyEnvironment`, +0x4C `BlendToZone`).
 * - `pListenerPos` ([esp+0x3C]): `const Vector3*` reference position; `fParam` ([esp+0x40]): update parameter; `fDeltaTime` ([esp+0x44]): frame step in seconds.
 * - `+0x18 m_aZones`: `CExoArrayList<CEnvZone*>` (`+0x18 m_pElements`, `+0x1C m_nNum`, `+0x20 m_nArraySize`).
 * - `+0x78 m_pActiveZone`: current `CEnvZone*` (`+0x50 m_fRadius`, `+0x7C m_fBlend`, `+0x84 m_fWeight`, `+0x94 m_bActive`, `+0x98 m_fPosX`, `+0x9C m_fPosY`).
 * 
 * Algorithm & Codegen:
 * - Calls `PreUpdate()` and `UpdateZones()`, then gathers all active zones into a local SEH-guarded `CExoArrayList<CEnvZone*>`.
 * - Computes `m_fWeight = VectorMagnitude(Vector3(x - pos.x, y - pos.y, 0.0f)) / m_fRadius`, sorts with `qsort`, preserves `m_fBlend` across `BlendToZone(..., 3.0f)`, and dispatches `ApplyEnvironment()` when `g_nEnvMode == 1` or `ApplyDefaultEnvironment()` otherwise.
 * - Defining `CExoArrayList::Allocate` in-TU lets MSVC 7.1 prove `&aCandidates` does not escape, promoting its fields to `ebx`/`ecx`/`esi` for a 131/131 exact match.
 */

#include "je_common.h"

struct Vector3Ex {
    float x, y, z;
    Vector3Ex(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

extern "C" void __cdecl qsort(void* base, size_t num, size_t width, int (__cdecl* compare)(const void*, const void*));
extern "C" float __cdecl VectorMagnitude(const Vector3Ex* pVec);
extern "C" void __cdecl ApplyDefaultEnvironment();
extern "C" int __cdecl CompareEnvZones(const void* a, const void* b);

extern uint16_t g_nEnvMode;

struct CEnvZone {
    unsigned char m_pad00[0x50];
    float m_fRadius;
    unsigned char m_pad54[0x28];
    float m_fBlend;
    unsigned char m_pad80[0x4];
    float m_fWeight;
    unsigned char m_pad88[0xc];
    int m_bActive;
    float m_fPosX;
    float m_fPosY;
};

template <class T>
class CExoArrayList {
public:
    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        int nCopy = m_nNum;
        T* pOld = m_pElements;
        if (nSize < nCopy) {
            nCopy = nSize;
        }
        if (nSize != 0) {
            m_pElements = new T[nSize];
            if (!m_pElements) {
                m_pElements = pOld;
                return;
            }
            m_nArraySize = nSize;
        } else {
            m_nArraySize = 0;
            m_pElements = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nNum = nCopy;
    }

    void Add(const T& elem) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNum++] = elem;
    }

    T* m_pElements;
    int m_nNum;
    int m_nArraySize;
};

class CEnvironmentManager {
public:
    virtual void Unused00() = 0;
    virtual void Unused04() = 0;
    virtual void Unused08() = 0;
    virtual void Unused0C() = 0;
    virtual void Unused10() = 0;
    virtual void Unused14() = 0;
    virtual void Unused18() = 0;
    virtual void Unused1C() = 0;
    virtual void UpdateZones(const Vector3* pPos, float fParam) = 0;
    virtual void Unused24() = 0;
    virtual void Unused28() = 0;
    virtual void Unused2C() = 0;
    virtual void Unused30() = 0;
    virtual void Unused34() = 0;
    virtual void Unused38() = 0;
    virtual void Unused3C() = 0;
    virtual void PreUpdate() = 0;
    virtual void ApplyEnvironment() = 0;
    virtual void Unused48() = 0;
    virtual void BlendToZone(CEnvZone** ppActive, float* pBlend, CEnvZone* pTarget, float fDeltaTime, float fRate) = 0;

    void Update(const Vector3* pListenerPos, float fParam, float fDeltaTime);

    unsigned char m_pad04[0x14];
    CExoArrayList<CEnvZone*> m_aZones;
    unsigned char m_pad24[0x54];
    CEnvZone* m_pActiveZone;
};

void CEnvironmentManager::Update(const Vector3* pListenerPos, float fParam, float fDeltaTime) {
    PreUpdate();
    UpdateZones(pListenerPos, fParam);

    CExoArrayList<CEnvZone*> aCandidates;
    for (int i = 0; i < m_aZones.m_nNum; ++i) {
        if (m_aZones.m_pElements[i]->m_bActive) {
            aCandidates.Add(m_aZones.m_pElements[i]);
        }
    }

    for (int j = 0; j < aCandidates.m_nNum; ++j) {
        CEnvZone* pZone = aCandidates.m_pElements[j];
        Vector3Ex vDelta(pZone->m_fPosX - pListenerPos->x, pZone->m_fPosY - pListenerPos->y, 0.0f);
        pZone->m_fWeight = VectorMagnitude(&vDelta) / pZone->m_fRadius;
    }

    CEnvZone* pBestZone = 0;
    if (aCandidates.m_nNum > 0) {
        qsort(aCandidates.m_pElements, aCandidates.m_nNum, sizeof(CEnvZone*), CompareEnvZones);
        pBestZone = aCandidates.m_pElements[0];
    }

    float fSavedBlend;
    if (m_pActiveZone) {
        fSavedBlend = m_pActiveZone->m_fBlend;
    }

    BlendToZone(&m_pActiveZone, &fSavedBlend, pBestZone, fDeltaTime, 3.0f);

    if (m_pActiveZone) {
        m_pActiveZone->m_fBlend = fSavedBlend;
    }

    if (g_nEnvMode == 1) {
        ApplyEnvironment();
    } else {
        ApplyDefaultEnvironment();
    }
}
