// Function: je_crt_004ac1b0
// Address:  0x004ac1b0 (1574 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:24:39.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ac1b0
/*
 * Notes:
 * Function: CNWSPlaceable::CreateVisual() (placeable/interactive prop visual instantiation and state-machine setup).
 * 
 * Role & Subsystem:
 * Constructs and binds the 3D Aurora visual model, initial animation state, walkmesh state, area light-state entry, effect controller, world transform, animation event callback, and ambient sound playback for a placeable object when it enters the active scene.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CNWSPlaceable*, __thiscall, 0 stack args):
 *   +0x08 unsigned int m_oidSelf (copied into m_pVisualData->m_oidOwner at +0x0c)
 *   +0x1c CPlaceableTemplate* m_pTemplate (+0xa0 int m_nAppearance; GetSoundSetName() fallback)
 *   +0x40 COrientationHelper m_orientHelper; +0x44 Vector m_vPosition; +0x50 Vector m_vOrientation
 *   +0x68 CSoundObject m_soundObject
 *   +0x234 CVisualObject m_visual (vtable +0x08 AttachToScene, +0x0c GetModel, +0x18 LoadModel, +0x38 SetOrientation)
 *   +0x28c int m_nAnimState; +0x290 CPlaceableWalkmesh* m_pWalkmesh; +0x294 CStateLightArray m_aStateEntries (+0x294 ptr, +0x298 count, 16-byte elements)
 *   +0x3c0 CPlaceableEffect* m_pEffect (0x2c-byte heap allocation)
 *   +0x3cc CAnimGraph* m_pAnimGraph (+0xa0 CAnimStateMachine, +0xc4 int m_nDefaultTransition)
 *   +0x3e0 int m_bIsOpen; +0x3ec int m_bVisualCreated; +0x3f4 void* m_pCallbackHandle
 *   +0x3fc CResRef m_resOverrideModel; +0x40c CResRef m_resModel; +0x42c int m_bHasOpenFlag
 *   +0x480 CExoString m_sSoundSet; +0x48c CExoString m_sSoundTag
 *   +0x4fc CVisualData* m_pVisualData; +0x50c unsigned char m_bNeedsVisualUpdate
 * 
 * Algorithm & Side Effects:
 * 1. Calls InitVisualBase(), fills m_sSoundSet from m_pTemplate->GetSoundSetName() when empty, invokes virtual UpdateVisualProperties() (+0xe4), and writes m_oidSelf into m_pVisualData->m_oidOwner.
 * 2. Resolves the visual model: if m_resOverrideModel is empty, queries 2DA table 9 (with bounds check asserting against ../commoninclude\exobase.h line 0x72b) for column "ModelName" at row m_nAppearance, loads the model via m_visual.LoadModel(sModelName, 0xff), and copies sModelName into m_resModel. Otherwise loads m_resOverrideModel directly and copies it to m_resModel.
 * 3. If model loading and InitModelComponents(&m_resModel) both succeed:
 *    - Steps the CAnimGraph state machine for m_nAnimState: queries timing (with "%sloop" fallback if duration == -1.0f), plays looping animations with flag 0x823 or one-shot animations with flag 0x21 (falling back to "%sloop" with flag 0x20 on failure), updates m_bIsOpen = (m_nAnimState == 2 && m_bHasOpenFlag), and advances via m_nDefaultTransition until anim ID == -1.
 *    - Syncs m_pWalkmesh->SetState(m_nAnimState) if present, registers m_aStateEntries[m_nAnimState] with the current area's light manager (+0x1dc), attaches m_visual to the area scene (+0x1c8), allocates m_pEffect and binds GetVisualTarget(0), sets m_bVisualCreated = 1, updates position/euler orientation, registers PlaceableAnimCallback("*", this, 10.0f, 1), and clears m_bNeedsVisualUpdate.
 * 4. Always triggers m_soundObject.PlaySound(&m_sSoundTag, &m_sSoundSet, GetAnimState(), -1.0f, 1) before unwinding local CExoStrings.
 * 
 * Compiler Codegen Details:
 * - 0x44-byte local frame (0x50 total with C++ EH record) and 7 EH unwind states (0..6): sModelName, sUnused, temporary soundset/column/loop CExoStrings, and operator new for CPlaceableEffect.
 * - Implicit CResRef(const CExoString&) conversion on LoadModel constructs the 16-byte CResRef in-place on ESP, and Aurora inline getters (GetDefaultTransition, GetWorld, GetScene, GetLightManager, GetPositionPtr, GetAnimState) match the exact scratch-register phase throughout.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    int operator==(const char* szText) const;
    const char* CStr() const;
    static void __cdecl Format(CExoString* pOut, const char* szFmt, ...);
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef(const CExoString& sName);
    int operator==(const char* szName) const;
    CResRef operator=(const CResRef& other);
    CResRef operator=(const CExoString& sName);
};

struct CExoDebug {
    void LogAssert(int nLine, const char* szFile, int nFlag);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct C2DA {
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOut);
};

struct CTwoDATableList {
    int m_nReserved;
    int m_nCount;
    int m_nAlloc;
    C2DA** m_ppTables;

    C2DA* Get2DA(int nIndex) {
        if (m_nCount <= nIndex) {
            g_pExoBase->m_pDebug->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_ppTables[nIndex];
    }
};

struct CTwoDAManager {
    CTwoDATableList* m_pTables;
};

extern CTwoDAManager* g_pTwoDAManager;

struct CAuroraModel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual int PlayAnimation(const char* szAnim, float fSpeed, int nFlags, float fDuration, float fBlend, int nParam);
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void GetAnimTiming(const char* szAnim, float* pfStart, float* pfLength);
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
    virtual void* RegisterCallback(void* pfnCallback, const char* szPattern, void* pUserData, float fInterval, int nFlag);
};

struct CVisualObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void AttachToScene(void* pScene);
    virtual CAuroraModel* GetModel(int nPart);
    virtual void VFunc10();
    virtual void VFunc14();
    virtual int LoadModel(CResRef resRef, int nPart);
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void SetOrientation(Vector vOrient);
};

struct CPlaceableTemplate {
    unsigned char m_pad00[0xa0];
    int m_nAppearance;

    CExoString GetSoundSetName();
};

struct CVisualData {
    unsigned char m_pad00[0x0c];
    unsigned int m_oidOwner;
};

struct CAnimStateMachine {
    int m_nCurrentRow;
    int m_nRowCount;

    int FindTransition(int nState, int* pnOutIndex);
    int SetCurrentRow(int nRow);
    int GetAnimId(int nIndex);
    const char* GetAnimName(int nAnimId);
    bool IsLooping(int nAnimId);
};

struct CAnimGraph {
    unsigned char m_pad00[0xa0];
    CAnimStateMachine m_stateMachine;
    unsigned char m_padA8[0x1c];
    int m_nDefaultTransition;
    int GetDefaultTransition() { return m_nDefaultTransition; }
};

struct CPlaceableWalkmesh {
    void SetState(int nState);
};

struct CStateLightEntry {
    unsigned int m_data[4];
};

struct CStateLightArray {
    CStateLightEntry* m_pElements;
    int m_nCount;

    CStateLightEntry* GetPtr(int nIndex) {
        if (nIndex >= 0 && nIndex < m_nCount) return &m_pElements[nIndex];
        return 0;
    }
};

struct CAreaLightManager {
    void RegisterState(CStateLightEntry* pEntry);
};

struct CGameArea {
    unsigned char m_pad00[0x1c8];
    void* m_pScene;
    unsigned char m_pad1CC[0x10];
    CAreaLightManager m_lightManager;
    void* GetScene() { return m_pScene; }
    CAreaLightManager* GetLightManager() { return &m_lightManager; }
};

struct CGameWorld {
    CGameArea* GetCurrentArea();
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CClientExoApp* g_pClientApp;

struct CPlaceableEffect {
    unsigned char m_data[0x2c];

    CPlaceableEffect();
    void SetTarget(void* pTarget);
};

struct COrientationHelper {
    void GetEuler(Vector* pOut);
};

struct CSoundObject {
    void PlaySound(CExoString* psTag, CExoString* psSet, int nState, float fParam, int nFlag);
};

extern void PlaceableAnimCallback();

struct CNWSPlaceable {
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
    virtual void* GetVisualTarget(int nFlag);
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void UpdateVisualProperties();

    unsigned char m_pad04[0x04];
    unsigned int m_oidSelf;                 // +0x08
    unsigned char m_pad0C[0x10];
    CPlaceableTemplate* m_pTemplate;        // +0x1c
    unsigned char m_pad20[0x20];
    COrientationHelper m_orientHelper;      // +0x40 (1 byte + 3 pad)
    unsigned char m_pad41[0x03];
    Vector m_vPosition;                     // +0x44
    Vector m_vOrientation;                  // +0x50
    unsigned char m_pad5C[0x0c];
    CSoundObject m_soundObject;             // +0x68
    unsigned char m_pad69[0x1cb];
    CVisualObject m_visual;                 // +0x234
    unsigned char m_pad238[0x54];
    int m_nAnimState;                       // +0x28c
    CPlaceableWalkmesh* m_pWalkmesh;        // +0x290
    CStateLightArray m_aStateEntries;       // +0x294..+0x29b
    unsigned char m_pad29C[0x124];
    CPlaceableEffect* m_pEffect;            // +0x3c0
    unsigned char m_pad3C4[0x08];
    CAnimGraph* m_pAnimGraph;               // +0x3cc
    unsigned char m_pad3D0[0x10];
    int m_bIsOpen;                          // +0x3e0
    unsigned char m_pad3E4[0x08];
    int m_bVisualCreated;                   // +0x3ec
    unsigned char m_pad3F0[0x04];
    void* m_pCallbackHandle;                // +0x3f4
    unsigned char m_pad3F8[0x04];
    CResRef m_resOverrideModel;             // +0x3fc
    CResRef m_resModel;                     // +0x40c
    unsigned char m_pad41C[0x10];
    int m_bHasOpenFlag;                     // +0x42c
    unsigned char m_pad430[0x50];
    CExoString m_sSoundSet;                 // +0x480
    CExoString m_sSoundTag;                 // +0x48c
    unsigned char m_pad498[0x64];
    CVisualData* m_pVisualData;             // +0x4fc
    unsigned char m_pad500[0x0c];
    unsigned char m_bNeedsVisualUpdate;     // +0x50c

    void InitVisualBase();
    int InitModelComponents(CResRef* pModelRes);
    void UpdatePosition(Vector* pvPos);
    Vector* GetPositionPtr() { return &m_vPosition; }
    CExoString* GetSoundTagPtr() { return &m_sSoundTag; }
    CExoString* GetSoundSetPtr() { return &m_sSoundSet; }
    CSoundObject* GetSoundObject() { return &m_soundObject; }
    int GetAnimState() { return m_nAnimState; }
    void CreateVisual();
};

void CNWSPlaceable::CreateVisual() {
    CExoString sModelName;
    CExoString sUnused;
    int bVisualLoaded;

    InitVisualBase();

    if (m_sSoundSet == "") {
        m_sSoundSet = m_pTemplate->GetSoundSetName();
    }

    UpdateVisualProperties();
    m_pVisualData->m_oidOwner = m_oidSelf;

    int nAppearance = m_pTemplate->m_nAppearance;
    if (m_resOverrideModel == "") {
        int bFound;
        {
            CExoString sColName("ModelName");
            bFound = g_pTwoDAManager->m_pTables->Get2DA(9)->GetCExoStringEntry(nAppearance, sColName, &sModelName);
        }
        if (bFound != 0 && m_visual.LoadModel(sModelName, 0xff)) {
            bVisualLoaded = 1;
        } else {
            bVisualLoaded = 0;
        }
        m_resModel = sModelName;
    } else {
        bVisualLoaded = m_visual.LoadModel(m_resOverrideModel, 0xff);
        m_resModel = m_resOverrideModel;
    }

    if (bVisualLoaded && InitModelComponents(&m_resModel)) {
        if (m_nAnimState >= 0 && m_nAnimState < m_pAnimGraph->m_stateMachine.m_nRowCount) {
            int nTransitionIdx;
            int nStartRow = m_pAnimGraph->m_stateMachine.FindTransition(m_nAnimState, &nTransitionIdx);
            if (nStartRow != -1) {
                m_pAnimGraph->m_stateMachine.SetCurrentRow(nStartRow);
                for (int nAnimId = m_pAnimGraph->m_stateMachine.GetAnimId(nTransitionIdx);
                     nAnimId != -1;
                     nAnimId = m_pAnimGraph->m_stateMachine.GetAnimId(m_pAnimGraph->GetDefaultTransition()),
                     nTransitionIdx = m_pAnimGraph->GetDefaultTransition()) {
                    float fLength;
                    float fStart = 0.0f;
                    m_visual.GetModel(0xff)->GetAnimTiming(m_pAnimGraph->m_stateMachine.GetAnimName(nAnimId), &fStart, &fLength);
                    if (fLength == -1.0f) {
                        {
                            CExoString sLoopName;
                            CExoString::Format(&sLoopName, "%sloop", m_pAnimGraph->m_stateMachine.GetAnimName(nAnimId));
                            m_visual.GetModel(0xff)->GetAnimTiming(sLoopName.CStr(), &fStart, &fLength);
                        }
                        if (fLength == -1.0f) {
                            continue;
                        }
                    }

                    if (m_pAnimGraph->m_stateMachine.IsLooping(nAnimId)) {
                        m_visual.GetModel(0xff)->PlayAnimation(
                            m_pAnimGraph->m_stateMachine.GetAnimName(nAnimId),
                            1.0f, 0x823, fLength, -1.0f, 0);
                    } else {
                        if (m_visual.GetModel(0xff)->PlayAnimation(
                                m_pAnimGraph->m_stateMachine.GetAnimName(nAnimId),
                                1.0f, 0x21, fLength, -1.0f, 0) != 1) {
                            CExoString sFallbackLoop;
                            CExoString::Format(&sFallbackLoop, "%sloop", m_pAnimGraph->m_stateMachine.GetAnimName(m_nAnimState));
                            m_visual.GetModel(0xff)->PlayAnimation(sFallbackLoop.CStr(), 1.0f, 0x20, fLength, -1.0f, 0);
                        }
                    }

                    m_bIsOpen = (m_nAnimState == 2 && m_bHasOpenFlag != 0) ? 1 : 0;
                }
            }
        }

        if (m_pWalkmesh) {
            m_pWalkmesh->SetState(m_nAnimState);
        }

        CStateLightArray& aStates = m_aStateEntries;
        if (aStates.GetPtr(m_nAnimState)) {
            CStateLightEntry* pEntry = aStates.GetPtr(m_nAnimState);
            CGameArea* pArea = g_pClientApp->GetWorld()->GetCurrentArea();
            pArea->GetLightManager()->RegisterState(pEntry);
        }

        m_visual.AttachToScene(g_pClientApp->GetWorld()->GetCurrentArea()->GetScene());
        m_pEffect = new CPlaceableEffect();
        m_pEffect->SetTarget(GetVisualTarget(0));
        m_bVisualCreated = 1;
        UpdatePosition(GetPositionPtr());
        m_orientHelper.GetEuler(&m_vOrientation);
        m_visual.SetOrientation(m_vOrientation);
        m_pCallbackHandle = m_visual.GetModel(0xff)->RegisterCallback((void*)&PlaceableAnimCallback, "*", this, 10.0f, 1);
        m_bNeedsVisualUpdate = 0;
    }

    m_soundObject.PlaySound(&m_sSoundTag, &m_sSoundSet, GetAnimState(), -1.0f, 1);
}
