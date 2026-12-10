// Function: je_render_00636c90
// Address:  0x00636c90 (343 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:15:25.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00636c90
/*
 * Notes:
 * CParticleEmitter::EmitBurst (0x00636c90, 343 B, Aurora_Renderer_D3D9.cpp) updates an Aurora particle emitter for the current frame and, when a burst emission is pending, optionally triggers a radial blast wave effect and spawns the burst's particles into the emitter's active particle array.
 * 
 * Parameters and key class layout:
 * - fDeltaTime (float): elapsed frame time passed to UpdateEmitter and CreateParticle (callee cleans 4 bytes via ret 0x4).
 * - CParticleEmitter: virtual GetWorldTransform(SVector3*, SQuaternion*) at vtable +0x0C (slot 3); CEmitterData* m_pData (+0x04, containing float m_fBlastRadius at +0x40 and float m_fBlastLength at +0x44); CEmitterOwner* m_pOwner (+0x38, float m_fScale at +0x238); float m_fBurstCount (+0xA4); uint8_t m_bBurstPending (+0x11C); CParticleArray m_aParticles (+0x1C0: m_pElements +0x1C0, m_nNum +0x1C4, m_nCapacity +0x1C8).
 * - CRenderScene (g_pRenderScene): CBlastManager* m_pBlastManager at +0x444.
 * 
 * Algorithm & side effects:
 * 1. Caches m_pData, truncates m_fBurstCount to int nCount, determines fScale = m_pOwner ? m_pOwner->m_fScale : 1.0f, and updates existing particles via UpdateEmitter(fDeltaTime).
 * 2. If nCount != 0 and m_bBurstPending != 0:
 *    - If pData->m_fBlastRadius != 0.0f, initializes local vPos = (0,0,0) and identity qRot = (1,0,0,0), queries GetWorldTransform(&vPos, &qRot), and calls g_pRenderScene->m_pBlastManager->SpawnBlast(&vPos, m_fBlastRadius, m_fBlastLength, 1.0f).
 *    - Loops nCount times calling CreateParticle(fDeltaTime, fScale); non-null particles are appended to m_aParticles (growing capacity from 0 to 8, then doubling via Allocate).
 * 3. Clears m_bBurstPending = 0 before returning.
 * 
 * Compiler codegen details:
 * - Initializing qRot fields in reverse order (z, y, x, w = 1.0f) and truncating m_fBurstCount with plain (int) reproduces the exact /G7 inline fnstcw/fldcw/fistp sequence, 0x24-byte stack layout, and 98/98 matching instructions on MSVC 7.1 /O2.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class CParticleInstance;

class CParticleArray {
public:
    CParticleInstance** m_pElements; // +0x00
    int m_nNum;                      // +0x04
    int m_nCapacity;                 // +0x08

    void Allocate(int nNewCap);
    void Add(CParticleInstance* pParticle)
    {
        if (m_nNum == m_nCapacity) {
            Allocate(m_nCapacity ? (m_nCapacity * 2) : 8);
        }
        m_pElements[m_nNum] = pParticle;
        ++m_nNum;
    }
};

class CBlastManager {
public:
    void SpawnBlast(const SVector3* pPos, float fRadius, float fLength, float fAlpha);
};

class CRenderScene {
public:
    uint32_t m_pad00[0x444 / 4];
    CBlastManager* m_pBlastManager; // +0x444
};

extern CRenderScene* g_pRenderScene;

class CEmitterData {
public:
    uint32_t m_pad00[0x40 / 4];
    float m_fBlastRadius; // +0x40
    float m_fBlastLength; // +0x44
};

class CEmitterOwner {
public:
    uint32_t m_pad00[0x238 / 4];
    float m_fScale; // +0x238
};

class CParticleEmitter {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void GetWorldTransform(SVector3* pPos, SQuaternion* pRot); // +0x0C (slot 3)

    CEmitterData* m_pData;                // +0x04
    uint32_t m_pad08[(0x38 - 0x08) / 4];
    CEmitterOwner* m_pOwner;              // +0x38
    uint32_t m_pad3C[(0xA4 - 0x3C) / 4];
    float m_fBurstCount;                  // +0xA4
    uint32_t m_padA8[(0x11C - 0xA8) / 4];
    uint8_t m_bBurstPending;              // +0x11C
    uint8_t m_pad11D;
    uint16_t m_pad11E;
    uint32_t m_pad120[(0x1C0 - 0x120) / 4];
    CParticleArray m_aParticles;          // +0x1C0

    void UpdateEmitter(float fDeltaTime);
    CParticleInstance* CreateParticle(float fDeltaTime, float fScale);
    void EmitBurst(float fDeltaTime);
};

void CParticleEmitter::EmitBurst(float fDeltaTime)
{
    CEmitterData* pData = m_pData;
    int nCount = (int)m_fBurstCount;
    float fScale = (m_pOwner != 0) ? m_pOwner->m_fScale : 1.0f;

    UpdateEmitter(fDeltaTime);

    if (nCount != 0 && m_bBurstPending != 0) {
        if (pData->m_fBlastRadius != 0.0f) {
            SVector3 vPos;
            vPos.x = 0.0f;
            vPos.y = 0.0f;
            vPos.z = 0.0f;
            SQuaternion qRot;
            qRot.z = 0.0f;
            qRot.y = 0.0f;
            qRot.x = 0.0f;
            qRot.w = 1.0f;
            GetWorldTransform(&vPos, &qRot);
            g_pRenderScene->m_pBlastManager->SpawnBlast(&vPos, pData->m_fBlastRadius, pData->m_fBlastLength, 1.0f);
        }

        for (int i = 0; i < nCount; ++i) {
            CParticleInstance* pParticle = CreateParticle(fDeltaTime, fScale);
            if (pParticle != 0) {
                m_aParticles.Add(pParticle);
            }
        }
    }

    m_bBurstPending = 0;
}
