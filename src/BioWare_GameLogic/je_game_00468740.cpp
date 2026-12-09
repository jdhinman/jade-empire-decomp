// Function: je_game_00468740
// Address:  0x00468740 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:59:30.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00468740
/*
 * Notes:
 * CRoom::LoadModel loads the 3D scene model for an area room from a CResRef resource identifier, resets any prior room lighting data, and attaches the room render callback to the loaded model. Key member offsets on CRoom are m_vPosition (+0x04, 12-byte CVector), m_vOrientation (+0x10, 12-byte CVector), m_pModel (+0x30), m_nModelReady (+0x44), and m_pLightData (+0x19c).
 * 
 * The method copies pResRef into a 17-byte stack buffer (char szModelName[17], sized for a 16-char CResRef plus null terminator, triggering MSVC's /GS security cookie and 0x18-byte stack frame). It clears m_nModelReady to 0, deletes and nulls m_pLightData if non-null (invoking its non-virtual destructor and operator delete), and copies *pPos into m_vPosition. It then requests the model from pScene via virtual slot 27 (LoadRoomModel(szModelName, pPos, &m_vOrientation) at vtable +0x6c), stores the pointer in m_pModel, asserts non-null via g_pExoBase->m_pDebug->Assert(0x1de, ".\\croom.cpp", 0), and assigns &RoomModelCallback to m_pModel->m_pfnCallback (+0xac).
 */

struct CVector {
    float x, y, z;
};

class CResRef {
public:
    void CopyToCString(char* pOut) const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CRoomLightData {
public:
    ~CRoomLightData();
};

extern void RoomModelCallback();

struct CRoomModel {
    unsigned char m_pad00[0xac];
    void (*m_pfnCallback)();
};

class CSceneManager {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26();
    virtual CRoomModel* LoadRoomModel(const char* pName, const CVector* pPos, CVector* pOrientation);
};

class CRoom {
public:
    unsigned char m_pad00[0x4];
    CVector m_vPosition;
    CVector m_vOrientation;
    unsigned char m_pad1c[0x14];
    CRoomModel* m_pModel;
    unsigned char m_pad34[0x10];
    int m_nModelReady;
    unsigned char m_pad48[0x154];
    CRoomLightData* m_pLightData;

    void LoadModel(const CResRef* pResRef, const CVector* pPos, CSceneManager* pScene);
};

void CRoom::LoadModel(const CResRef* pResRef, const CVector* pPos, CSceneManager* pScene) {
    char szModelName[17];
    pResRef->CopyToCString(szModelName);

    m_nModelReady = 0;
    if (m_pLightData) {
        delete m_pLightData;
    }
    m_pLightData = 0;

    m_vPosition = *pPos;
    m_pModel = pScene->LoadRoomModel(szModelName, pPos, &m_vOrientation);
    if (!m_pModel) {
        g_pExoBase->m_pDebug->Assert(0x1de, ".\\croom.cpp", 0);
    }

    m_pModel->m_pfnCallback = &RoomModelCallback;
}
