// Function: je_ui_00529c40
// Address:  0x00529c40 (327 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:23:46.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00529c40
/*
 * Notes:
 * Constructor CGuiScene::CGuiScene (0x00529c40, 327 bytes) in UI_GUI_Menus.cpp (original source: .\cguidrawable.cpp, line 2790).
 * 
 * Role & Subsystem:
 * Constructs a 3D GUI scene drawable widget used to render 3D models/portraits inside UI panels. Uses multiple inheritance (CGuiDrawable + CAuroraRenderListener), initializes its scene item list, name string, and offset vector under SEH, then creates and binds an Aurora render scene and camera.
 * 
 * Layout & Key Offsets:
 * - +0x00..+0x57: CGuiDrawable base (vtable at +0x00, CGuiRect at +0x04..+0x13 zeroed h/w/y/x, CGuiDrawableSub at +0x14, SEH state 0)
 * - +0x58: CAuroraRenderListener secondary base (secondary vtable, SEH state 1)
 * - +0x5c: m_pScene (CAuroraScene*), +0x60: m_pCamera (CAuroraCamera*)
 * - +0x64..+0x6f: m_aItems (CGuiSceneObjectList, SEH state 2)
 * - +0x70..+0x78: scene parameters zeroed after setup
 * - +0x7c..+0x87: m_sSceneName (12-byte CGuiExoString, SEH state 3)
 * - +0x88..+0x93: m_vOffset (CSceneVector3, default-zeroed then copied from g_vDefaultSceneOffset)
 * 
 * Algorithm & Codegen:
 * Creates "scene" and "camera" via __cdecl factory functions (cleaning 8 bytes together). If both succeed, initializes the scene, hides it via SetVisible(0), sets camera clip planes to (0.1f, 10000.0f), attaches camera to scene with flags=3, zeroes m_nParam78/70/74, and copies g_vDefaultSceneOffset. Otherwise logs an abort message via g_pExoBase->m_pDebug->LogError.
 */

#include "je_common.h"

struct CGuiExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CGuiExoString();
    ~CGuiExoString();
};

struct CExoDebug {
    void LogError(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern Vector3 g_vDefaultSceneOffset;

struct CAuroraScene {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetVisible(int bVisible);
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void Initialize();
};

struct CAuroraCamera {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void AttachToScene(CAuroraScene* pScene, int nFlags);
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void SetClipPlanes(float fNear, float fFar);
};

extern "C" {
    CAuroraScene* CreateAuroraScene(const char* sName);
    CAuroraCamera* CreateAuroraCamera(const char* sName);
}

struct CGuiDrawableSub {
    unsigned char m_pad00[0x44];
    CGuiDrawableSub();
};

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;

    CGuiRect() {
        h = 0;
        w = 0;
        y = 0;
        x = 0;
    }
};

struct CGuiDrawable {
    CGuiRect m_rect;
    CGuiDrawableSub m_sub;

    CGuiDrawable() {}
    virtual ~CGuiDrawable();
};

struct CAuroraRenderListener {
    CAuroraRenderListener() {}
    virtual ~CAuroraRenderListener();
};

struct CGuiSceneObjectList {
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;

    CGuiSceneObjectList() : m_pElements(0), m_nCount(0), m_nAllocated(0) {}
    ~CGuiSceneObjectList();
};

struct CSceneVector3 {
    float x;
    float y;
    float z;

    CSceneVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CSceneVector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

class CGuiScene : public CGuiDrawable, public CAuroraRenderListener {
public:
    CAuroraScene* m_pScene;        // +0x5c
    CAuroraCamera* m_pCamera;      // +0x60
    CGuiSceneObjectList m_aItems;  // +0x64..+0x6f
    int m_nParam70;                // +0x70
    int m_nParam74;                // +0x74
    int m_nParam78;                // +0x78
    CGuiExoString m_sSceneName;    // +0x7c..+0x87
    CSceneVector3 m_vOffset;       // +0x88..+0x93

    CGuiScene();
    virtual ~CGuiScene();
};

CGuiScene::CGuiScene() {
    m_pScene = CreateAuroraScene("scene");
    m_pCamera = CreateAuroraCamera("camera");
    if (m_pScene != 0 && m_pCamera != 0) {
        m_pScene->Initialize();
        m_pScene->SetVisible(0);
        m_pCamera->SetClipPlanes(0.1f, 10000.0f);
        m_pCamera->AttachToScene(m_pScene, 3);
        m_nParam78 = 0;
        m_nParam70 = 0;
        m_nParam74 = 0;
        m_vOffset = g_vDefaultSceneOffset;
    } else {
        g_pExoBase->m_pDebug->LogError(
            0xae6,
            ".\\cguidrawable.cpp",
            "CGuiScene::CGuiScene - couldn't create scene or camera.  aborting gui scene construction.");
    }
}
