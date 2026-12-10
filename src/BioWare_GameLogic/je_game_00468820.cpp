// Function: je_game_00468820
// Address:  0x00468820 (2482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:51:09.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00468820
/*
 * Notes:
 * CAreaEnvironment::ApplyEnvironment (0x00468820, 2,482 bytes, BioWare_GameLogic.cpp) applies an area atmosphere and environment preset to the active scene, audio system, post-processing bloom, and skybox.
 * 
 * Signature & Parameters:
 * - __thiscall void CAreaEnvironment::ApplyEnvironment(CWorldContext* pWorld, CAreaEnvironment* pPrevEnv, int bApplyMusic, int bSkipSkybox)
 * - Checks g_pAppManager->m_pServer->GetArea()->m_bDisableWater (+0x218) to suppress ocean setup when disabled per-area.
 * 
 * Key Subsystems & Offsets:
 * 1. Ocean/Water (+0x94..+0x157): When HasWater() is set and water is not suppressed, allocates a 0x60-byte CWaterRenderer, configures scene depth/wave/scale/speed, resolves bump (+0xb4) and env (+0xa4) CResRef textures (substituting empty string if NULL or containing "NULL"), copies UV offsets (+0xc4/+0xd0), pushes 5 RGBA color parameters (+0xe4..+0x133), attaches the renderer, writes OceanUVDirX/Y (+0x138/+0x134 -> scene +0x370/+0x374) and OceanMin/Max bounds (+0x140/+0x14c).
 * 2. Music (+0x19c): When bApplyMusic is nonzero and pPrevEnv != this, dispatches immediate (0x1071) or queued (0x106e) music triggers via CMusicManager, or starts playback on CMusicPlayer with an optional 0x20-byte CFloatInterpolator fade registered at g_pAppManager+0xebb0.
 * 3. Rim Light & Fog (+0x60..+0x93, +0x168): Smoothly blends rim color/power and fog near/far/color via CVectorInterpolator (0x30 B) and CFloatInterpolator (0x20 B) when transitions are allowed, m_fBlendTime > 0, and pPrevEnv != NULL; otherwise applies immediately.
 * 4. Ambient, Bloom, & Skybox (+0x78, +0x158..+0x1b3): Starts/stops ambient CResRef loops, updates bloom tint/thresholds/mode/strength, and reuses or reloads CSkyboxModel (+0x1b0) via _stricmp comparison against the target skybox ResRef before attaching on scene layer 3.
 * 
 * Compiler Notes:
 * MSVC 7.1 inline float getters produce the exact argument-spill slots and x87 fld/fstp sequence for SetOceanUVDir(GetOceanUVDirX(), GetOceanUVDirY()); throw() on same-TU interpolator constructors suppresses SEH states so only CWaterRenderer (state 0) and CExoString sSkybox (state 1) register unwind entries.
 */

#include <stddef.h>
#include <string.h>

struct CVector {
    float x;
    float y;
    float z;
};

struct CColor4 {
    float r;
    float g;
    float b;
    float a;
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;
    CExoString();
    ~CExoString();
    const char* CStr();
};

struct CResRef {
    char m_szResRef[16];
    const char* GetResRefStr();
    int IsValid();
    int operator==(const CResRef& other);
    void ToExoString(CExoString* pOut);
};

struct CWaterRenderer {
    unsigned char m_pad00[0x24];
    CVector m_vOffset1;
    CVector m_vOffset2;
    unsigned char m_pad3c[0x24];

    CWaterRenderer();
    void SetTextureSlot(int nSlot, const char* szName);
    void SetBumpTexture(const char* szName);
    void SetEnvTexture(const char* szName);
};

struct CBloomController {
    void SetTintColor(CVector* pColor);
};

struct CSceneRenderer {
    unsigned char m_pad04[0x36c];
    float m_fOceanUVDirX;        // 0x370
    float m_fOceanUVDirY;        // 0x374
    inline void SetOceanUVDir(float x, float y) { m_fOceanUVDirX = x; m_fOceanUVDirY = y; }
    unsigned char m_pad378[0x18];
    int m_nWaterParam3;          // 0x390
    unsigned char m_pad394[0x18];
    unsigned char m_bWaterEnabled; // 0x3ac
    unsigned char m_pad3ad[0x97];
    CBloomController* m_pBloom;  // 0x444

