// Function: je_game_004f20d0
// Address:  0x004f20d0 (1965 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:31:15.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f20d0
/*
 * Notes:
 * CPlayerCreature::EnterArea(const CExoString& sWaypointTag) (.\cplayercreature.cpp, BioWare_GameLogic.cpp, 1,965 B, 541 instructions) initializes and binds the player creature when entering or activating an area.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CPlayerCreature*`, inherits `CGameObject`): `m_oid` at +0x08 (`CObjectID` bitfield with area ID mask `0x07f80000`, shift `19`), `m_pStaticResObj` at +0x1c (`m_nAppearanceType` at +0xe8), `m_nCurrentRoom` at +0x38, `m_vPosition44` at +0x44, `m_vOrientation50` at +0x50, walkmesh extent at +0x400, self-reference `m_pSelfRef` at +0x448, override `m_nAppearanceType` at +0x4cc, state fields at +0xa08/+0xa0c, combat style table `m_aStyles` at +0xa34 (`sizeof(CStyleSlot) = 0x8c`, `m_aSubFlags[0x54]` + `m_nSubIndex` at +0x54), `m_nActiveStyle` at +0x1144 (`0xff` = none), six style-state dwords at +0x1158..+0x116c, `m_pActionHandler` at +0x117c (`sizeof(CPlayerActionHandler) = 0x60`), and `m_nField1180` at +0x1180.
 * - `sWaypointTag` (`const CExoString&`): optional waypoint tag used to warp the player to an entry waypoint within the active area.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches the active `CArea*` via `g_pAppManager->GetServer()->GetActiveArea()`. If its `m_oid` differs from `this->GetArea()->m_oid`, copies the area ID bitfield into `this->m_oid` (zeroing invalid IDs first) and stores `m_pSelfRef = this`.
 * 2. Loads either `jdk_players.2da` (when `g_bUseJdkPlayers != 0`) or `players.2da` (`sizeof(C2DA) = 0x84`), reads column `"Model"` for `GetAppearanceType()`, unloads and deletes the `C2DA`, and if non-empty registers `HD0:\Data\<Model>` via `g_pExoResMan->AddKeyTable(..., 0, 0, 1)`.
 * 3. Resets `m_nFieldA08 = -1` and `m_nFieldA0C = 0`. If `sWaypointTag` is non-empty, looks up the waypoint by tag in the active area and applies its position (`+0x64`) and orientation (`+0x70`).
 * 4. Calls `UpdateVisuals()`, selects start position from `g_vOverrideStartPos` (when `g_bOverrideStartPos == 1`) or `GetPosition()`, constructs a `CWalkmeshQuery` (0x6c bytes, `m_nQueryType = 3`), runs `pArea->ComputeSafeLocation(..., 1000.0f, ...)`, and snaps position if safe. Warns if `GetAnimBase() == NULL`.
 * 5. Attaches the server camera (`m_pCamera` at +0x124) to `pArea->m_pScene` (mode 3), activates it on `g_pAppManager`, and refreshes HUD panel `0x27` if present.
 * 6. Lazily allocates `m_pActionHandler`, enables flags `+0x0d` and `+0x0e`, and sets state `0x106e` when `m_nField1EC == 0`.
 * 7. Computes `m_nCurrentRoom` when `pArea->m_nRoomCount > 0` and room visibility is enabled for `pArea->GetLayout()` (camera position first, falling back to player position), updates scene and area active room objects (`sizeof(CRoom) = 0x1b4`), or sets active room `-1`.
 * 8. Resets audio environment via `g_pSoundManager->SetEnvironment(m_nDefaultEnv, 0, 0)`, clears `+0x1158..+0x116c`, reactivates `m_nActiveStyle` if valid and flagged, calls `RefreshStyleEffects()`, reads `"DefaultSoundSet"` from rules 2DA table #3 (`CExoArrayList::operator[]` with bounds assert), and applies it via `SoundSource_SetSoundSet`.
 * 
 * Compiler Codegen Notes:
 * - 10-state MSVC 7.1 C++ EH frame (`sub esp, 0xb4`, no `/GS` cookie because `CWalkmeshQuery` uses 32-bit word fields rather than a byte array).
 * - Implicit `CResRef` and `CExoString` conversions construct `"jdk_players"`/`"players"` in-place on the call stack and `"Model"`/`"DefaultSoundSet"` temporaries before right-to-left argument evaluation.
 * - Inline `CObjectID` copy constructor emits the `this != &rhs` self-copy guard on `ActivateStyle`, and inline `CArea::GetRoom()`, `CAppManager::GetServer()`, and `CPlayerCreature::GetActionHandler()` reproduce the exact register allocation across all 541 instructions.
 */

