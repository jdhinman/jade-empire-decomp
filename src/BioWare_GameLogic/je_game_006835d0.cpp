// Function: je_game_006835d0
// Address:  0x006835d0 (2117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:11:12.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006835d0
/*
 * Notes:
 * CMiniGame::LoadLayoutInfo (from cminigame.cpp, line 802 / 0x322) initializes all rooms, models, visibility data, and collision walkmeshes for an active minigame area layout (typically the flyer shoot-'em-up sequences).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CMiniGame*`): holds a fixed array of room names `CExoString m_aRoomNames[65]` at `+0x01C`, the heap-allocated room array `CMiniGameRoom* m_pRooms` at `+0x32C`, and `int m_nNumRooms` at `+0x330`.
 * - `pAreaResRef` (`CResRef*`): 16-byte area resource reference used to load both the `.lyt` layout file and the `.vis` (resource type `0xBCF`) visibility file.
 * - `pLayout` (`CLayoutFile*`): parsed layout descriptor providing room count, per-room `CResRef`, and world `Vector3` positions.
 * - `CMiniGameRoom` (`0x1B4` = 436 bytes): stores `Vector3 m_vPosition` (`+0x04`), `CResRef m_resRef` (`+0x20`), `CAuroraModel* m_pModel` (`+0x30`), `CCollisionMesh* m_pCollisionMesh` (`+0x34`), and `CAuroraModel* m_pLinkedModel` (`+0x44`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the `.lyt` file via `pLayout->LoadLayout(&sAreaName)` and attempts to load/parse the `.vis` resource (`0xBCF`), setting `bLoadedVis = false` on failure.
 * 2. Reads `m_nNumRooms = pLayout->GetRoomCount()`; if zero, returns `0` immediately after unwinding locals.
 * 3. Allocates `new CMiniGameRoom[m_nNumRooms]` and iterates over every room: records `m_aRoomNames[i]`, mounts `"HD0:\\Data\\" + sRoomName + "-a"` as a RIM archive via `g_pResourceManager` for rooms not ending in `"_"` (logging a warning to `cminigame.cpp:802` if missing), sets ResRef/position, initializes the room and collision mesh, loads the room model into `g_pWorldScene`, and applies visibility data if loaded.
 * 4. Advances load-screen progress bar `0x41` and renders progress, then links every room's collision mesh to its matching `"_"`-suffixed room model (self-linked for `"_"` rooms, or matched by substring `sName2.Find(sName1) >= 0`).
 * 5. Allocates each room collision mesh's face array (`AllocateFaceArray(GetFaceCount())`) and calls `CCollisionMesh::CreateNewMaterialIDs()`, binds `m_pRooms[0]` to the minigame, updates the progress bar again, runs `PostLoadRoom()` on all rooms, and returns `1`.
 * 
 * Edge Cases & Codegen Notes:
 * - A 600-byte `CVisTempState` stack buffer activates the `/GS` security cookie at `ebp-0x10`, alongside 20 MSVC 7.1 `/EHsc` unwind states covering `sAreaName`, `visState`, `visFile`, `new[]`, `sRoomName`, string temporaries, `sWarn`, `sName1`, and `sName2`.
 * - Reusing a single `int i` across all four loops, calling `CompareNoCase("_")` implicitly while constructing `CExoString("-a")` explicitly, using `CErrorSystem::GetLogger()`, and passing `m_pRooms[i].m_pCollisionMesh->GetFaceCount()` into a local `pMesh->AllocateFaceArray(...)` reproduce exact MSVC 7.1 `/O2 /G7` CSE and register allocation across all 512 instructions.
 */

struct Vector3 {
    float x, y, z;
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    CExoString(const CExoString& other);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString Right(int nCount) const;
    int CompareNoCase(const CExoString& other) const;
    int operator==(const char* pText) const;
    int operator!=(const char* pText) const;
    CExoString operator+(const CExoString& other) const;
    int Find(const CExoString& sSub) const;
    const char* CStr() const;
};

extern "C" void FormatExoString(CExoString* pOut, const char* pFmt, ...);

struct CResRef {
    char m_resRef[16];

    const char* GetResRefStr() const;
    void GetResRefStr(CExoString* pOut) const;
    CResRef operator=(const CResRef& other);
};

struct CLayoutFile {
    void LoadLayout(CExoString* pName);
    int GetRoomCount();
    CResRef GetRoomResRef(int nIndex);
    Vector3 GetRoomPos(int nIndex);
};

