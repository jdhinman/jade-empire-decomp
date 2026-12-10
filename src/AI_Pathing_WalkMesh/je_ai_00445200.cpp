// Function: je_ai_00445200
// Address:  0x00445200 (392 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:02:54.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00445200
/*
 * Notes:
 * Clears cached pathing avoidance records associated with a creature or resets the entire player avoidance table when the target object is a player (CPathingAvoidanceCache::ClearEntriesForObject, __thiscall, parameter CObjectId cObjId passed by value). Resolves cObjId through g_pAppManager->m_pObjectArray (+0xa0)->GetGameObject(&cObjId) and calls virtual IsPlayer() (vtable +0x28). If the object exists and is a player, resets all 15 32-byte SPathAvoidanceEntry slots in m_aPlayerEntries[15] (+0x000..+0x1df). Otherwise scans the 8x5 2D grid m_aNpcEntries[8][5] (+0x1e0..+0x6df, row stride 0xa0) and resets every entry whose m_cSourceId matches cObjId. Reset() sets m_cSourceId and m_cTargetId to g_cInvalidObjectId, m_nState=0, m_nEdgeIndex=-1, m_nTimestamp=0, m_bAvailable=1, and m_fDistance=m_fWeight=0.0f. Finally clears global g_bPathCacheDirty to 0. Compiler notes: MSVC 7.1 completely unrolls the inner 5-element column loop across stride 0xa0 while keeping the 15-element player loop rolled.
 */

struct CObjectId {
    unsigned int m_nId;
};

extern const CObjectId g_cInvalidObjectId;
extern int g_bPathCacheDirty;

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual int IsPlayer();
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectId& rObjId);
};

class CAppManager {
public:
    int m_nPad00[40];
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() {
        return m_pObjectArray;
    }
};

extern CAppManager* g_pAppManager;

struct SPathAvoidanceEntry {
    CObjectId m_cSourceId;
    CObjectId m_cTargetId;
    int m_nState;
    int m_nEdgeIndex;
    int m_nTimestamp;
    unsigned char m_bAvailable;
    unsigned char m_nPad15[3];
    float m_fDistance;
    float m_fWeight;

    void Reset() {
        m_cSourceId = g_cInvalidObjectId;
        m_cTargetId = g_cInvalidObjectId;
        m_nState = 0;
        m_nEdgeIndex = -1;
        m_nTimestamp = 0;
        m_bAvailable = 1;
        m_fDistance = 0.0f;
        m_fWeight = 0.0f;
    }
};

class CPathingAvoidanceCache {
public:
    SPathAvoidanceEntry m_aPlayerEntries[15];
    SPathAvoidanceEntry m_aNpcEntries[8][5];

    void ClearEntriesForObject(CObjectId cObjId);
};

void CPathingAvoidanceCache::ClearEntriesForObject(CObjectId cObjId) {
    CGameObject* pObj = g_pAppManager->GetObjectArray()->GetGameObject(cObjId);
    if (pObj != 0 && pObj->IsPlayer()) {
        for (int i = 0; i < 15; ++i) {
            m_aPlayerEntries[i].Reset();
        }
    } else {
        for (int nRow = 0; nRow < 8; ++nRow) {
            for (int nCol = 0; nCol < 5; ++nCol) {
                if (m_aNpcEntries[nRow][nCol].m_cSourceId.m_nId == cObjId.m_nId) {
                    m_aNpcEntries[nRow][nCol].Reset();
                }
            }
        }
    }
    g_bPathCacheDirty = 0;
}
