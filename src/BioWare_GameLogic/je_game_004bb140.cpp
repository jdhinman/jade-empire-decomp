// Function: je_game_004bb140
// Address:  0x004bb140 (821 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:19:17.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bb140
/*
 * Notes:
 * CCreature::PlayBodyFallEffect (0x004bb140, 821 bytes, BioWare_GameLogic.cpp) resolves the walkmesh surface underneath a fallen creature, plays the matching surface-and-body-type impact sound if permitted by the audio throttle, and spawns the corresponding surface footstep/dust particle effect.
 * 
 * Parameters & Layout:
 * - this (CCreature*): m_vPosition at +0x44 (Vector3), m_SoundEmitter at +0x1f8 (CSoundEmitter), m_pAppearance at +0x524 (CCreatureAppearance*, m_nAppearanceRow at +0x04).
 * - Globals: g_pGameApp (m_pServer at +0xa0), g_pSoundManager (m_Throttle at +0x468), g_pp2DAManager (C2DAManager** with inline C2DA array fields m_n2DACount at +0x04 and m_pp2DAs at +0x0c), g_pExoBase (m_pDebug at +0x08).
 * - CAreaRoom: m_pWalkmesh at +0x34 (CWalkmesh* with virtual GetFaceMaterial at +0x60 and GetFaceZ at +0x70).
 * 
 * Algorithm & Side Effects:
 * 1. Copies m_vPosition into a local Vector3 vPos and queries g_pGameApp->GetServer()->FindAreaAtPosition(&vPos, 0, 0)->GetRoom(). Initializes local CExoStrings sSurfaceName and sBodyFallSound plus nBodyFallType = 0.
 * 2. If pRoom is non-null, calls pRoom->GetWalkmesh()->FindFaceAtPosition(&vPos, 1, 0, Vector3(1.0f, 1.0f, 0.0f), 0, 0). If a valid face index (!= -1) is returned, extracts the surface table row via GetFaceMaterial(nFaceIdx) >> 4.
 * 3. Checks g_pSoundManager->m_Throttle.CanPlaySound(3, this). If allowed, looks up the surface "Name" from GetSurface2DA(), reads "BodyFallType" for m_pAppearance->GetAppearanceRow() from GetAppearance2DA(), and queries 2DA table 0x32 at (nBodyFallType, sSurfaceName) into sBodyFallSound. On hit, plays sBodyFallSound on m_SoundEmitter with param -1 and calls m_Throttle.RecordSound(3).
 * 4. Looks up the "Footstep" VFX column in the base surface 2DA (GetBase2DA(0), bounds-checked against exobase.h:0x72b) into sFootstep, constructs CResRef resFootstep(sFootstep), and if resFootstep.IsValid(), queries GetFaceZ(nFaceIdx). If fZ != -1.0f, adjusts vPos.z = fZ + 0.01f, then calls SpawnSurfaceParticleEffect(resFootstep, &vPos, 1, 0x4b0, Vector3(0.0f, 0.0f, 0.0f)).
 * 
 * Codegen Details:
 * - Uses /GS stack protection (16-byte CResRef buffer) and 6 C++ EH unwind states for the local and temporary CExoStrings.
 * - Passing string literals implicitly as const CExoString& avoids an extra compiler temporary slot (matching sub esp, 0x54).
 * - Nesting sFootstep inside if (pRoom) / if (nFaceIdx != -1) places sBodyFallSound at esp+0x44 and sFootstep at esp+0x2c, while inline getters GetServer(), GetWalkmesh(), Get2DAManager(), and GetAppearanceRow() match all 230 instructions exactly.
 */

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nReserved;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CResRef {
    char m_szName[16];

    CResRef(const CExoString& sName);
    int32_t IsValid();
};

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pData;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct C2DA {
    int32_t GetStringEntry(int32_t nRow, const CExoString& sColName, CExoString* pOutValue);
    int32_t GetIntEntry(int32_t nRow, const CExoString& sColName, int32_t* pOutValue);
};

struct C2DAManager {
    unsigned char m_pad00[0x04];
    int32_t m_n2DACount;     // +0x04
    int32_t m_n2DAAllocated; // +0x08
    C2DA** m_pp2DAs;         // +0x0c

    C2DA* GetSurface2DA();
    C2DA* GetAppearance2DA();
    C2DA* Get2DA(int32_t nTableId);

    C2DA* GetBase2DA(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_n2DACount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pp2DAs[nIndex];
    }
};