struct CExoDebug {
    void* m_pVtable;
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
    void Warn(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoDebug* m_pDebug; // +0x08
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString operator+(const CExoString& rhs) const;

    inline bool IsEmpty() const {
        return m_sString == 0 || m_sString[0] == 0;
    }
};

struct CResRef {
    int32_t m_nData[4];
    CResRef(const char* szName);
    char* GetResRefStr() const;
};

struct CVector {
    float x;
    float y;
    float z;

    inline CVector() {}
    inline CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern uint32_t g_nAreaIdMask;
extern uint32_t g_nAreaIdShift;
extern uint32_t g_nInvalidObjectId;

struct CObjectID {
    uint32_t m_nId;

    inline CObjectID() {}
    inline CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }

    inline uint32_t GetAreaId() const {
        return (g_nAreaIdMask & m_nId) >> g_nAreaIdShift;
    }

    inline void SetAreaId(uint32_t nAreaId) {
        if (m_nId == g_nInvalidObjectId) {
            m_nId = 0;
        }
        m_nId &= ~g_nAreaIdMask;
        m_nId = m_nId | ((nAreaId << g_nAreaIdShift) & g_nAreaIdMask);
    }
};

struct C2DA {
    uint32_t m_data[0x20]; // +0x04..+0x83 (total 0x84 with vtable)

    C2DA(CResRef rName, int32_t bUseCache);
    virtual ~C2DA();
    void Load2DArray();
    void Unload2DArray();
    void GetCExoStringEntry(int32_t nRow, const CExoString& sColumn, CExoString* pOut);
};

struct CExoResMan {
    void AddKeyTable(const CExoString& sPath, int32_t nArg2, int32_t nArg3, int32_t nArg4);
};

extern CExoBase* g_pExoBase;
extern CExoResMan* g_pExoResMan;

template <typename T>
struct CExoArrayList {
    uint32_t m_nField00;
    int32_t m_nCount; // +0x04
    uint32_t m_nField08;
    T* m_pData;       // +0x0c