struct CVisTempState {
    char m_szBuffer[0x258]; // 600-byte visibility scratch buffer

    CVisTempState();
    ~CVisTempState();
};

struct CVisResource {
    void* m_pData;
    int m_nField04;
    int m_nField08;

    CVisResource();
    ~CVisResource();
    int Load(const char* pName, uint16_t nResType);
};

struct CAuroraModel;

struct CCollisionMesh {
    virtual void SetModel(CAuroraModel* pModel); // 0x00
    virtual void ReservedSlot04();
    virtual void ReservedSlot08();
    virtual void ReservedSlot0C();
    virtual void ReservedSlot10();
    virtual void ReservedSlot14();
    virtual void ReservedSlot18();
    virtual int GetFaceCount();                // 0x1C
    virtual void ReservedSlot20();
    virtual void ReservedSlot24();
    virtual void ReservedSlot28();
    virtual void ReservedSlot2C();
    virtual void ReservedSlot30();
    virtual void ReservedSlot34();
    virtual void ReservedSlot38();
    virtual void ReservedSlot3C();
    virtual void ReservedSlot40();
    virtual void ReservedSlot44();
    virtual void ReservedSlot48();
    virtual void ReservedSlot4C();
    virtual void ReservedSlot50();
    virtual void ReservedSlot54();
    virtual void ReservedSlot58();
    virtual void ReservedSlot5C();
    virtual void ReservedSlot60();
    virtual void ReservedSlot64();
    virtual void ReservedSlot68();
    virtual void ReservedSlot6C();
    virtual void ReservedSlot70();
    virtual void ReservedSlot74();
    virtual void ReservedSlot78();
    virtual void ReservedSlot7C();
    virtual void ReservedSlot80();
    virtual void ReservedSlot84();
    virtual void ReservedSlot88();
    virtual void ReservedSlot8C();
    virtual void AllocateFaceArray(int nCount);// 0x90

    void CreateNewMaterialIDs();
};

struct CMiniGame;

struct CMiniGameRoom {
    int m_nField00;                // 0x00
    Vector3 m_vPosition;           // 0x04..0x0F
    int m_pad10[4];                // 0x10..0x1F
    CResRef m_resRef;              // 0x20..0x2F
    CAuroraModel* m_pModel;        // 0x30
    CCollisionMesh* m_pCollisionMesh;        // 0x34
    int m_pad38[3];                // 0x38..0x43
    CAuroraModel* m_pLinkedModel;  // 0x44
    int m_pad48[91];               // 0x48..0x1B3 (total 0x1B4 = 436 bytes)

    CMiniGameRoom();
    ~CMiniGameRoom();
    void InitRoom();
    void SetupCollisionMesh();
    void LoadRoomModel(const CResRef& resRef, const Vector3& vPos, void* pScene);
    void BindToMiniGame(CMiniGame* pGame, int nP1, int nP2, int nP3);
    void PostLoadRoom();

    void SetResRef(const CResRef& resRef) {
        m_resRef = resRef;
    }
    void SetPosition(const Vector3& vPos) {
        m_vPosition = vPos;
    }
    void SetLinkedModel(CAuroraModel* pModel) {
        m_pLinkedModel = pModel;
        m_pCollisionMesh->SetModel(pModel);
    }
};

struct CResourceManager {
    int GetRimState(const CExoString& sPath);
    int AddRim(const CExoString& sPath, int nP1, int nP2, int nP3);
};

struct CErrorLogger {
    void LogWarning(int nLine, const char* pFile, const char* pMsg);
};

struct CErrorSystem {
    int m_pad00[2];
    CErrorLogger* m_pLogger;
    CErrorLogger* GetLogger() { return m_pLogger; }
};

struct CLoadProgressBar {
    void Increment();
};

struct CLoadScreen {
    CLoadProgressBar* GetBar(int nBarId);
};

struct CAppManager {
    int m_pad00[45];            // 0x00..0xB3
    CLoadScreen* m_pLoadScreen; // 0xB4
};

extern CResourceManager* g_pResourceManager;
extern CErrorSystem* g_pErrorSystem;
extern CAppManager* g_pAppManager;
extern void* g_pWorldScene;

extern "C" void ParseVisFile(CVisResource* pVis);
extern "C" void ApplyRoomVisibility(CVisResource* pVis, CMiniGameRoom* pRoom);
extern "C" void RenderLoadingProgress(int nP1, int nP2);