extern C2DAManager** g_pp2DAManager;
static inline C2DAManager* Get2DAManager() { return *g_pp2DAManager; }

class CWalkmesh {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual uint32_t GetFaceMaterial(int32_t nFaceIdx); // +0x60 (24)
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual float GetFaceZ(int32_t nFaceIdx);           // +0x70 (28)

    int32_t FindFaceAtPosition(const Vector3* pPos, int32_t bFlag, int32_t nArg3,
                               Vector3 vExtents, int32_t nArg5, int32_t nArg6);
};

struct CAreaRoom {
    unsigned char m_pad00[0x34];
    CWalkmesh* m_pWalkmesh; // +0x34
    CWalkmesh* GetWalkmesh() { return m_pWalkmesh; }
};

struct CAreaObject {
    CAreaRoom* GetRoom();
};

struct CGameServer {
    CAreaObject* FindAreaAtPosition(const Vector3* pPos, int32_t nArg2, int32_t nArg3);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameServer* m_pServer; // +0xa0
    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CSoundThrottle {
    int32_t CanPlaySound(int32_t nChannel, void* pOwner);
    void RecordSound(int32_t nChannel);
};

struct CSoundManager {
    unsigned char m_pad00[0x468];
    CSoundThrottle m_Throttle; // +0x468
};

extern CSoundManager* g_pSoundManager;

struct CCreatureAppearance {
    unsigned char m_pad00[0x04];
    int32_t m_nAppearanceRow; // +0x04
    int32_t GetAppearanceRow() { return m_nAppearanceRow; }
};

struct CSoundEmitter {
    void PlaySound(const CExoString& sSound, int32_t nParam);
};

extern "C" void __cdecl SpawnSurfaceParticleEffect(CResRef resRef, const Vector3* pPos,
                                                   int32_t nArg3, int32_t nDurationMs, Vector3 vOffset);

class CCreature {
public:
    unsigned char m_pad00[0x44];
    Vector3 m_vPosition;              // +0x44
    unsigned char m_pad50[0x1a8];
    CSoundEmitter m_SoundEmitter;     // +0x1f8
    unsigned char m_pad1F9[0x32b];
    CCreatureAppearance* m_pAppearance; // +0x524

    void PlayBodyFallEffect();
};

void CCreature::PlayBodyFallEffect() {
    Vector3 vPos = m_vPosition;
    CAreaRoom* pRoom = g_pGameApp->GetServer()->FindAreaAtPosition(&vPos, 0, 0)->GetRoom();
    CExoString sSurfaceName;
    int32_t nBodyFallType = 0;
    CExoString sBodyFallSound;

    if (pRoom) {
        int32_t nFaceIdx = pRoom->GetWalkmesh()->FindFaceAtPosition(&vPos, 1, 0, Vector3(1.0f, 1.0f, 0.0f), 0, 0);
        if (nFaceIdx != -1) {
            uint32_t nSurfaceRow = pRoom->GetWalkmesh()->GetFaceMaterial(nFaceIdx) >> 4;
            if (g_pSoundManager->m_Throttle.CanPlaySound(3, this)) {
                Get2DAManager()->GetSurface2DA()->GetStringEntry(nSurfaceRow, "Name", &sSurfaceName);
                Get2DAManager()->GetAppearance2DA()->GetIntEntry(m_pAppearance->GetAppearanceRow(), "BodyFallType", &nBodyFallType);
                C2DA* pBodyFall2DA = Get2DAManager()->Get2DA(0x32);
                if (pBodyFall2DA->GetStringEntry(nBodyFallType, sSurfaceName, &sBodyFallSound)) {
                    m_SoundEmitter.PlaySound(sBodyFallSound, -1);
                    g_pSoundManager->m_Throttle.RecordSound(3);
                }
            }

            CExoString sFootstep;
            Get2DAManager()->GetBase2DA(0)->GetStringEntry(nSurfaceRow, "Footstep", &sFootstep);
            CResRef resFootstep(sFootstep);
            if (resFootstep.IsValid()) {
                float fZ = pRoom->GetWalkmesh()->GetFaceZ(nFaceIdx);
                if (fZ != -1.0f) {
                    vPos.z = fZ + 0.01f;
                }
                SpawnSurfaceParticleEffect(resFootstep, &vPos, 1, 0x4b0, Vector3(0.0f, 0.0f, 0.0f));
            }
        }
    }
}