    inline T operator[](int32_t nIndex) {
        if (nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CRules2DATable {
    CExoArrayList<C2DA*>* m_p2daList; // +0x00
};

struct CSoundManager {
    unsigned char m_pad00[0x2f0];
    uint16_t m_nDefaultEnv; // +0x2f0

    void SetEnvironment(uint16_t nEnv, int32_t nArg2, int32_t nArg3);
};

struct CSoundObject {
    void SetSoundSet(const CExoString* pSoundSet);
};

struct CPositionComponent {
    uint32_t m_nField00;
    CVector m_vPosition; // +0x04

    void SetPosition(const CVector& vPos);
};

struct CWalkmeshQuery {
    uint32_t m_pad00[0x18];
    int32_t m_nQueryType; // +0x60
    uint32_t m_pad64[2];  // total 0x6c

    CWalkmeshQuery();
};

struct CCamera {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void AttachToScene(void* pScene, int32_t nMode); // +0x1c
    virtual void V20();
    virtual void V24();
    virtual CVector GetPosition();                           // +0x28
};

struct CAreaScene {
    virtual void V00();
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
    virtual void SetActiveRoom(int32_t nRoom);        // +0x78
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual int32_t HasRoomVisibility(const char* szLayout); // +0x90
};

struct CAreaStaticRes {
    unsigned char m_pad00[0x118];
    CResRef m_rLayout; // +0x118
};

struct CRoom {
    unsigned char m_data[0x1b4];
};

extern int32_t g_bOverrideLayout;
extern CResRef g_rOverrideLayout;

struct CArea {
    void* m_pVtable;
    uint32_t m_pad04;
    CObjectID m_oid;                  // +0x08
    uint32_t m_pad0c[4];
    CAreaStaticRes* m_pStaticResObj;  // +0x1c
    unsigned char m_pad20[0x1a4];
    CRoom* m_pRooms;                  // +0x1c4
    CAreaScene* m_pScene;             // +0x1c8
    unsigned char m_pad1cc[0x40];
    int32_t m_nRoomCount;             // +0x20c

    inline const CResRef& GetLayout() {
        if (g_bOverrideLayout != 0) {
            return g_rOverrideLayout;
        }
        if (m_pStaticResObj == 0) {
            g_pExoBase->m_pDebug->Assert(0x138, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetLayout() Static CResObject NULL");
        }
        return m_pStaticResObj->m_rLayout;
    }

    int32_t ComputeSafeLocation(CVector vStart, float fRadius, void* pExtent, int32_t nArg4, CVector* pOutPos, CWalkmeshQuery* pQuery, int32_t bArg7, int32_t bArg8, int32_t bArg9);
    inline CRoom* GetRoom(int32_t nRoom) {
        if (nRoom >= 0 && nRoom < m_nRoomCount) {
            return &m_pRooms[nRoom];
        }
        return 0;
    }

    int32_t FindRoom(const CVector& vPos);
    void SetActiveRoomObject(int32_t nSlot, CRoom* pRoom, int32_t bForce);
};

struct CWaypoint {
    unsigned char m_pad00[0x64];
    CVector m_vPosition;    // +0x64
    CVector m_vOrientation; // +0x70
};

struct CGameObject;

struct CServerExoApp {
    unsigned char m_pad00[0x124];
    CCamera* m_pCamera;        // +0x124
    unsigned char m_pad128[0xc4];
    uint32_t m_nField1EC;      // +0x1ec

    CArea* GetActiveArea();
    uint32_t FindObjectByTag(const CExoString& sTag, int32_t nNth, int32_t nType);
    CGameObject* GetGameObject(uint32_t* pOid);
};

struct CGuiPanel {
    void RefreshPlayerPanel();
};

struct CGuiManager {
    CGuiPanel* GetPanel(int32_t nPanelId);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServer;   // +0xa0
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager; // +0xb4

    inline CServerExoApp* GetServer() { return m_pServer; }
    void SetActiveCamera(CCamera* pCamera);
};

struct CPlayerCreature;

struct CPlayerActionHandler {
    unsigned char m_pad00[0x0d];
    uint8_t m_bFlag0D; // +0x0d
    uint8_t m_bFlag0E; // +0x0e
    unsigned char m_pad0f[0x51]; // total 0x60

    CPlayerActionHandler(CPlayerCreature* pPlayer);
    void SetActionState(int32_t nState, int32_t nArg2);
};

struct CCreatureStaticRes {
    unsigned char m_pad00[0xe8];
    int32_t m_nAppearanceType; // +0xe8
};

struct CStyleSlot {
    uint8_t m_aSubFlags[0x54]; // +0x00..+0x53
    uint8_t m_nSubIndex;       // +0x54
    uint8_t m_pad55[0x37];     // total 0x8c
};

struct CGameObject {
    virtual void V00();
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
    virtual CWaypoint* AsWaypoint();                           // +0x30
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void SetPosition(const CVector& vPos, int32_t bFlag); // +0x58
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual CPositionComponent* GetPositionComponent();        // +0x74
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual CSoundObject* GetSoundObject();                    // +0x88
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
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void* GetAnimBase();                               // +0xcc

    uint32_t m_pad04;
    CObjectID m_oid;                      // +0x08
    uint32_t m_pad0c[4];
    CCreatureStaticRes* m_pStaticResObj;  // +0x1c
    unsigned char m_pad20[0x18];
    int32_t m_nCurrentRoom;               // +0x38
    uint32_t m_pad3c[2];
    CVector m_vPosition44;                // +0x44
    CVector m_vOrientation50;             // +0x50

    CArea* GetArea();

    inline const CVector& GetPosition() {
        if (GetPositionComponent() == 0) {
            g_pExoBase->m_pDebug->Assert(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionComponent()->m_vPosition;
    }

    inline void SoundSource_SetSoundSet(const CExoString& sSoundSet) {
        if (GetSoundObject() == 0) {
            g_pExoBase->m_pDebug->Assert(0x12b, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundSource_SetSoundSet() Object does not have soundobject data");
        }
        GetSoundObject()->SetSoundSet(&sSoundSet);
    }
};

struct CPlayerCreature : public CGameObject {
    unsigned char m_pad5c[0x3a4];
    uint32_t m_field400;                     // +0x400
    unsigned char m_pad404[0x44];
    CPlayerCreature* m_pSelfRef;             // +0x448
    unsigned char m_pad44c[0x80];
    int32_t m_nAppearanceType;               // +0x4cc
    unsigned char m_pad4d0[0x538];
    int32_t m_nFieldA08;                     // +0xa08
    int32_t m_nFieldA0C;                     // +0xa0c
    unsigned char m_padA10[0x24];
    CStyleSlot m_aStyles[12];                // +0xa34 (12 * 0x8c = 0x690 -> +0x10c4)
    unsigned char m_padStyle[0x80];          // +0x10c4..+0x1143
    uint8_t m_nActiveStyle;                  // +0x1144
    unsigned char m_pad1145[0x13];
    uint32_t m_nField1158;                   // +0x1158
    uint32_t m_nField115C;                   // +0x115c
    uint32_t m_nField1160;                   // +0x1160
    uint32_t m_nField1164;                   // +0x1164
    uint32_t m_nField1168;                   // +0x1168
    uint32_t m_nField116C;                   // +0x116c
    unsigned char m_pad1170[0x0c];
    CPlayerActionHandler* m_pActionHandler;  // +0x117c
    int32_t m_nField1180;                    // +0x1180

    inline int32_t GetAppearanceType() {
        if (m_nAppearanceType >= 0) {
            return m_nAppearanceType;
        }
        if (m_pStaticResObj == 0) {
            g_pExoBase->m_pDebug->Assert(0x40d, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetAppearanceType() Static CResObject NULL");
        }
        return m_pStaticResObj->m_nAppearanceType;
    }

    inline CPlayerActionHandler* GetActionHandler() { return m_pActionHandler; }
    void SetOrientation(const CVector& vOrient);
    void UpdateVisuals();
    void ActivateStyle(uint32_t nStyle, uint32_t nSubStyle, CVector* pPos, CVector* pOrient, int32_t bArg5, CObjectID oidTarget, int32_t bArg7, int32_t bArg8);
    void RefreshStyleEffects();

    void EnterArea(const CExoString& sWaypointTag);
};

extern CAppManager* g_pAppManager;
extern int32_t g_bUseJdkPlayers;
extern int32_t g_bOverrideStartPos;
extern CVector g_vOverrideStartPos;
extern CRules2DATable* g_pRules2DATable;
extern CSoundManager* g_pSoundManager;

void CPlayerCreature::EnterArea(const CExoString& sWaypointTag) {
    CVector vSafePos(0.0f, 0.0f, 0.0f);
    CArea* pArea = g_pAppManager->GetServer()->GetActiveArea();
    CArea* pCurArea = GetArea();
    if (pArea->m_oid.m_nId != pCurArea->m_oid.m_nId) {
        m_oid.SetAreaId(pArea->m_oid.GetAreaId());
    }

    m_pSelfRef = this;

    CExoString sModel;
    C2DA* pPlayers2DA;
    if (g_bUseJdkPlayers != 0) {
        pPlayers2DA = new C2DA("jdk_players", 0);
    } else {
        pPlayers2DA = new C2DA("players", 0);
    }
    pPlayers2DA->Load2DArray();
    pPlayers2DA->GetCExoStringEntry(GetAppearanceType(), "Model", &sModel);
    pPlayers2DA->Unload2DArray();
    delete pPlayers2DA;

    if (!sModel.IsEmpty()) {
        CExoString sDataPath = CExoString("HD0:\\Data\\") + sModel;
        g_pExoResMan->AddKeyTable(sDataPath, 0, 0, 1);
    }

    m_nFieldA08 = -1;
    m_nFieldA0C = 0;

    if (!sWaypointTag.IsEmpty()) {
        uint32_t oidWaypoint = g_pAppManager->GetServer()->FindObjectByTag(sWaypointTag, 0, 0);
        CGameObject* pObj = g_pAppManager->GetServer()->GetGameObject(&oidWaypoint);
        if (pObj != 0 && pObj->GetArea() == pArea) {
            CWaypoint* pWp = pObj->AsWaypoint();
            if (pWp != 0) {
                GetPositionComponent()->SetPosition(pWp->m_vPosition);
                SetOrientation(pWp->m_vOrientation);
            }
        }
    }

    UpdateVisuals();

    CVector vStartPos;
    if (g_bOverrideStartPos == 1) {
        vStartPos = g_vOverrideStartPos;
    } else {
        vStartPos = GetPosition();
    }

    CWalkmeshQuery query;
    query.m_nQueryType = 3;
    if (pArea->ComputeSafeLocation(vStartPos, 1000.0f, &m_field400, 0, &vSafePos, &query, 1, 1, 1) == 1) {
        SetPosition(vSafePos, 1);
    }

    if (GetAnimBase() == 0) {
        g_pExoBase->m_pDebug->Warn(0x49f, ".\\cplayercreature.cpp", "CArea::ActivateArea(): No AnimBase for PLAYER! Crashy crashy!");
    }

    CCamera* pCamera = g_pAppManager->GetServer()->m_pCamera;
    pCamera->AttachToScene(pArea->m_pScene, 3);
    g_pAppManager->SetActiveCamera(pCamera);

    CAppManager* pApp = g_pAppManager;
    CGuiPanel* pPanel = pApp->m_pGuiManager->GetPanel(0x27);
    if (pPanel != 0) {
        pPanel->RefreshPlayerPanel();
    }

    if (m_pActionHandler == 0) {
        m_pActionHandler = new CPlayerActionHandler(this);
    }
    GetActionHandler()->m_bFlag0D = 1;
    GetActionHandler()->m_bFlag0E = 1;

    if (g_pAppManager->GetServer()->m_nField1EC <= 0) {
        m_nField1180 = 1;
        m_pActionHandler->SetActionState(0x106e, 0);
    }

    m_nCurrentRoom = -1;
    bool bInRoom = false;
    if (pArea->m_nRoomCount > 0) {
        CAreaScene* pScene = pArea->m_pScene;
        if (pScene->HasRoomVisibility(pArea->GetLayout().GetResRefStr())) {
            m_nCurrentRoom = pArea->FindRoom(pCamera->GetPosition());
            if (m_nCurrentRoom < 0) {
                m_nCurrentRoom = pArea->FindRoom(m_vPosition44);
            }
            if (m_nCurrentRoom < 0) {
                g_pExoBase->m_pDebug->Assert(0x4c3, ".\\cplayercreature.cpp", "Neither player nor camera is in a room.");
            }
            pArea->m_pScene->SetActiveRoom(m_nCurrentRoom);
            pArea->SetActiveRoomObject(0, pArea->GetRoom(m_nCurrentRoom), 1);
            bInRoom = true;
        }
    }
    if (!bInRoom) {
        pArea->m_pScene->SetActiveRoom(-1);
    }

    g_pSoundManager->SetEnvironment(g_pSoundManager->m_nDefaultEnv, 0, 0);

    m_nField1158 = 0;
    m_nField115C = 0;
    m_nField1160 = 0;
    m_nField1164 = 0;
    m_nField1168 = 0;
    m_nField116C = 0;

    if (m_nActiveStyle != 0xff && m_aStyles[m_nActiveStyle].m_aSubFlags[m_aStyles[m_nActiveStyle].m_nSubIndex] != 0) {
        CVector vCurPos = m_vPosition44;
        CVector vCurOrient = m_vOrientation50;
        ActivateStyle(m_nActiveStyle, m_aStyles[m_nActiveStyle].m_nSubIndex, &vCurPos, &vCurOrient, 1, m_oid, 1, 1);
    }

    RefreshStyleEffects();

    CExoString sSoundSet;
    (*g_pRules2DATable->m_p2daList)[3]->GetCExoStringEntry(GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
    SoundSource_SetSoundSet(sSoundSet);
}
