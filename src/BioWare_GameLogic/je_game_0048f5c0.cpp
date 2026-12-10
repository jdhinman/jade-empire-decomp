// Function: je_game_0048f5c0
// Address:  0x0048f5c0 (820 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:35:55.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f5c0
/*
 * Notes:
 * Subsystem & Role:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (CNWVirtualMachineCommands::ExecuteCommandSetAreaLightingOverride). Pops a boolean/integer enable flag from the scripting VM stack and toggles lighting/skybox override mode on the active area's renderer scene. When enabled (nEnable == 1), it allocates a fresh CSkyBox and copies the active player zone's CAreaLighting configuration (skybox textures, rotation/offset vectors, five 4-component color channels, fog near/color/vectors) into the scene.
 * 
 * Parameters & Key Struct Offsets:
 * - Parameters: nCmdId, nNumParams (standard VM command signature, ret 0x8); pops int nEnable via g_pAppManager->m_pVM (+0x9c)->StackPopInteger. Returns -100 (0xffffff9c) on stack underflow, 0 otherwise.
 * - CArea: +0x1c8 m_pScene (CScene*), +0x218 m_nLightingDirty (set to 1 on completion).
 * - CPlayerObject: +0x38 m_nZoneId (passed to CArea::GetAreaLighting).
 * - CAreaLighting: +0x98..+0xa0 scalar params, +0xa4/+0xb4 CExoResRef skybox textures, +0xc4/+0xd0 CVector3 skybox vectors, +0xdc/+0xe0 scalar params, +0xe4..+0x133 five 4-dword color blocks, +0x134 m_fFogNear, +0x138 m_nFogColor, +0x13c m_nField13C, +0x140/+0x14c fog CVector3 pairs.
 * - CSkyBox (0x60 bytes): +0x24/+0x30 CVector3 fields; texture slots set via SetTexture0/1/2.
 * - CScene: +0x370 m_nFogColor, +0x374 m_fFogNear, +0x390 m_nField390, +0x3ac m_bOverride; virtual setters at vtable +0xc0..+0xe8.
 * 
 * Algorithm & Codegen Notes:
 * Strings returned from CExoResRef::CStr() are validated against NULL and strstr(..., "NULL"), falling back to single-byte zero-initialized stack NUL strings when absent. The single C++ EH unwind state guards `new CSkyBox()`. Inline CScene::SetFog(int, double) with float truncation reproduces MSVC 7.1's x87 fld/fstp sequence interleaved with the integer fog-color copy (fld [esi+0x134]; mov ecx,[esi+0x138]; fstp [edi+0x374]; mov [edi+0x370],ecx).
 */

extern "C" char* strstr(const char* str, const char* strSearch);

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CExoResRef {
    char m_resRef[16];
    const char* CStr();
};

struct CSkyBox {
    unsigned char m_pad00[0x24];
    CVector3 m_vVec24; // +0x24
    CVector3 m_vVec30; // +0x30
    unsigned char m_pad3C[0x24]; // total 0x60

    CSkyBox();
    void SetTexture0(int nSlot, const char* szName);
    void SetTexture1(const char* szName);
    void SetTexture2(const char* szName);
};

struct CAreaLighting {
    unsigned char m_pad00[0x98];
    int m_nField98;        // +0x98
    int m_nField9C;        // +0x9c
    int m_nFieldA0;        // +0xa0
    CExoResRef m_sTexA4;   // +0xa4..+0xb3
    CExoResRef m_sTexB4;   // +0xb4..+0xc3
    CVector3 m_vVecC4;     // +0xc4..+0xcf
    CVector3 m_vVecD0;     // +0xd0..+0xdb
    int m_nFieldDC;        // +0xdc
    int m_nFieldE0;        // +0xe0
    int m_nColorE4[4];     // +0xe4..+0xf3
    int m_nColorF4[4];     // +0xf4..+0x103
    int m_nColor104[4];    // +0x104..+0x113
    int m_nColor114[4];    // +0x114..+0x123
    int m_nColor124[4];    // +0x124..+0x133
    float m_fFogNear;      // +0x134
    int m_nFogColor;       // +0x138
    int m_nField13C;       // +0x13c
    CVector3 m_vVec140;    // +0x140..+0x14b
    CVector3 m_vVec14C;    // +0x14c..+0x157
};

