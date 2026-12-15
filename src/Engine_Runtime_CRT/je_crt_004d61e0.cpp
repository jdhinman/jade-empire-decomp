// Function: je_crt_004d61e0
// Address:  0x004d61e0 (343 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:52:36.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d61e0
/*
 * Notes:
 * CAmbientSpawner::ResetActor tears down any existing ambient actor, allocates a fresh actor and controller pair, initializes the controller from the spawn config, and randomly assigns start and target waypoint positions if waypoints exist.
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CAmbientSpawner instance; +0x64 holds CAmbientActor* m_pActor (0x98 bytes, virtual destructor at vtable +0x4); +0x70 holds CAmbientController* m_pController (0x78 bytes, +0x00 stores CAmbientActor* m_pActor).
 * - pConfig ([esp+0x20]): CAmbientSpawnConfig*; +0x04 holds m_nTemplateId; +0x08 holds CExoArrayList<CVector> m_aWaypoints (m_nNum at +0x08, m_nAlloc at +0x0c, m_pElements at +0x10).
 * - Global: g_pExoBase (+0x08 holds CExoAssertHandler* used by CExoArrayList::operator[] at exobase.h line 0x731).
 * 
 * Algorithm and Codegen:
 * 1. Deletes m_pActor if non-null via scalar deleting destructor at vtable +0x4.
 * 2. Allocates new CAmbientActor() (0x98 bytes) and new CAmbientController(m_pActor) (0x78 bytes), each guarded by EH unwind states 0 and 1.
 * 3. Configures m_pController via Initialize(m_nTemplateId), SetLooping(-1, 1), and Configure(m_nTemplateId).
 * 4. If m_aWaypoints.m_nNum > 0, draws two random indices via inline GetRandom(int) (keeping divisors in EBX/EBP across CRT rand() calls) and sets start/target positions through bounds-checked operator[].
 */

extern "C" int rand();

inline int GetRandom(int nMax) {
    return rand() % nMax;
}

struct CVector {
    float x;
    float y;
    float z;
};

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* pszFile, int nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->Assert(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CAmbientActor {
public:
    unsigned char m_pad04[0x94];

    CAmbientActor();
    virtual void Update();
    virtual ~CAmbientActor();

    void SetStartPosition(const CVector& vPos);
    void SetTargetPosition(const CVector& vPos);
};

class CAmbientController {
public:
    CAmbientActor* m_pActor;
    unsigned char m_pad04[0x74];

    CAmbientController(CAmbientActor* pActor);
    void Initialize(int nTemplateId);
    void SetLooping(int nCount, int bActive);
    void Configure(int nTemplateId);
};

struct CAmbientSpawnConfig {
    int m_nFlags;
    int m_nTemplateId;
    CExoArrayList<CVector> m_aWaypoints;
};

class CAmbientSpawner {
public:
    unsigned char m_pad00[0x64];
    CAmbientActor* m_pActor;
    unsigned char m_pad68[0x8];
    CAmbientController* m_pController;

    void ResetActor(CAmbientSpawnConfig* pConfig);
};

void CAmbientSpawner::ResetActor(CAmbientSpawnConfig* pConfig) {
    if (m_pActor != 0) {
        delete m_pActor;
    }

    m_pActor = new CAmbientActor();
    m_pController = new CAmbientController(m_pActor);
    m_pController->Initialize(pConfig->m_nTemplateId);
    m_pController->SetLooping(-1, 1);
    m_pController->Configure(pConfig->m_nTemplateId);

    if (pConfig->m_aWaypoints.m_nNum > 0) {
        int nStartIdx = GetRandom(pConfig->m_aWaypoints.m_nNum);
        int nEndIdx = GetRandom(pConfig->m_aWaypoints.m_nNum);
        m_pController->m_pActor->SetStartPosition(pConfig->m_aWaypoints[nStartIdx]);
        m_pController->m_pActor->SetTargetPosition(pConfig->m_aWaypoints[nEndIdx]);
    }
}