struct CMiniGame {
    int m_pad00[7];            // 0x000..0x01B
    CExoString m_aRoomNames[65]; // 0x01C..0x327 (780 bytes)
    int m_pad328;              // 0x328
    CMiniGameRoom* m_pRooms;   // 0x32C
    int m_nNumRooms;           // 0x330

    int LoadLayoutInfo(CResRef* pAreaResRef, CLayoutFile* pLayout);
};

int CMiniGame::LoadLayoutInfo(CResRef* pAreaResRef, CLayoutFile* pLayout)
{
    bool bLoadedVis = true;
    CExoString sAreaName;
    CVisTempState visState;

    pAreaResRef->GetResRefStr(&sAreaName);
    pLayout->LoadLayout(&sAreaName);

    CVisResource visFile;
    if (visFile.Load(pAreaResRef->GetResRefStr(), 0xbcf)) {
        ParseVisFile(&visFile);
    } else {
        bLoadedVis = false;
    }

    m_nNumRooms = pLayout->GetRoomCount();
    if (m_nNumRooms == 0) {
        return 0;
    }

    m_pRooms = new CMiniGameRoom[m_nNumRooms];

    int i;
    for (i = 0; i < m_nNumRooms; i++) {
        CExoString sRoomName(pLayout->GetRoomResRef(i).GetResRefStr());
        m_aRoomNames[i] = sRoomName;

        if (!sRoomName.Right(1).CompareNoCase("_")) {
            if (g_pResourceManager->GetRimState(CExoString("HD0:\\Data\\") + sRoomName + CExoString("-a")) != 3) {
                if (!g_pResourceManager->AddRim(CExoString("HD0:\\Data\\") + sRoomName + CExoString("-a"), 0, 0, 1)) {
                    CExoString sWarn;
                    FormatExoString(
                        &sWarn,
                        "CMiniGame::LoadLayoutInfo(): Could Not Find RIM for '%s'. It may desirable for performance reasons.",
                        pLayout->GetRoomResRef(i).GetResRefStr());
                    g_pErrorSystem->GetLogger()->LogWarning(0x322, ".\\cminigame.cpp", sWarn.CStr());
                }
            }
        }

        m_pRooms[i].SetResRef(pLayout->GetRoomResRef(i));
        m_pRooms[i].SetPosition(pLayout->GetRoomPos(i));
        m_pRooms[i].InitRoom();
        m_pRooms[i].SetupCollisionMesh();
        m_pRooms[i].LoadRoomModel(pLayout->GetRoomResRef(i), pLayout->GetRoomPos(i), g_pWorldScene);

        if (bLoadedVis) {
            ApplyRoomVisibility(&visFile, &m_pRooms[i]);
        }
    }

    g_pAppManager->m_pLoadScreen->GetBar(0x41)->Increment();
    RenderLoadingProgress(0, 1);

    CExoString sName1;
    CExoString sName2;

    for (i = 0; i < m_nNumRooms; i++) {
        m_pRooms[i].m_resRef.GetResRefStr(&sName1);
        if (sName1.Right(1) == "_") {
            m_pRooms[i].SetLinkedModel(m_pRooms[i].m_pModel);
        } else {
            for (int j = 0; j < m_nNumRooms; j++) {
                m_pRooms[j].m_resRef.GetResRefStr(&sName2);
                if (sName2.Right(1) != "_") {
                    continue;
                }
                if (sName2.Find(sName1) >= 0) {
                    m_pRooms[i].SetLinkedModel(m_pRooms[j].m_pModel);
                    break;
                }
            }
        }
    }

    for (i = 0; i < m_nNumRooms; i++) {
        m_pRooms[i].m_resRef.GetResRefStr(&sName1);
        CCollisionMesh* pMesh = m_pRooms[i].m_pCollisionMesh;
        pMesh->AllocateFaceArray(m_pRooms[i].m_pCollisionMesh->GetFaceCount());
        m_pRooms[i].m_pCollisionMesh->CreateNewMaterialIDs();
    }

    m_pRooms[0].BindToMiniGame(this, 0, 0, 0);
    g_pAppManager->m_pLoadScreen->GetBar(0x41)->Increment();
    RenderLoadingProgress(0, 1);

    for (i = 0; i < m_nNumRooms; i++) {
        m_pRooms[i].PostLoadRoom();
    }

    return 1;
}
