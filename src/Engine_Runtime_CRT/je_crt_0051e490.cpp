// Function: je_crt_0051e490
// Address:  0x0051e490 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:05:16.489Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e490
/*
 * Notes:
 * Implements CGuiPanel::~CGuiPanel() in Engine_Runtime_CRT.cpp, the base virtual destructor for Aurora GUI panels derived from CGuiObject.
 * 
 * Class Layout & Key Offsets:
 * - Base class CGuiObject (+0x0..+0x27) defines a virtual destructor and a 12-byte CExoString m_sName at +0x1c.
 * - CGuiPanel (+0x28..+0xd3) holds CGuiManager* m_pGuiManager (+0x28), an owned buffer (+0x38), CGuiScene* m_pScene (+0x3c), unsigned int m_nFlags (+0x48), CGuiControl* m_pBackground (+0x60), a CExoArrayList (+0x70), CGuiFadeController m_fadeController (+0x80), CGuiControl* m_pHighlight (+0xc4), and CGuiScriptData* m_pScriptData (+0xcc).
 * 
 * Algorithm & Side Effects:
 * - Restores the CGuiPanel vftable and enters EH state 3.
 * - Deletes and clears m_pBackground. If m_nFlags & 1 is set, calls m_pScene->Cleanup() (vtable +0x18), deletes m_pScene, clears bit 0 of m_nFlags, sets m_pScene to null, and invokes OnSceneDestroyed().
 * - Deletes and clears any remaining m_pScene, clears g_pActiveGuiPanel if m_pGuiManager is non-null and g_pActiveGuiPanel == this, and removes this panel from m_pGuiManager when FindPanel(this) != -1.
 * - Conditionally deletes and nulls m_pHighlight (virtual dtor) and m_pScriptData (non-virtual dtor + operator delete).
 * - Unwinds m_fadeController (state 2), m_aControls (state 1), m_layoutBuffer (state 0), and inlines ~CGuiObject() (state -1, restoring base vftable and calling ~CExoString on m_sName).
 * 
 * Codegen Notes:
 * - Exact 102/102 instruction match with 0 stack delta, including MSVC 7.1's shrink-wrapped push/pop edi around m_pScriptData deletion.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    ~CExoString();
};

struct CGuiOwnedBuffer {
    void* m_pData;

    ~CGuiOwnedBuffer() {
        if (m_pData != 0) {
            delete[] (unsigned char*)m_pData;
        }
    }
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CGuiFadeController {
public:
    unsigned char m_data[0x44];

    ~CGuiFadeController();
};

class CGuiScene {
public:
    virtual ~CGuiScene();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Cleanup();
};

class CGuiControl {
public:
    virtual ~CGuiControl();
};

class CGuiScriptData {
public:
    ~CGuiScriptData();
};

class CGuiPanel;

class CGuiManager {
public:
    int FindPanel(CGuiPanel* pPanel);
    void RemovePanel(CGuiPanel* pPanel);
};

extern CGuiPanel* g_pActiveGuiPanel;

class CGuiObject {
public:
    unsigned char m_pad04[0x18];
    CExoString m_sName; // 0x1c

    virtual ~CGuiObject() {}
};

class CGuiPanel : public CGuiObject {
public:
    CGuiManager* m_pGuiManager;         // 0x28
    unsigned char m_pad2c[0x0c];        // 0x2c
    CGuiOwnedBuffer m_layoutBuffer;     // 0x38
    CGuiScene* m_pScene;                // 0x3c
    unsigned char m_pad40[0x08];        // 0x40
    unsigned int m_nFlags;              // 0x48
    unsigned char m_pad4c[0x14];        // 0x4c
    CGuiControl* m_pBackground;         // 0x60
    unsigned char m_pad64[0x0c];        // 0x64
    CExoArrayList<int> m_aControls;     // 0x70
    unsigned char m_pad7c[0x04];        // 0x7c
    CGuiFadeController m_fadeController;// 0x80
    CGuiControl* m_pHighlight;          // 0xc4
    unsigned char m_padc8[0x04];        // 0xc8
    CGuiScriptData* m_pScriptData;      // 0xcc
    unsigned char m_padd0[0x04];        // 0xd0

    virtual ~CGuiPanel();
    void OnSceneDestroyed();
};

CGuiPanel::~CGuiPanel() {
    delete m_pBackground;
    m_pBackground = 0;

    if (m_nFlags & 1) {
        m_pScene->Cleanup();
        delete m_pScene;
        m_nFlags &= ~1;
        m_pScene = 0;
        OnSceneDestroyed();
    }

    delete m_pScene;
    m_pScene = 0;

    if (m_pGuiManager != 0 && g_pActiveGuiPanel == this) {
        g_pActiveGuiPanel = 0;
    }

    if (m_pGuiManager != 0 && m_pGuiManager->FindPanel(this) != -1) {
        m_pGuiManager->RemovePanel(this);
    }

    if (m_pHighlight != 0) {
        delete m_pHighlight;
        m_pHighlight = 0;
    }

    if (m_pScriptData != 0) {
        delete m_pScriptData;
        m_pScriptData = 0;
    }
}
