// Function: je_anim_004531a0
// Address:  0x004531a0 (584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:14:35.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004531a0
/*
 * Notes:
 * Loads and registers a cutscene stunt model prop from a `CResRef` into `CCutsceneStuntModel` (originally `.\ccutscenestuntmodel.cpp`, lines 453 and 474; `Animation_Skeleton.cpp`).
 * 
 * Signature & Key Structures:
 * - `__thiscall int CCutsceneStuntModel::LoadProp(const CResRef& resRef, const CAuroraString& sPropName)` (`ret 0x8`), returning `1` on success or `0` on failure/duplicate.
 * - `CClientExoApp` (`0x0076c924`) -> `m_pInternal` (`+0xA0`) -> `m_nActiveStuntCount` (`+0x1EC`, unsigned); `GetCurrentScene()` (`0x004246d0`) -> `m_pRenderScene` (`+0x1C8`).
 * - `CStuntProp` (0x44 B): `m_pModel` (`CStuntModel*`, 0x58 B) at `+0x04`, 12-byte `CAuroraString m_sName` at `+0x18`, `m_bLoaded` at `+0x3C`.
 * - `CCutsceneStuntModel`: `CExoArrayList<CStuntProp*> m_aProps` at `+0x00`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `m_nActiveStuntCount <= 0` or if `FindProp(sPropName)` (`0x004527c0`) already finds a prop with that name.
 * 2. Validates `resRef.IsValid()` (`0x00654ed0`). If invalid, formats `"Invalid ResRef for stunt model prop: %s"` into a local 12-byte `CAuroraString`, re-checks `IsValid()` (assert guard), logs via `g_pExoBase->m_pDebugLog->LogError(0x1da, ...)`, and returns `0`.
 * 3. Allocates `CStuntProp` (`0x44` B) and `CStuntModel` (`0x58` B) under SEH states 0 and 1, assigns `m_sName`, and calls `m_pModel->LoadModel(resRef, 0xff)` (vtable `+0x18`, by-value 16-byte `CResRef`).
 * 4. On load failure, formats `"Failed to load model for stunt model prop ResRef"`, logs at line `0x1c5`, deletes `pProp`, and returns `0`. On success, enables rendering on `GetRenderNode(0xff)` (vtable `+0x0C` -> `+0x1B4`), adds the model to the current render scene (vtable `+0x08`), sets `m_bLoaded = 1`, appends `pProp` via `m_aProps.Add(pProp)` (`0x004064a0`), and returns `1`.
 * 
 * Codegen Notes:
 * Defining `CExoArrayList::Add` in the same TU lets MSVC 7.1 `/O2` keep `pProp` in `ESI` across the virtual calls while spilling `this` to `[esp+0x10]` (`sub esp, 0x1c`), and local `pInternal`/`pExisting`/`pNode` align the scratch register phase to 100%.
 */

#include <stddef.h>

struct CResRef {
    char m_resRef[16];
    int IsValid() const;
    const char* GetResRefStr() const;
};

class CAuroraString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CAuroraString();
    ~CAuroraString();
    CAuroraString& operator=(const CAuroraString& other);
    const char* CStr() const;
};

extern void FormatAuroraString(CAuroraString* pOut, const char* sFmt, ...);

class CDebugLogger {
public:
    void LogError(int nLine, const char* sFile, const char* sMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugLogger* m_pDebugLog;
};

extern CExoBase* g_pExoBase;

struct CClientScene {
    unsigned char m_pad00[0x1c8];
    void* m_pRenderScene;
};

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nActiveStuntCount;

    CClientScene* GetCurrentScene();
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
};

extern CClientExoApp* g_pClientExoApp;

class CRenderNode {
public:
    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108();
    virtual void EnableRendering();
};

class CStuntModel {
public:
    CStuntModel();
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void AddToScene(void* pRenderScene);
    virtual CRenderNode* GetRenderNode(int nFlags);
    virtual void VFunc04();
    virtual void VFunc05();
    virtual int LoadModel(CResRef resRef, int nFlags);

    unsigned char m_pad04[0x54];
};

class CStuntProp {
public:
    CStuntProp();
    ~CStuntProp();

    unsigned int m_nFlags;
    CStuntModel* m_pModel;
    unsigned char m_pad08[0x10];
    CAuroraString m_sName;
    unsigned char m_pad24[0x18];
    int m_bLoaded;
    unsigned int m_nReserved;
};

template <class T>
class CExoArrayList {
public:
    int num;
    int array_size;
    T* element;

    void Allocate(int nSize);
    void Add(const T& t) {
        if (num > array_size) {
            g_pExoBase->m_pDebugLog->LogError(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 16);
        }
        element[num++] = t;
    }
};

class CCutsceneStuntModel {
public:
    CExoArrayList<CStuntProp*> m_aProps;
    CStuntProp* FindProp(const CAuroraString& sPropName);

    int LoadProp(const CResRef& resRef, const CAuroraString& sPropName);
};

int CCutsceneStuntModel::LoadProp(const CResRef& resRef, const CAuroraString& sPropName) {
    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    if (pInternal->m_nActiveStuntCount <= 0) {
        return 0;
    }

    CStuntProp* pExisting = FindProp(sPropName);
    if (pExisting != 0) {
        return 0;
    }
    int bResult = 0;
    {
        if (resRef.IsValid()) {
            CStuntProp* pProp = new CStuntProp();
            pProp->m_sName = sPropName;
            pProp->m_pModel = new CStuntModel();
            if (!pProp->m_pModel->LoadModel(resRef, 0xff)) {
                CAuroraString sErr;
                FormatAuroraString(&sErr, "Failed to load model for stunt model prop ResRef", resRef.GetResRefStr());
                CDebugLogger* pLog = g_pExoBase->m_pDebugLog;
                pLog->LogError(0x1c5, ".\\ccutscenestuntmodel.cpp", sErr.CStr());
                delete pProp;
                return 0;
            }
            CRenderNode* pNode = pProp->m_pModel->GetRenderNode(0xff);
            pNode->EnableRendering();
            CClientScene* pScene = g_pClientExoApp->m_pInternal->GetCurrentScene();
            pProp->m_pModel->AddToScene(pScene->m_pRenderScene);
            pProp->m_bLoaded = 1;
            m_aProps.Add(pProp);
            bResult = 1;
        } else {
            CAuroraString sErr;
            FormatAuroraString(&sErr, "Invalid ResRef for stunt model prop: %s", resRef.GetResRefStr());
            if (!resRef.IsValid()) {
                CDebugLogger* pLog = g_pExoBase->m_pDebugLog;
                pLog->LogError(0x1da, ".\\ccutscenestuntmodel.cpp", sErr.CStr());
            }
        }
    }
    return bResult;
}
