// Function: je_crt_00512310
// Address:  0x00512310 (1971 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:10:02.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512310
/*
 * Notes:
 * Subsystem & Role: Visual Effects (`cvisualeffect.cpp`) — `CVisualEffect::LoadVisualEffect` initializes a visual effect instance from `visualeffects.2da` (table index 7 in `CGameRules::m_p2DArrays`), resolves target and optional source game objects, loads either a standalone area-placed `CVisualEffectModel` or an attached `fxnode` model node, and starts playback.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (`CVisualEffect*` in ECX): `+0x00 m_sTargetNode`, `+0x0c m_sSourceNode`, `+0x18 m_sProgModel`, `+0x24 m_sProgTexture`, `+0x30 m_vOffset`, `+0x3c m_oidTarget`, `+0x40 m_oidSource`, `+0x4c m_pModelNode`, `+0x58 m_nDefaultDuration`, `+0x60 m_nState`, `+0x68 m_bActive`, `+0x70 m_nVfxId`, `+0x74 m_bHasDuration`, `+0x85 m_nType`, `+0x94 m_sSound`, `+0xfc m_nElapsed`, `+0x10c..0x120` camera shake and rumble parameters, `+0x130 m_pModel`, `+0x134 m_pArea`, `+0x138 m_nDuration`, `+0x13c m_bInfinite`, `+0x144 m_nSubType`.
 * - Stack arguments (`ret 0x38`): `nVfxId` (`uint16_t`), `bInstant` (`int`), `nDuration` (`int`), `nSubType` (`int`), `oidTarget` (`int`), `oidSource` (`int`), `sTargetNode` (`const CExoStr&`), `sSourceNode` (`const CExoStr&`), `vOffset` (`Vector3`), `vPos` (`Vector3`).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches 2DA table 7 with bounds assertion (`exobase.h:0x72b`), sets `m_bInfinite = 1` if `nDuration == 0 && bInstant == 0`, copies parameters, and looks up `pTargetObj` (returning 0 if missing) and `pSourceObj`.
 * 2. Maps `nVfxId` to a 2DA row via `CGameRules::GetVisualEffectRow`, loads `LowGoreModel` when gore is disabled (falling back to `Model` if empty), then reads `Type`, `ProgModel`, `ProgTexture`, `ShakeType`/`ShakeDelay`/`ShakeDuration` (default `0`), `RumblePattern` (default `-1`), `RumbleCutOff`/`RumbleRadius` (default `0.0f`), `CameraShake`, and `Sound`.
 * 3. Maps `sType` (`M`=5, `T`=1, `E`=2, `B`=3, `R`=6, else `0xff`) and sets `m_bHasDuration = !bInstant`.
 * 4. Queries `pTargetObj->GetArea()`: if an area object is returned, clears `m_oidSource = -1`, allocates `CVisualEffectModel`, calls `LoadModel(sModel, 0xff)` and `GetRootNode(0xff)` (returning 0 on failure unless `nCameraShake != 0`), and calls `SetPosition(vPos, 1)`. Otherwise verifies target/source attachment nodes on scene objects (defaulting to `"root"`) and creates an `"fxnode"` model if `sModel` is non-empty, logging a warning on load failure.
 * 5. Copies `m_vOffset`, sets `m_nDuration`/`m_nDefaultDuration` (`0`/`1000` for instant effects, else `nDuration`/`0`), activates the effect, and calls `StartEffect()`.
 * 
 * Codegen Notes:
 * - Compiles under MSVC 7.1 `/O2 /G7 /EHsc` with exact `sub esp, 0x28` frame and 16 EH unwind states.
 * - Implicit `CResRefId(const CExoStr&)` conversion in `LoadModel(sModel, 0xff)` constructs the 16-byte `CResRef` argument directly on the call stack without a local temporary; `GetObjectArray()`, `GetOptions()`, and `GetGoreEnabled()` inline getters match exact register allocation across all 13 2DA queries.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
    void Warning(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};
extern CExoBase* g_pExoBase;

struct CExoStr {
    char* m_sString;
    int m_nBufferLength;
    int m_nPoolId;

    CExoStr();
    CExoStr(const char* szStr);
    ~CExoStr();
    CExoStr& operator=(const CExoStr& other);
    CExoStr& operator=(const char* szStr);
    int operator==(const char* szStr) const;
    const char* CStr() const;
    int GetLength() const;
};

struct CResRefId {
    int m_resRef[4];

    CResRefId(const CExoStr& sStr);
};

struct C2DA {
    int GetCExoStringEntry(int nRow, const CExoStr& sCol, CExoStr* pOut);
    int GetINTEntry(int nRow, const CExoStr& sCol, int* pOut);
    int GetFLOATEntry(int nRow, const CExoStr& sCol, float* pOut);
};

struct C2DArrays {
    unsigned int m_nHeader;
    int m_nNum;
    int m_nAlloc;
    C2DA** m_pData;

    C2DA*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CGameRules {
    C2DArrays* m_p2DArrays;

    int GetVisualEffectRow(int nVfxId);
};
extern CGameRules* g_pGameRules;

struct CSceneNode {
    virtual void VFunc(int);
    void* m_pad;
};

struct CModelNode {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual void VF0C();
    virtual void VF10();
    virtual void VF14();
    virtual void VF18();
    virtual void VF1C();
    virtual void VF20();
    virtual void VF24();
    virtual void VF28();
    virtual void VF2C();
    virtual void VF30();
    virtual void VF34();
    virtual void VF38();
    virtual void VF3C();
    virtual void VF40();
    virtual void VF44();
    virtual void VF48();
    virtual void VF4C();
    virtual void VF50();
    virtual void VF54();
    virtual void VF58();
    virtual void VF5C();
    virtual void VF60();
    virtual void VF64();
    virtual void VF68();
    virtual void VF6C();
    virtual void VF70();
    virtual void VF74();
    virtual void VF78();
    virtual void VF7C();
    virtual void VF80();
    virtual void VF84();
    virtual void VF88();
    virtual void VF8C();
    virtual void VF90();
    virtual void VF94();
    virtual void VF98();
    virtual void VF9C();
    virtual void VFA0();
    virtual void VFA4();
    virtual void VFA8();
    virtual void VFAC();
    virtual void VFB0();
    virtual void VFB4();
    virtual void VFB8();
    virtual void VFBC();
    virtual void VFC0();
    virtual void VFC4();
    virtual void VFC8();
    virtual void VFCC();
    virtual void VFD0();
    virtual void VFD4();
    virtual void VFD8();
    virtual void VFDC();
    virtual void VFE0();
    virtual void VFE4();
    virtual void VFE8();
    virtual void VFEC();
    virtual void VFF0();
    virtual void VFF4();
    virtual void VFF8();
    virtual void VFFC();
    virtual void VF100();
    virtual void VF104();
    virtual void VF108();
    virtual void VF10C();
    virtual void VF110();
    virtual void VF114();
    virtual void VF118();
    virtual void VF11C();
    virtual void VF120();
    virtual void VF124();
    virtual void VF128();
    virtual void VF12C();
    virtual void VF130();
    virtual void VF134();
    virtual void VF138();
    virtual void VF13C();
    virtual void SetRenderFlag(int nFlag);   // +0x140
    virtual void VF144();
    virtual void VF148();
    virtual void VF14C();
    virtual void VF150();
    virtual void VF154();
    virtual void InitializeNode();           // +0x158
    virtual void VF15C();
    virtual void VF160();
    virtual void VF164();
    virtual void VF168();
    virtual void VF16C();
    virtual void VF170();
    virtual void VF174();
    virtual void VF178();
    virtual void VF17C();
    virtual void VF180();
    virtual void VF184();
    virtual int FindNode(const char* szName); // +0x188
};

struct CVisualEffectModel {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual CModelNode* GetRootNode(int nFlags);     // +0x0c
    virtual void VF10();
    virtual void VF14();
    virtual int LoadModel(CResRefId resRef, int nFlags); // +0x18
    virtual void VF1C();
    virtual void VF20();
    virtual void VF24();
    virtual void VF28();
    virtual void VF2C();
    virtual void VF30();
    virtual void VF34();
    virtual void VF38();
    virtual void SetPosition(Vector3 vPos, int bImmediate); // +0x3c

    unsigned char m_pad04[0x54];

    CVisualEffectModel();
};

struct CSceneObject {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual CModelNode* GetRootNode(int nFlags); // +0x0c
};

struct CGameObject {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual void VF0C();
    virtual void VF10();
    virtual void VF14();
    virtual void VF18();
    virtual void VF1C();
    virtual void VF20();
    virtual void VF24();
    virtual void VF28();
    virtual void* GetArea();          // +0x2c
    virtual void VF30();
    virtual void VF34();
    virtual void VF38();
    virtual void VF3C();
    virtual void VF40();
    virtual void VF44();
    virtual void VF48();
    virtual void VF4C();
    virtual void VF50();
    virtual void VF54();
    virtual void VF58();
    virtual void VF5C();
    virtual void VF60();
    virtual void VF64();
    virtual void VF68();
    virtual void VF6C();
    virtual void VF70();
    virtual void VF74();
    virtual void VF78();
    virtual void VF7C();
    virtual void VF80();
    virtual void VF84();
    virtual void VF88();
    virtual void VF8C();
    virtual void VF90();
    virtual void VF94();
    virtual void VF98();
    virtual void VF9C();
    virtual void VFA0();
    virtual void VFA4();
    virtual void VFA8();
    virtual void VFAC();
    virtual void VFB0();
    virtual void VFB4();
    virtual void VFB8();
    virtual void VFBC();
    virtual void VFC0();
    virtual void VFC4();
    virtual void VFC8();
    virtual CSceneObject* GetSceneObject(); // +0xcc
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const unsigned int& oid);
};

struct CGameOptions {
    unsigned char m_pad00[0xd4];
    int m_bGoreEnabled;

    int GetGoreEnabled() const { return m_bGoreEnabled; }
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray; // +0xa0
    unsigned char m_padA4[0x14];
    CGameOptions* m_pOptions;         // +0xb8

    CGameObjectArray* GetObjectArray() const { return m_pObjectArray; }
    CGameOptions* GetOptions() const { return m_pOptions; }
};
extern CGameApp* g_pGameApp;

CModelNode* CreateFxModelNode(const char* szModel, const char* szNode, int a, int b, int c);

struct CVisualEffect {
    CExoStr m_sTargetNode;         // +0x00
    CExoStr m_sSourceNode;         // +0x0c
    CExoStr m_sProgModel;          // +0x18
    CExoStr m_sProgTexture;        // +0x24
    Vector3 m_vOffset;             // +0x30
    int m_oidTarget;               // +0x3c
    int m_oidSource;               // +0x40
    unsigned char m_pad44[0x08];
    CModelNode* m_pModelNode;      // +0x4c
    unsigned char m_pad50[0x08];
    int m_nDefaultDuration;        // +0x58
    unsigned char m_pad5C[0x04];
    int m_nState;                  // +0x60
    unsigned char m_pad64[0x04];
    int m_bActive;                 // +0x68
    unsigned char m_pad6C[0x04];
    unsigned short m_nVfxId;       // +0x70
    unsigned char m_pad72[0x02];
    unsigned char m_bHasDuration;  // +0x74
    unsigned char m_pad75[0x10];
    unsigned char m_nType;         // +0x85
    unsigned char m_pad86[0x0e];
    CExoStr m_sSound;              // +0x94
    unsigned char m_padA0[0x5c];
    int m_nElapsed;                // +0xfc
    unsigned char m_pad100[0x0c];
    int m_nShakeType;              // +0x10c
    int m_nShakeDelay;             // +0x110
    int m_nShakeDuration;          // +0x114
    int m_nRumblePattern;          // +0x118
    float m_fRumbleCutOff;         // +0x11c
    float m_fRumbleRadius;         // +0x120
    unsigned char m_pad124[0x0c];
    CVisualEffectModel* m_pModel;  // +0x130
    void* m_pArea;                 // +0x134
    int m_nDuration;               // +0x138
    int m_bInfinite;               // +0x13c
    unsigned char m_pad140[0x04];
    int m_nSubType;                // +0x144

    void StartEffect();
    int LoadVisualEffect(unsigned short nVfxId, int bInstant, int nDuration, int nSubType,
                         int oidTarget, int oidSource,
                         const CExoStr& sTargetNode, const CExoStr& sSourceNode,
                         Vector3 vOffset, Vector3 vPos);
};

int CVisualEffect::LoadVisualEffect(unsigned short nVfxId, int bInstant, int nDuration, int nSubType,
                                    int oidTarget, int oidSource,
                                    const CExoStr& sTargetNode, const CExoStr& sSourceNode,
                                    Vector3 vOffset, Vector3 vPos) {
    CExoStr sType;
    CExoStr sModel;

    C2DA* pVfx2DA = (*g_pGameRules->m_p2DArrays)[7];

    if (nDuration == 0 && bInstant == 0) {
        m_bInfinite = 1;
    }

    m_nSubType = nSubType;
    m_oidTarget = oidTarget;
    m_nVfxId = nVfxId;
    m_nState = 1;
    m_oidSource = oidSource;
    m_sTargetNode = sTargetNode;
    m_sSourceNode = sSourceNode;

    CGameObject* pTargetObj = g_pGameApp->GetObjectArray()->GetGameObject((unsigned int)m_oidTarget);
    if (!pTargetObj) {
        return 0;
    }

    CGameObject* pSourceObj = g_pGameApp->GetObjectArray()->GetGameObject((unsigned int)m_oidSource);
    int nRow = g_pGameRules->GetVisualEffectRow(nVfxId);

    bool bGotModel = false;
    if (!g_pGameApp->GetOptions()->GetGoreEnabled()) {
        pVfx2DA->GetCExoStringEntry(nRow, "LowGoreModel", &sModel);
        if (sModel.m_sString && sModel.m_sString[0] != '\0') {
            bGotModel = true;
        }
    }
    if (!bGotModel) {
        pVfx2DA->GetCExoStringEntry(nRow, "Model", &sModel);
    }

    pVfx2DA->GetCExoStringEntry(nRow, "Type", &sType);
    pVfx2DA->GetCExoStringEntry(nRow, "ProgModel", &m_sProgModel);
    pVfx2DA->GetCExoStringEntry(nRow, "ProgTexture", &m_sProgTexture);

    if (!pVfx2DA->GetINTEntry(nRow, "ShakeType", &m_nShakeType)) {
        m_nShakeType = 0;
    }
    if (!pVfx2DA->GetINTEntry(nRow, "ShakeDelay", &m_nShakeDelay)) {
        m_nShakeDelay = 0;
    }
    if (!pVfx2DA->GetINTEntry(nRow, "ShakeDuration", &m_nShakeDuration)) {
        m_nShakeDuration = 0;
    }
    if (!pVfx2DA->GetINTEntry(nRow, "RumblePattern", &m_nRumblePattern)) {
        m_nRumblePattern = -1;
    }
    if (!pVfx2DA->GetFLOATEntry(nRow, "RumbleCutOff", &m_fRumbleCutOff)) {
        m_fRumbleCutOff = 0.0f;
    }
    if (!pVfx2DA->GetFLOATEntry(nRow, "RumbleRadius", &m_fRumbleRadius)) {
        m_fRumbleRadius = 0.0f;
    }

    int nCameraShake = 0;
    pVfx2DA->GetINTEntry(nRow, "CameraShake", &nCameraShake);
    pVfx2DA->GetCExoStringEntry(nRow, "Sound", &m_sSound);

    if (sType == "M") {
        m_nType = 5;
    } else if (sType == "T") {
        m_nType = 1;
    } else if (sType == "E") {
        m_nType = 2;
    } else if (sType == "B") {
        m_nType = 3;
    } else if (sType == "R") {
        m_nType = 6;
    } else {
        m_nType = 0xff;
    }

    if (bInstant) {
        m_bHasDuration = 0;
    } else {
        m_bHasDuration = 1;
    }

    CModelNode* pNode = 0;
    m_pArea = pTargetObj->GetArea();
    if (m_pArea) {
        m_oidSource = -1;
        m_pModel = new CVisualEffectModel();
        if ((!m_pModel || !m_pModel->LoadModel(sModel, 0xff)) && !nCameraShake) {
            return 0;
        }
        m_pModelNode = m_pModel->GetRootNode(0xff);
        if (!m_pModelNode && !nCameraShake) {
            return 0;
        }
        m_nState = 0;
        m_pModel->SetPosition(vPos, 1);
    } else {
        if (pSourceObj) {
            pNode = pSourceObj->GetSceneObject()->GetRootNode(0xff);
            if (pNode && !pNode->FindNode(m_sTargetNode.CStr())) {
                m_sTargetNode = "root";
            }
        }
        if (pTargetObj->GetSceneObject()) {
            pNode = pTargetObj->GetSceneObject()->GetRootNode(0xff);
        }
        if (pNode && !pNode->FindNode(m_sSourceNode.CStr())) {
            m_sSourceNode = "root";
        }
        if (sModel.GetLength() > 0) {
            m_pModelNode = CreateFxModelNode(sModel.CStr(), "fxnode", 0, 0, 0);
            if (m_pModelNode) {
                m_nState = 0;
                m_pModelNode->SetRenderFlag(3);
                m_pModelNode->InitializeNode();
            } else {
                g_pExoBase->m_pDebug->Warning(0x1cb, ".\\cvisualeffect.cpp",
                    "CVisualEffect::LoadVisualEffect: Failed to load visual effect.");
            }
        }
    }

    m_vOffset = vOffset;
    if (!m_bHasDuration) {
        m_nDuration = 0;
        m_nDefaultDuration = 1000;
    } else {
        m_nDuration = nDuration;
        m_nDefaultDuration = 0;
    }
    m_bActive = 1;
    m_nElapsed = 0;
    StartEffect();
    return 1;
}
