// Function: je_ui_00527d20
// Address:  0x00527d20 (608 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:11.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527d20
/*
 * Notes:
 * Purpose: Loads an area or 3D UI menu room layout and optional visibility data in Jade Empire (UI_GUI_Menus.cpp, 0x00527d20). It assigns the target resource name to this->m_resRef (+0x7c), prepares the layout state, heap-allocates a 0x70-byte layout reader (CLayoutFile with virtual destructor), and attempts to open the layout resource. On failure it logs an error via the global engine logger at line 0xc4b (3147), deletes the reader, runs failure cleanup with the input name, and returns 0.
 * 
 * Struct Offsets & Sizes: CAreaMenu has CScene* m_pScene at +0x5c, CRoom* m_pRooms at +0x70, int m_nRoomCount at +0x78, and AreaResRef m_resRef at +0x7c. CLayoutFile is 0x70 bytes with a virtual destructor (vtable slot 0 scalar deleting destructor). CVisData is 0x0c bytes on the stack with a CVisRes subobject at +0x04 and a non-trivial destructor. Each CRoom is 0x1b4 (436) bytes with Vector3 m_vPos at +0x04, ResRef16 m_resRef at +0x20, CSceneNode* m_pNode at +0x30, and both non-trivial constructor and destructor (requiring MSVC __ehvec_ctor array cookie).
 * 
 * ABI & Codegen Rationale: Member function uses __thiscall (this in ECX, 1 stack argument, ret 0x4) with a 0x58-byte local frame and 3 MSVC /EHsc SEH unwind states: state 0 for new CLayoutFile(), state 1 for stack CVisData vis (declared after the early failure return so failure exits cleanly in state -1), and state 2 for new CRoom[m_nRoomCount]. Inline setters CRoom::SetResRef and CRoom::SetPos plus CRoom::GetNode match the exact address arithmetic (separate add ecx, edi followed by add ecx, 0x20/0x4 instead of folded lea) and register allocation. ResRef16::operator= returns a 16-byte struct by value, matching Aurora/Odyssey CResRef semantics and the extra 16-byte sret stack slot.
 * 
 * Edge Cases: If the 0xbcf visibility resource fails to load, hasVis is 0 and both ParseVisData and per-room ApplyVisToRoom calls are skipped while room loading proceeds normally. If m_nRoomCount <= 0, the room initialization loop is skipped cleanly before closing and deleting CLayoutFile and returning 1.
 */

#include "je_common.h"

struct ResRef16 {
    char data[16];
    ResRef16 operator=(const ResRef16& other);
};

struct AreaResRef {
    char data[16];
    void Set(const char* name);
    void* GetResource(int resType);
};

struct ErrorLogger {
    void Report(int line, const char* file, const char* msg);
};

struct EngineState {
    uint32_t pad0[2];
    ErrorLogger* m_pLogger;
};

extern EngineState* g_pEngine;

struct CLayoutFile {
    uint8_t m_data[0x6c];
    CLayoutFile();
    virtual ~CLayoutFile();
    int Open(AreaResRef* resRef);
    int GetRoomCount();
    ResRef16 GetRoomModel(int index);
    Vector3 GetRoomPos(int index);
    void Close();
};

struct CVisRes {
    uint32_t pad[2];
    int Load(void* resData);
};

struct CVisData {
    uint32_t m_vptr;
    CVisRes m_res;
    CVisData();
    ~CVisData();
};

struct CSceneNode;

struct CScene {
    void AddNode(CSceneNode* node);
};

struct CRoom {
    uint32_t m_pad0;
    Vector3 m_vPos;
    uint32_t m_pad1[4];
    ResRef16 m_resRef;
    CSceneNode* m_pNode;
    uint8_t m_pad2[0x180];

    CRoom();
    ~CRoom();
    void InitFirst();
    void InitSecond();
    void LoadModel(const ResRef16& resRef, const Vector3& pos, CScene* scene);
    void SetResRef(const ResRef16& r) { m_resRef = r; }
    void SetPos(const Vector3& v) { m_vPos = v; }
    CSceneNode* GetNode() { return m_pNode; }
};

extern "C" {
    void ParseVisData(CVisData* vis);
    void ApplyVisToRoom(CVisData* vis, CRoom* room);
}

struct CAreaMenu {
    uint8_t m_pad0[0x5c];
    CScene* m_pScene;
    uint8_t m_pad1[0x10];
    CRoom* m_pRooms;
    uint32_t m_pad2;
    int m_nRoomCount;
    AreaResRef m_resRef;

    void PrepareLayout(AreaResRef* resRef);
    void CleanupOnFailure(const char* name);
    int sub_00527d20(const char* name);
};

int CAreaMenu::sub_00527d20(const char* name) {
    m_resRef.Set(name);
    PrepareLayout(&m_resRef);

    CLayoutFile* pLayout = new CLayoutFile();
    if (!pLayout->Open(&m_resRef)) {
        g_pEngine->m_pLogger->Report(0xc4b, "UI_GUI_Menus.cpp", "Failed to open layout");
        delete pLayout;
        CleanupOnFailure(name);
        return 0;
    }

    CVisData vis;
    int hasVis = (vis.m_res.Load(m_resRef.GetResource(0xbcf)) != 0);
    if (hasVis) {
        ParseVisData(&vis);
    }

    m_nRoomCount = pLayout->GetRoomCount();
    m_pRooms = new CRoom[m_nRoomCount];

    for (int i = 0; i < m_nRoomCount; ++i) {
        m_pRooms[i].SetResRef(pLayout->GetRoomModel(i));
        m_pRooms[i].SetPos(pLayout->GetRoomPos(i));
        m_pRooms[i].InitFirst();
        m_pRooms[i].InitSecond();
        m_pRooms[i].LoadModel(pLayout->GetRoomModel(i), pLayout->GetRoomPos(i), m_pScene);
        m_pScene->AddNode(m_pRooms[i].GetNode());
        if (hasVis) {
            ApplyVisToRoom(&vis, &m_pRooms[i]);
        }
    }

    pLayout->Close();
    delete pLayout;
    return 1;
}
