// Function: je_render_00630e10
// Address:  0x00630e10 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:26.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630e10
/*
 * Notes:
 * CAurParticleEmitter::ApplyWindToParticle updates an individual particle's position using sampled wind/turbulence velocity, periodically resampling the wind field from the render engine and optionally scaling the velocity by delta time.
 * 
 * Subsystem & Parameters:
 * - Part of the Aurora particle rendering subsystem (CAurParticleEmitter, __thiscall, cleans 0x14 bytes via ret 0x14).
 * - Parameters: CAurParticle* pParticle, int* pTimer, CVector* pVelocity, float fDeltaTime, and an unused fifth int parameter.
 * 
 * Key Struct Layout & Offsets:
 * - CAurParticleEmitter::m_nWindSampleInterval resides at +0x1C4.
 * - CAurParticle::m_vPosition (CVector, 12 bytes) resides at +0x08..+0x10.
 * - Global g_pRenderEngine (0x79E124) exposes virtual method SampleWindVelocity(CVector, float) returning CVector by value at vtable offset +0x12C.
 * - Global g_bSkipWindScaling (0x70B7F0) guards whether pVelocity is scaled by fDeltaTime via CVector::operator*=(float) (0x5C0C90).
 * 
 * Algorithm & Side Effects:
 * - Increments *pTimer by 10; if (*pTimer / m_nWindSampleInterval != 0), resamples *pVelocity from g_pRenderEngine->SampleWindVelocity(pParticle->m_vPosition, fDeltaTime) and decrements *pTimer by m_nWindSampleInterval.
 * - If g_bSkipWindScaling == 0, scales *pVelocity by fDeltaTime.
 * - Adds pVelocity component-wise onto pParticle->m_vPosition.
 * 
 * Compiler Codegen Notes:
 * - Writing the vector addition as pVelocity->x + pParticle->m_vPosition.x reproduces MSVC 7.1's exact x87 fld [ebp+0x0] / fadd [ebx+0x8] operand order on the first component, matching all 63 instructions identically.
 */

struct CVector {
    float x;
    float y;
    float z;

    void operator*=(float fScale);
    CVector& operator+=(const CVector& rhs) { x += rhs.x; y += rhs.y; z += rhs.z; return *this; }
};

struct CAurParticle {
    unsigned char m_pad00[0x8];
    CVector m_vPosition;
};

class CAurRenderEngine {
public:
    virtual void Pad000(); virtual void Pad004(); virtual void Pad008(); virtual void Pad00C();
    virtual void Pad010(); virtual void Pad014(); virtual void Pad018(); virtual void Pad01C();
    virtual void Pad020(); virtual void Pad024(); virtual void Pad028(); virtual void Pad02C();
    virtual void Pad030(); virtual void Pad034(); virtual void Pad038(); virtual void Pad03C();
    virtual void Pad040(); virtual void Pad044(); virtual void Pad048(); virtual void Pad04C();
    virtual void Pad050(); virtual void Pad054(); virtual void Pad058(); virtual void Pad05C();
    virtual void Pad060(); virtual void Pad064(); virtual void Pad068(); virtual void Pad06C();
    virtual void Pad070(); virtual void Pad074(); virtual void Pad078(); virtual void Pad07C();
    virtual void Pad080(); virtual void Pad084(); virtual void Pad088(); virtual void Pad08C();
    virtual void Pad090(); virtual void Pad094(); virtual void Pad098(); virtual void Pad09C();
    virtual void Pad0A0(); virtual void Pad0A4(); virtual void Pad0A8(); virtual void Pad0AC();
    virtual void Pad0B0(); virtual void Pad0B4(); virtual void Pad0B8(); virtual void Pad0BC();
    virtual void Pad0C0(); virtual void Pad0C4(); virtual void Pad0C8(); virtual void Pad0CC();
    virtual void Pad0D0(); virtual void Pad0D4(); virtual void Pad0D8(); virtual void Pad0DC();
    virtual void Pad0E0(); virtual void Pad0E4(); virtual void Pad0E8(); virtual void Pad0EC();
    virtual void Pad0F0(); virtual void Pad0F4(); virtual void Pad0F8(); virtual void Pad0FC();
    virtual void Pad100(); virtual void Pad104(); virtual void Pad108(); virtual void Pad10C();
    virtual void Pad110(); virtual void Pad114(); virtual void Pad118(); virtual void Pad11C();
    virtual void Pad120(); virtual void Pad124(); virtual void Pad128();
    virtual CVector SampleWindVelocity(CVector vPos, float fDeltaTime);
};

extern CAurRenderEngine* g_pRenderEngine;
extern int g_bSkipWindScaling;

class CAurParticleEmitter {
public:
    unsigned char m_pad00[0x1C4];
    int m_nWindSampleInterval;

    void ApplyWindToParticle(CAurParticle* pParticle, int* pTimer, CVector* pVelocity, float fDeltaTime, int nUnused);
};

void CAurParticleEmitter::ApplyWindToParticle(CAurParticle* pParticle, int* pTimer, CVector* pVelocity, float fDeltaTime, int nUnused)
{
    *pTimer += 10;
    if (*pTimer / m_nWindSampleInterval != 0)
    {
        *pVelocity = g_pRenderEngine->SampleWindVelocity(pParticle->m_vPosition, fDeltaTime);
        *pTimer -= m_nWindSampleInterval;
    }

    if (g_bSkipWindScaling == 0)
    {
        *pVelocity *= fDeltaTime;
    }

    pParticle->m_vPosition += *pVelocity;
}
