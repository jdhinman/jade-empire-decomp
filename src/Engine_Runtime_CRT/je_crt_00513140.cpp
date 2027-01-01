// Function: je_crt_00513140
// Address:  0x00513140 (315 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:13:41.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00513140
/*
 * Notes:
 * AttachBoundModel binds the viewport tracked object into the portrait camera and scene. It resolves m_nObjectId, requires visual-root child 0xff, marks the control dirty, and in live-model mode configures m_pCamera from the +0x0c anchor and attaches the node to m_pScene. Mode byte +0x85 chooses a dedicated mode-3 attach path or the ordinary named attach, then runs follow-up helpers for modes 1, 2, and 5. Static-texture mode skips camera/scene binding but still runs the mode helpers. Modders changing portrait attachment names should edit GetAttachName; changing which viewports skip live binding means editing +0x134. The scratch CExoString is unused after construction but required for the observed SEH prologue and early returns.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    ~CExoString();
};

struct Vector3 {
    float x, y, z;
};

struct CVisualNode {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CVisualNode* GetChildNode(int nIndex);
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
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual void* GetRenderAttribute(int nSlot);
};

struct CGameObjectVisual {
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
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CVisualNode* GetVisualRoot();
};

struct CPortraitScene {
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
    virtual void SetRenderAttribute(void* pAttr);
    virtual void AttachModelNode(CVisualNode* pNode, const char* szRootName, int nArg3, int nArg4);
};

struct CClientExoApp {
    CGameObjectVisual* GetGameObject(unsigned int* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp;
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

struct CViewportAnchor {
    Vector3 m_vCameraOffset;
    const char* GetAttachName();
};

struct CGuiModelViewport {
    unsigned char m_pad00[0x0c];
    CViewportAnchor m_anchor;
    unsigned char m_pad18[0x24];
    unsigned int m_nObjectId;
    unsigned char m_pad40[0x0c];
    void* m_pCamera;
    CPortraitScene* m_pScene;
    unsigned char m_pad54[0x31];
    unsigned char m_nTargetMode;
    unsigned char m_pad86[0x02];
    int m_bNeedsRedraw;
    unsigned char m_pad8c[0xa8];
    int m_bUseStaticTexture;

    void ConfigureCamera(void* pCamera, CVisualNode* pModel, Vector3* pOffset);
    void HandleMode3();
    void HandleMode1();
    void HandleMode2();
    void HandleMode5();
    void AttachBoundModel();
};

void CGuiModelViewport::AttachBoundModel() {
    CExoString sScratch;
    unsigned int nObjectId = m_nObjectId;
    CGameObjectVisual* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(&nObjectId);
    if (pObject == 0) {
        return;
    }

    CVisualNode* pModel = pObject->GetVisualRoot()->GetChildNode(0xff);
    if (pModel == 0) {
        return;
    }

    m_bNeedsRedraw = 1;
    if (m_bUseStaticTexture == 0) {
        if (m_pCamera != 0) {
            ConfigureCamera(m_pCamera, pModel, &m_anchor.m_vCameraOffset);
        }
        if (m_pScene != 0) {
            if (m_nTargetMode != 3) {
                m_pScene->AttachModelNode(pModel, m_anchor.GetAttachName(), 0, 0);
            } else {
                HandleMode3();
            }
        }
    }
    switch (m_nTargetMode) {
    case 1:
        HandleMode1();
        break;
    case 2:
        HandleMode2();
        break;
    case 5:
        HandleMode5();
        break;
    }
}
