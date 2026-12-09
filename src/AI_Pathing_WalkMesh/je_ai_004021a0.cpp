// Function: je_ai_004021a0
// Address:  0x004021a0 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:28:38.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004021a0
/*
 * Notes:
 * CAIMaster::AddEventAbsoluteTime allocates a CEventNode (initialized with invalid caller/object IDs and default CEventPtr of type 5 / null data), populates its day, time, caller/object IDs, event ID, and event pointer, then inserts it into the sorted m_list50 event queue before the first entry whose timestamp compares greater than the new event (or appends it to the tail if none).
 */

extern int32_t g_nInvalidId;

struct CEventPtr {
    int32_t m_nType;
    void* m_pData;
    CEventPtr() : m_nType(5), m_pData(0) {}
    void Clear();
    ~CEventPtr() {
        m_pData = 0;
    }
    CEventPtr& operator=(const CEventPtr& other) {
        Clear();
        m_nType = other.m_nType;
        m_pData = other.m_pData;
        return *this;
    }
};

struct CEventNode {
    uint32_t m_nDay;
    uint32_t m_nTime;
    int32_t m_nCallerId;
    int32_t m_nObjectId;
    int32_t m_nEventId;
    CEventPtr m_evtPtr;
    CEventNode() : m_nCallerId(g_nInvalidId), m_nObjectId(g_nInvalidId) {}
};

struct CListPos {};

struct CEventList {
    CListPos* m_pHead;
    CEventNode* GetAtPos(CListPos* pPos);
    void InsertBefore(CEventNode* pNode, CListPos* pPos);
    void GetNext(CListPos** ppPos);
    void AddTail(CEventNode* pNode);
};

struct CWorldTimer {
    int32_t CompareTime(uint32_t d1, uint32_t t1, uint32_t d2, uint32_t t2);
};

struct CApp {
    int32_t m_pad[52];
    CWorldTimer* m_pTimer;
    CWorldTimer* GetTimer() { return m_pTimer; }
};

extern CApp* g_pApp;

struct CAIMaster {
    int32_t m_pad[20];
    CEventList m_list50;
    int32_t AddEventAbsoluteTime(uint32_t nDay, uint32_t nTime, const int32_t* pCallerId, const int32_t* pObjectId, int32_t nEventId, CEventPtr evtPtr);
};

int32_t CAIMaster::AddEventAbsoluteTime(uint32_t nDay, uint32_t nTime, const int32_t* pCallerId, const int32_t* pObjectId, int32_t nEventId, CEventPtr evtPtr) {
    CEventNode* pNew = new CEventNode();
    pNew->m_nDay = nDay;
    pNew->m_nTime = nTime;
    pNew->m_nCallerId = *pCallerId;
    pNew->m_nObjectId = *pObjectId;
    pNew->m_nEventId = nEventId;
    pNew->m_evtPtr = evtPtr;

    int32_t bInserted = 0;
    CListPos* pPos = m_list50.m_pHead;
    while (pPos && !bInserted) {
        CEventNode* pCur = m_list50.GetAtPos(pPos);
        if (g_pApp->GetTimer()->CompareTime(pCur->m_nDay, pCur->m_nTime, nDay, nTime) == 1) {
            m_list50.InsertBefore(pNew, pPos);
            bInserted = 1;
        } else {
            m_list50.GetNext(&pPos);
        }
    }
    if (!bInserted) {
        m_list50.AddTail(pNew);
    }
    return 1;
}