    virtual void V00();
    virtual void V04();
    virtual void SetFogEnabled(int bEnabled);                  // +0x08
    virtual void GetFogColor(CVector* pOutColor);              // +0x0c
    virtual void SetFogColor(CVector* pColor);                 // +0x10
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void GetFogRange(float* pOutNear, float* pOutFar); // +0x38
    virtual void SetFogRange(float fNear, float fFar);         // +0x3c
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void SetWaterColorC0(float r, float g, float b, float a); // +0xc0
    virtual void SetWaterColorC4(float r, float g, float b, float a); // +0xc4
    virtual void SetWaterColorC8(float r, float g, float b, float a); // +0xc8
    virtual void SetWaterColorCC(float r, float g, float b, float a); // +0xcc
    virtual void SetWaterColorD0(float r, float g, float b, float a); // +0xd0
    virtual void SetWaterScaleD4(float f1, float f2);                 // +0xd4
    virtual void SetWaterWaveD8(float fVal);                          // +0xd8
    virtual void SetWaterDepthDC(float fVal);                         // +0xdc
    virtual void SetWaterRenderer(CWaterRenderer* pWater);            // +0xe0
    virtual void SetWaterSpeedE4(float fVal);                         // +0xe4
    virtual void SetWaterVectorsE8(CVector* pV1, CVector* pV2);       // +0xe8
};

struct CMusicEntry {
    int m_bIsImmediate;
    float m_fFadeTime;
    inline float GetFadeTime() { return m_fFadeTime; }
};

struct CAudioTrack {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual int GetTrackType(); // +0x10
};

struct CAudioChannel {
    virtual void V00();
    virtual void* GetSceneObject(); // +0x04
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual float GetVolume(); // +0x58
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual CAudioTrack* GetActiveTrack(int nIndex); // +0x90
};

struct CMusicSub524 {
    int GetNodeId();
};

struct CMusicPlayer {
    void PlayTrack(CMusicEntry* pMusic, void* pSceneObj, int nNodeId, int nFlag);
};

struct CMusicSub117C {
    unsigned char m_pad00[0x14];
    CMusicPlayer* m_pPlayer;
};

struct CMusicManager {
    unsigned char m_pad00[0x524];
    CMusicSub524* m_pSub524;
    unsigned char m_pad528[0xc54];
    CMusicSub117C* m_pSub117C;

    void TriggerMusic(int nTrackType, CMusicEntry* pMusic);
};

struct CWorldContext {
    virtual void V00();
    virtual CSceneRenderer* GetSceneRenderer(); // +0x04
    virtual CAudioChannel* GetAudioChannel();   // +0x08
    virtual CMusicManager* GetMusicManager();   // +0x0c
    virtual int IsTransitionAllowed();          // +0x10
};

struct CArea {
    unsigned char m_pad00[0x218];
    int m_bDisableWater;
};

struct CGameServer {
    unsigned char m_pad00[0x124];
    CAudioChannel* m_pAudioChannel;

    CArea* GetArea();
};

struct CInterpolatorBase {
    unsigned char m_pad00[0x20];
};

struct CFloatInterpolator {
    unsigned char m_pad00[0x20];
    CFloatInterpolator(float fStart, float fEnd, float fDuration, void (*pfnCb)(void*, float), void* pTarget, int nFlag) throw();
};

struct CVectorInterpolator {
    unsigned char m_pad00[0x30];
    CVectorInterpolator(CVector vStart, CVector vEnd, float fDuration, void (*pfnCb)(void*, CVector), void* pTarget, int nFlag) throw();
};

struct CInterpolatorManager {
    void AddInterpolator(void* pInterp);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameServer* m_pServer;
    inline CGameServer* GetServer() { return m_pServer; }
    unsigned char m_padA4[0xeb0c];
    CInterpolatorManager m_InterpMgr; // 0xebb0
};

struct CSkyboxModelData {
    unsigned char m_pad00[0x8];
    char m_szName[64];
};

struct CSkyboxModel {
    unsigned char m_pad04[0x40];
    CSkyboxModelData* m_pData; // 0x44

    virtual ~CSkyboxModel();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void AttachToScene(CSceneRenderer* pScene, int nLayer); // +0x8c
};

extern CAppManager* g_pAppManager;

extern "C" void OnMusicFadeCallback(void* pTarget, float fVal);
extern "C" void OnRimColorCallback(void* pTarget, CVector vVal);
extern "C" void OnRimPowerCallback(void* pTarget, float fVal);
extern "C" void OnFogNearCallback(void* pTarget, float fVal);
extern "C" void OnFogFarCallback(void* pTarget, float fVal);
extern "C" void OnFogColorCallback(void* pTarget, CVector vVal);