struct CScene {
    unsigned char m_pad04[0x36c];
    int m_nFogColor;       // +0x370
    float m_fFogNear;      // +0x374
    unsigned char m_pad378[0x18];
    int m_nField390;       // +0x390
    unsigned char m_pad394[0x18];
    bool m_bOverride;      // +0x3ac

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void SetColorC0(int r, int g, int b, int a); // +0xc0
    virtual void SetColorC4(int r, int g, int b, int a); // +0xc4
    virtual void SetColorC8(int r, int g, int b, int a); // +0xc8
    virtual void SetColorCC(int r, int g, int b, int a); // +0xcc
    virtual void SetColorD0(int r, int g, int b, int a); // +0xd0
    virtual void SetParamD4(int a, int b);               // +0xd4
    virtual void SetParamD8(int a);                      // +0xd8
    virtual void SetParamDC(int a);                      // +0xdc
    virtual void SetSkyBox(CSkyBox* pSkyBox);            // +0xe0
    virtual void SetParamE4(int a);                      // +0xe4
    virtual void SetFogVectors(CVector3* pA, CVector3* pB); // +0xe8
    void SetFog(int nCol, double fNear) {
        m_nFogColor = nCol;
        m_fFogNear = (float)fNear;
    }
};

struct CPlayerObject {
    unsigned char m_pad00[0x38];
    int m_nZoneId;
};

struct CArea {
    unsigned char m_pad00[0x1c8];
    CScene* m_pScene;       // +0x1c8
    unsigned char m_pad1CC[0x4c];
    int m_nLightingDirty;   // +0x218

    CAreaLighting* GetAreaLighting(int nZoneId);
};

struct CVirtualMachine {
    int StackPopInteger(int* pOut);
};

struct CGameWorld {
    CArea* GetArea();
    CPlayerObject* GetPlayer();
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;   // +0x9c
    CGameWorld* m_pGameWorld; // +0xa0

    CVirtualMachine* GetVM() { return m_pVM; }
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
};
extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetAreaLightingOverride(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetAreaLightingOverride(int nCmdId, int nNumParams) {
    int nEnable = 0;
    if (!g_pAppManager->GetVM()->StackPopInteger(&nEnable)) {
        return -100;
    }

    if (g_pAppManager->m_pGameWorld && g_pAppManager->m_pGameWorld->GetArea()) {
        CArea* pArea = g_pAppManager->m_pGameWorld->GetArea();
        CScene* pScene = pArea->m_pScene;
        bool bOverride = (nEnable == 1);
        pScene->m_bOverride = bOverride;
        if (nEnable == 1) {
            char cEmpty0 = 0;
            char cEmpty1 = 0;
            char cEmpty2 = 0;
            CSkyBox* pSkyBox = new CSkyBox();
            int nZoneId = g_pAppManager->m_pGameWorld->GetPlayer()->m_nZoneId;
            CAreaLighting* pLight = g_pAppManager->GetGameWorld()->GetArea()->GetAreaLighting(nZoneId);

            pScene->SetParamDC(pLight->m_nFieldE0);
            pScene->SetParamD8(pLight->m_nField98);
            pScene->SetParamD4(pLight->m_nField9C, pLight->m_nFieldA0);
            pScene->SetParamE4(pLight->m_nFieldDC);

            pSkyBox->SetTexture0(0, &cEmpty0);

            const char* szTex1 = pLight->m_sTexB4.CStr();
            if (szTex1 && !strstr(szTex1, "NULL")) {
                pSkyBox->SetTexture1(szTex1);
            } else {
                pSkyBox->SetTexture1(&cEmpty1);
            }

            const char* szTex2 = pLight->m_sTexA4.CStr();
            if (szTex2 && !strstr(szTex2, "NULL")) {
                pSkyBox->SetTexture2(szTex2);
            } else {
                pSkyBox->SetTexture2(&cEmpty2);
            }

            pSkyBox->m_vVec24 = pLight->m_vVecD0;
            pSkyBox->m_vVec30 = pLight->m_vVecC4;

            pScene->SetColorCC(pLight->m_nColorE4[0], pLight->m_nColorE4[1], pLight->m_nColorE4[2], pLight->m_nColorE4[3]);
            pScene->SetColorD0(pLight->m_nColorF4[0], pLight->m_nColorF4[1], pLight->m_nColorF4[2], pLight->m_nColorF4[3]);
            pScene->SetColorC0(pLight->m_nColor114[0], pLight->m_nColor114[1], pLight->m_nColor114[2], pLight->m_nColor114[3]);
            pScene->SetColorC8(pLight->m_nColor104[0], pLight->m_nColor104[1], pLight->m_nColor104[2], pLight->m_nColor104[3]);
            pScene->SetColorC4(pLight->m_nColor124[0], pLight->m_nColor124[1], pLight->m_nColor124[2], pLight->m_nColor124[3]);

            pScene->SetSkyBox(pSkyBox);
            pScene->SetFog(pLight->m_nFogColor, pLight->m_fFogNear);
            pScene->m_nField390 = pLight->m_nField13C;
            pScene->SetFogVectors(&pLight->m_vVec140, &pLight->m_vVec14C);
        }
        g_pAppManager->m_pGameWorld->GetArea()->m_nLightingDirty = 1;
    }

    return 0;
}
