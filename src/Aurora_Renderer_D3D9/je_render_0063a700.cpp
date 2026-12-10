// Function: je_render_0063a700
// Address:  0x0063a700 (348 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:25:21.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063a700
/*
 * Notes:
 * CParticleEmitter::InitializeEmitter (0x0063a700, 348 B, Aurora_Renderer_D3D9.cpp) configures a runtime Aurora particle emitter instance from its CEmitterData definition, resolving its update mode, blend mode, optional owner timer callback, texture asset, and initial transform history.
 * 
 * Class layout & fields:
 * - CParticleEmitter: virtual SyncTransform() at vtable +0xC8 (slot 50); CEmitterData* m_pData (+0x04); CEmitterOwner* m_pOwner (+0x38, virtual RegisterTimerCallback at vtable +0x6C); int m_nElapsedFrames (+0x120); float m_fNearBound (+0x128); float m_fFarBound (+0x12C); int m_nUpdateType (+0x130); int m_nBlendMode (+0x138); SVector3 m_vVelocity (+0x160); SVector3 m_vCurrentPos (+0x184) and m_vPreviousPos (+0x190); SQuaternion m_qCurrentRot (+0x19C) and m_qPreviousRot (+0x1AC); CTextureRef m_texture (+0x1CC); int m_nCallbackHandle (+0x234); uint8_t m_bTriggered (+0x238).
 * - CEmitterData: m_szUpdateType (+0x7C), m_szBlendMode (+0x9C), m_szTexture (+0xBC), m_nFlags (+0x1E4).
 * 
 * Algorithm & side effects:
 * 1. Parses m_nUpdateType via ParseEmitterUpdateType(pData->m_szUpdateType) and clears m_bTriggered = 0.
 * 2. If (pData->m_nFlags & 1) is set and m_pOwner is non-null, registers EmitterOwnerCallback (0x0063a0e0) for event 8 with a 10.0f interval and repeat flag 1, storing the handle in m_nCallbackHandle.
 * 3. Maps pData->m_szBlendMode case-insensitively: "Normal" -> 0, "PunchThrough" or "Punch-Through" -> 1, anything else -> 2.
 * 4. Loads m_texture from pData->m_szTexture, initializes bounds to 10000.0f, zeroes m_vVelocity and m_nElapsedFrames, calls SyncTransform(), and copies current position and rotation into m_vPreviousPos and m_qPreviousRot.
 * 
 * Compiler codegen details:
 * - Assigning temporary SVector3(0.0f, 0.0f, 0.0f) to m_vVelocity reproduces the exact 0xC-byte stack frame and component copy schedule, matching all 96/96 instructions identically on MSVC 7.1 /O2.
 */

extern "C" int _stricmp(const char* s1, const char* s2);
extern "C" int ParseEmitterUpdateType(const char* szUpdate);
extern "C" void EmitterOwnerCallback();

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct SQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class CTextureRef {
public:
    void Load(const char* szName, int nFlag1, int nFlag2, int nFlag3);
};

class CEmitterOwner {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual int RegisterTimerCallback(void* pFunc, int nEventId, void* pUserData, float fInterval, int bRepeat); // +0x6C (slot 27)
};

class CEmitterData {
public:
    uint32_t m_pad00[0x7C / 4];
    char m_szUpdateType[0x20]; // +0x7C
    char m_szBlendMode[0x20];  // +0x9C
    char m_szTexture[0x128];   // +0xBC
    uint32_t m_nFlags;         // +0x1E4
};

class CParticleEmitter {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void SyncTransform(); // +0xC8 (slot 50)

    CEmitterData* m_pData;               // +0x04
    uint32_t m_pad08[(0x38 - 0x08) / 4];
    CEmitterOwner* m_pOwner;             // +0x38
    uint32_t m_pad3C[(0x120 - 0x3C) / 4];
    int m_nElapsedFrames;                // +0x120
    uint32_t m_pad124;
    float m_fNearBound;                  // +0x128
    float m_fFarBound;                   // +0x12C
    int m_nUpdateType;                   // +0x130
    uint32_t m_pad134;
    int m_nBlendMode;                    // +0x138
    uint32_t m_pad13C[(0x160 - 0x13C) / 4];
    SVector3 m_vVelocity;                // +0x160
    uint32_t m_pad16C[(0x184 - 0x16C) / 4];
    SVector3 m_vCurrentPos;              // +0x184
    SVector3 m_vPreviousPos;             // +0x190
    SQuaternion m_qCurrentRot;           // +0x19C
    SQuaternion m_qPreviousRot;          // +0x1AC
    uint32_t m_pad1BC[(0x1CC - 0x1BC) / 4];
    CTextureRef m_texture;               // +0x1CC
    uint32_t m_pad1D0[(0x234 - 0x1D0) / 4];
    int m_nCallbackHandle;               // +0x234
    uint8_t m_bTriggered;                // +0x238

    void InitializeEmitter();
};

void CParticleEmitter::InitializeEmitter()
{
    CEmitterData* pData = m_pData;
    m_nUpdateType = ParseEmitterUpdateType(pData->m_szUpdateType);
    m_bTriggered = 0;

    if ((pData->m_nFlags & 1) != 0 && m_pOwner != 0) {
        m_nCallbackHandle = m_pOwner->RegisterTimerCallback((void*)EmitterOwnerCallback, 8, this, 10.0f, 1);
    }

    if (_stricmp(pData->m_szBlendMode, "Normal") == 0) {
        m_nBlendMode = 0;
    } else if (_stricmp(pData->m_szBlendMode, "PunchThrough") == 0 || _stricmp(pData->m_szBlendMode, "Punch-Through") == 0) {
        m_nBlendMode = 1;
    } else {
        m_nBlendMode = 2;
    }

    m_texture.Load(pData->m_szTexture, 0, 0, 0);
    m_fNearBound = 10000.0f;
    m_fFarBound = 10000.0f;
    m_vVelocity = SVector3(0.0f, 0.0f, 0.0f);
    m_nElapsedFrames = 0;
    SyncTransform();
    m_vPreviousPos = m_vCurrentPos;
    m_qPreviousRot = m_qCurrentRot;
}
