// Function: je_crt_00529810
// Address:  0x00529810 (325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:23:02.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529810
/*
 * Notes:
 * CGuiScene::~CGuiScene() (VA 0x00529810, 325 bytes) is the non-deleting destructor for the 3D GUI scene widget in the Aurora UI subsystem. CGuiScene uses multiple inheritance: primary base CGuiDrawable (vtable 0x006f7d58, size 0x58, owning a drawable node at +0x14 with destructor 0x0052aab0) and secondary base CBaseArea at offset +0x58 (vtable 0x006ee4cc, empty virtual destructor). On entry, the destructor installs both CGuiScene vtables (0x006f7fbc at +0x00 and 0x006f7fa8 at +0x58) and sets SEH unwind state 3.
 * 
 * First, it iterates through the bounds-checked pointer array m_arrObj at offset +0x64 (m_nNum at +0x64, m_nArraySize at +0x68, m_pElements at +0x6c), calling CExoDebug::Assert(1835, "../commoninclude\\exobase.h", 0) via g_pExoBase (0x0076c588) on out-of-bounds access in operator[], deleting each non-null polymorphic element via virtual slot 0, and resetting m_nNum to 0. Next, it conditionally deletes and zeroes m_pCamera (+0x60) and m_pScene (+0x5c), calls delete[] on the polymorphic light array m_pLights (+0x70) before zeroing it, and calls CGuiScene::ReleaseLayout(&m_sLayoutName) (0x00527bd0) on the layout string at +0x7c.
 * 
 * Finally, reverse-order EH-unwound teardown runs across states 3 down to -1: m_sLayoutName (+0x7c, dtor 0x005a1a50), m_arrObj (+0x64, inlined delete[] on m_pElements), CBaseArea (+0x58, restoring vtable 0x006ee4cc), and CGuiDrawable (+0x00, restoring vtable 0x006f7d58 and invoking 0x0052aab0 on +0x14).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CBaseArea {
public:
    virtual ~CBaseArea() {}
    virtual void OnAreaEventA() = 0;
    virtual void OnAreaEventB() = 0;
    virtual void OnAreaEventC() = 0;
    virtual void OnAreaEventD() = 0;
};

class CGuiDrawableNode {
public:
    uint8_t m_data[0x44];
    ~CGuiDrawableNode();
};

class CGuiDrawable {
public:
    uint8_t m_pad04[0x10];
    CGuiDrawableNode m_node; // 0x14 .. 0x58

    virtual ~CGuiDrawable() {}
    virtual void Draw() {}
};

class CAuroraScene {
public:
    virtual ~CAuroraScene();
};

class CAuroraCamera {
public:
    virtual ~CAuroraCamera();
};

class CGuiSceneObject {
public:
    virtual ~CGuiSceneObject();
};

class CGuiSceneLight {
public:
    virtual ~CGuiSceneLight();
};

class CGuiLayoutName {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;
    ~CGuiLayoutName();
};

template <class T>
class CExoCheckedArray {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElements;

    ~CExoCheckedArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
    void Clear() {
        m_nNum = 0;
    }
    int32_t GetCount() const {
        return m_nNum;
    }
};

class CGuiScene : public CGuiDrawable, public CBaseArea {
public:
    CAuroraScene* m_pScene;                      // 0x5c
    CAuroraCamera* m_pCamera;                    // 0x60
    CExoCheckedArray<CGuiSceneObject*> m_arrObj; // 0x64 (m_nNum=0x64, m_nArraySize=0x68, m_pElements=0x6c)
    CGuiSceneLight* m_pLights;                   // 0x70
    uint8_t m_pad74[0x8];                        // 0x74 .. 0x7c
    CGuiLayoutName m_sLayoutName;                // 0x7c

    void ReleaseLayout(CGuiLayoutName* pName);

    virtual ~CGuiScene();
    virtual void OnAreaEventA() {}
    virtual void OnAreaEventB() {}
    virtual void OnAreaEventC() {}
    virtual void OnAreaEventD() {}
};

CGuiScene::~CGuiScene() {
    CExoCheckedArray<CGuiSceneObject*>* pArr = &m_arrObj;
    for (int32_t i = 0; i < pArr->GetCount(); ++i) {
        if ((*pArr)[i]) {
            delete (*pArr)[i];
        }
    }
    pArr->m_nNum = 0;

    if (m_pCamera) {
        delete m_pCamera;
        m_pCamera = 0;
    }
    if (m_pScene) {
        delete m_pScene;
        m_pScene = 0;
    }

    delete[] m_pLights;
    m_pLights = 0;

    ReleaseLayout(&m_sLayoutName);
}