extern "C" void GetRimLightParams(float* pR, float* pG, float* pB, float* pPower);
extern "C" void SetRimLightParams(float fR, float fG, float fB, float fPower);
extern "C" void SetFogAmbientColor(float fR, float fG, float fB, float fA);
extern "C" void PlayAmbientLoop(CResRef* pResRef, int nFlag);
extern "C" void StopAmbientLoop(CResRef* pResRef);
extern "C" void SetBloomThresholds(float fThresh, float fScale);
extern "C" void SetBloomMode(int nMode);
extern "C" void SetBloomStrength(float fStrength);
extern "C" CSkyboxModel* LoadSkyboxModel(const char* szName, const char* szEmpty, int a, int b, int c);

struct CAreaEnvironment {
    unsigned char m_pad00[0x60];
    float m_fFogNear;            // 0x60
    float m_fFogFar;             // 0x64
    CVector m_vFogColor;         // 0x68
    int m_nFogEnabled;           // 0x74
    CVector m_vBloomColor;       // 0x78
    float m_fRimPower;           // 0x84
    CVector m_vRimColor;         // 0x88
    int m_bHasWater;             // 0x94
    inline int HasWater() { return m_bHasWater; }
    float m_fWaterWave;          // 0x98
    float m_fWaterScale1;        // 0x9c
    float m_fWaterScale2;        // 0xa0
    CResRef m_WaterEnvResRef;    // 0xa4
    CResRef m_WaterBumpResRef;   // 0xb4
    CVector m_vWaterOffset2;     // 0xc4
    CVector m_vWaterOffset1;     // 0xd0
    float m_fWaterSpeed;         // 0xdc
    float m_fWaterDepth;         // 0xe0
    inline float GetWaterDepth() { return m_fWaterDepth; }
    inline float GetWaterWave() { return m_fWaterWave; }
    inline float GetWaterScale1() { return m_fWaterScale1; }
    inline float GetWaterScale2() { return m_fWaterScale2; }
    inline float GetWaterSpeed() { return m_fWaterSpeed; }
    inline float GetBlendTime() { return m_fBlendTime; }
    inline float GetFogNear() { return m_fFogNear; }
    inline float GetFogFar() { return m_fFogFar; }
    inline float GetBloomThresh() { return m_fBloomThresh; }
    inline float GetBloomScale() { return m_fBloomScale; }
    inline float GetBloomStrength() { return m_fBloomStrength; }
    CColor4 m_WaterColorCC;      // 0xe4
    CColor4 m_WaterColorD0;      // 0xf4
    CColor4 m_WaterColorC8;      // 0x104
    CColor4 m_WaterColorC0;      // 0x114
    CColor4 m_WaterColorC4;      // 0x124
    float m_fOceanUVDirY;        // 0x134
    float m_fOceanUVDirX;        // 0x138
    inline float GetOceanUVDirX() { return m_fOceanUVDirX; }
    inline float GetOceanUVDirY() { return m_fOceanUVDirY; }
    int m_nWaterParam3;          // 0x13c
    CVector m_vWaterVec1;        // 0x140
    CVector m_vWaterVec2;        // 0x14c
    float m_fBloomThresh;        // 0x158
    float m_fBloomScale;         // 0x15c
    float m_fBloomStrength;      // 0x160
    int m_nBloomMode;            // 0x164
    float m_fBlendTime;          // 0x168
    CResRef m_AmbientResRef;     // 0x16c
    unsigned char m_pad17c[0x20];
    CMusicEntry* m_pMusicEntry;  // 0x19c
    CResRef m_SkyboxResRef;      // 0x1a0
    inline CResRef GetSkyboxResRef() { return m_SkyboxResRef; }
    CSkyboxModel* m_pSkyboxModel;// 0x1b0

    void ApplyEnvironment(CWorldContext* pWorld, CAreaEnvironment* pPrevEnv, int bApplyMusic, int bSkipSkybox);
};

void CAreaEnvironment::ApplyEnvironment(CWorldContext* pWorld, CAreaEnvironment* pPrevEnv, int bApplyMusic, int bSkipSkybox) {
    CSceneRenderer* pScene = pWorld->GetSceneRenderer();
    int bWaterSuppressed = 0;
    if (g_pAppManager->m_pServer && g_pAppManager->m_pServer->GetArea() &&
        g_pAppManager->m_pServer->GetArea()->m_bDisableWater) {
        bWaterSuppressed = 1;
    }

    if (HasWater()) {
        if (!bWaterSuppressed) {
            char szEmpty0 = 0;
            char szEmpty1 = 0;
            char szEmpty2 = 0;
            CWaterRenderer* pWater = new CWaterRenderer();
            pScene->m_bWaterEnabled = 1;
            pScene->SetWaterDepthDC(GetWaterDepth());
            pScene->SetWaterWaveD8(GetWaterWave());
            pScene->SetWaterScaleD4(GetWaterScale1(), GetWaterScale2());
            pScene->SetWaterSpeedE4(GetWaterSpeed());
            pWater->SetTextureSlot(0, &szEmpty0);
            const char* szBump = m_WaterBumpResRef.GetResRefStr();
            if (szBump && !strstr(szBump, "NULL")) {
                pWater->SetBumpTexture(szBump);
            } else {
                pWater->SetBumpTexture(&szEmpty1);
            }
            const char* szEnv = m_WaterEnvResRef.GetResRefStr();
            if (szEnv && !strstr(szEnv, "NULL")) {
                pWater->SetEnvTexture(szEnv);
            } else {
                pWater->SetEnvTexture(&szEmpty2);
            }
            pWater->m_vOffset1 = m_vWaterOffset1;
            pWater->m_vOffset2 = m_vWaterOffset2;
            pScene->SetWaterColorCC(m_WaterColorCC.r, m_WaterColorCC.g, m_WaterColorCC.b, m_WaterColorCC.a);
            pScene->SetWaterColorD0(m_WaterColorD0.r, m_WaterColorD0.g, m_WaterColorD0.b, m_WaterColorD0.a);
            pScene->SetWaterColorC0(m_WaterColorC0.r, m_WaterColorC0.g, m_WaterColorC0.b, m_WaterColorC0.a);
            pScene->SetWaterColorC8(m_WaterColorC8.r, m_WaterColorC8.g, m_WaterColorC8.b, m_WaterColorC8.a);
            pScene->SetWaterColorC4(m_WaterColorC4.r, m_WaterColorC4.g, m_WaterColorC4.b, m_WaterColorC4.a);
            pScene->SetWaterRenderer(pWater);
            pScene->SetOceanUVDir(GetOceanUVDirX(), GetOceanUVDirY());
            pScene->m_nWaterParam3 = m_nWaterParam3;
            pScene->SetWaterVectorsE8(&m_vWaterVec1, &m_vWaterVec2);
        }
    } else if (!bWaterSuppressed) {
        pScene->m_bWaterEnabled = 0;
    }

    if (bApplyMusic) {
        CMusicEntry* pMusic = m_pMusicEntry;
        CAudioChannel* pAudio = pWorld->GetAudioChannel();
        CMusicManager* pMusicMgr = pWorld->GetMusicManager();
        if (pMusic && pAudio && pMusicMgr && pPrevEnv != this) {
            if (pMusic->m_bIsImmediate) {
                pMusicMgr->TriggerMusic(0x1071, pMusic);
            } else {
                if (!pAudio->GetActiveTrack(-1) ||
                    pAudio->GetActiveTrack(-1)->GetTrackType() == 0x1071 ||
                    pAudio->GetActiveTrack(-1)->GetTrackType() == 0x1072) {
                    pMusicMgr->TriggerMusic(0x106e, pMusic);
                } else if (g_pAppManager->GetServer()->m_pAudioChannel->GetActiveTrack(-1)->GetTrackType() != 0x1070) {
                    CMusicPlayer* pPlayer = pMusicMgr->m_pSub117C->m_pPlayer;
                    pPlayer->PlayTrack(
                        pMusic,
                        pAudio->GetSceneObject(),
                        pMusicMgr->m_pSub524->GetNodeId(),
                        0);
                    if (pMusic->m_fFadeTime > 0.0f) {
                        float fCurVol = pAudio->GetVolume();
                        float fFadeTime = pMusic->m_fFadeTime;
                        CFloatInterpolator* pFade = new CFloatInterpolator(
                            fCurVol, fFadeTime, 1.0f, OnMusicFadeCallback, pAudio, 0);
                        g_pAppManager->m_InterpMgr.AddInterpolator(pFade);
                    }
                }
            }
        }
    }

    CVector vRimColor = m_vRimColor;
    float fRimPower = m_fRimPower;
    if (pWorld->IsTransitionAllowed() && m_fBlendTime > 0.0f && pPrevEnv != 0) {
        CVector vCurRim;
        vCurRim.x = 0.0f;
        vCurRim.y = 0.0f;
        vCurRim.z = 0.0f;
        float fCurPower;
        GetRimLightParams(&vCurRim.x, &vCurRim.y, &vCurRim.z, &fCurPower);
        CVectorInterpolator* pColorInterp = new CVectorInterpolator(
            vCurRim, vRimColor, GetBlendTime(), OnRimColorCallback, pScene, 0);
        CFloatInterpolator* pPowerInterp = new CFloatInterpolator(
            fCurPower, fRimPower, GetBlendTime(), OnRimPowerCallback, pScene, 0);
        g_pAppManager->m_InterpMgr.AddInterpolator(pColorInterp);
        g_pAppManager->m_InterpMgr.AddInterpolator(pPowerInterp);
    } else {
        SetRimLightParams(vRimColor.x, vRimColor.y, vRimColor.z, fRimPower);
    }

    if (m_nFogEnabled == 1) {
        CVector vFogColor = m_vFogColor;
        pScene->SetFogEnabled(1);
        if (pWorld->IsTransitionAllowed() && m_fBlendTime > 0.0f && pPrevEnv != 0) {
            float fCurNear;
            float fCurFar;
            CVector vCurFogColor;
            pScene->GetFogRange(&fCurNear, &fCurFar);
            pScene->GetFogColor(&vCurFogColor);
            CFloatInterpolator* pNearInterp = new CFloatInterpolator(
                fCurNear, GetFogNear(), GetBlendTime(), OnFogNearCallback, pScene, 0);
            g_pAppManager->m_InterpMgr.AddInterpolator(pNearInterp);
            CFloatInterpolator* pFarInterp = new CFloatInterpolator(
                fCurFar, GetFogFar(), GetBlendTime(), OnFogFarCallback, pScene, 0);
            g_pAppManager->m_InterpMgr.AddInterpolator(pFarInterp);
            CVectorInterpolator* pFogColorInterp = new CVectorInterpolator(
                vCurFogColor, vFogColor, GetBlendTime(), OnFogColorCallback, pScene, 0);
            g_pAppManager->m_InterpMgr.AddInterpolator(pFogColorInterp);
        } else {
            pScene->SetFogColor(&vFogColor);
            pScene->SetFogRange(GetFogNear(), GetFogFar());
            SetFogAmbientColor(vFogColor.x, vFogColor.y, vFogColor.z, 1.0f);
        }
    } else {
        pScene->SetFogEnabled(0);
    }

    if (m_AmbientResRef.IsValid()) {
        PlayAmbientLoop(&m_AmbientResRef, 0);
    }
    if (pPrevEnv) {
        StopAmbientLoop(&pPrevEnv->m_AmbientResRef);
    }

    pScene->m_pBloom->SetTintColor(&m_vBloomColor);
    SetBloomThresholds(GetBloomThresh(), GetBloomScale());
    SetBloomMode(m_nBloomMode);
    SetBloomStrength(GetBloomStrength());

    if (m_SkyboxResRef.IsValid() && !bSkipSkybox) {
        if (pPrevEnv && m_SkyboxResRef == pPrevEnv->GetSkyboxResRef()) {
            CSkyboxModel* pPrevSky = pPrevEnv->m_pSkyboxModel;
            if (m_pSkyboxModel) {
                delete m_pSkyboxModel;
            }
            m_pSkyboxModel = pPrevSky;
            pPrevEnv->m_pSkyboxModel = 0;
        } else {
            CExoString sSkybox;
            m_SkyboxResRef.ToExoString(&sSkybox);
            CSkyboxModel* pSky = m_pSkyboxModel;
            if (pSky) {
                if (_stricmp(pSky->m_pData->m_szName, sSkybox.CStr()) != 0) {
                    CSkyboxModel* pNewSky = LoadSkyboxModel(sSkybox.CStr(), "", 0, 0, 0);
                    if (m_pSkyboxModel) {
                        delete m_pSkyboxModel;
                    }
                    m_pSkyboxModel = pNewSky;
                }
            } else {
                m_pSkyboxModel = LoadSkyboxModel(sSkybox.CStr(), "", 0, 0, 0);
            }
            m_pSkyboxModel->AttachToScene(pScene, 3);
            if (pPrevEnv) {
                if (pPrevEnv->m_pSkyboxModel) {
                    delete pPrevEnv->m_pSkyboxModel;
                }
                pPrevEnv->m_pSkyboxModel = 0;
            }
        }
    } else if (pPrevEnv) {
        if (pPrevEnv->m_pSkyboxModel) {
            delete pPrevEnv->m_pSkyboxModel;
        }
        pPrevEnv->m_pSkyboxModel = 0;
    }
}
