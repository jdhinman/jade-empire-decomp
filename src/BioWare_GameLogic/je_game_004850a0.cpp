// Function: je_game_004850a0
// Address:  0x004850a0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:53:45.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004850a0
/*
 * Notes:
 * Small validate/state helper on a Jade Empire game object. It copies an id from this+0x8 into a stack temporary and asks the manager's queue object (manager+0xa0) to resolve it with Find(&id), which returns a record pointer or null. The value to validate is the record's field at +0x30 when a record exists, otherwise a global default (0x6e832c). The manager's producer object (manager+0x9c) then Check()s that value, and the function returns 0 on success or -99 (0xffffff9d) on failure - BioWare's 'zero or negative error code' convention. Two stack arguments are unused (ret 8). Offsets: this+0x8 id, manager+0x9c producer, manager+0xa0 queue, record+0x30 payload.
 */

struct CObject {
    char m_pad00[0x30];
    void* m_field30;            // +0x30
};

struct CQueue {
    CObject* Find(int* pId);
};

struct CProducer {
    int Check(void* pValue);
};

struct CManager {
    char m_pad00[0x9c];
    CProducer* m_pProducer;     // +0x9c
    CQueue* m_pQueue;           // +0xa0
};

extern CManager* g_pManager;
extern void* g_pDefault;

class CGameThing {
public:
    char m_pad00[8];
    int m_field8;               // +0x8
    int Method(void* pA2, void* pA3);
};

int CGameThing::Method(void* pA2, void* pA3)
{
    CManager* pManager = g_pManager;
    void* pValue = g_pDefault;
    CProducer* pProducer = pManager->m_pProducer;
    int local = m_field8;
    CQueue* const pQueue = pManager->m_pQueue;
    CObject* pObject = pQueue->Find(&local);
    if (pObject)
        pValue = pObject->m_field30;
    return pProducer->Check(pValue) ? 0 : -99;
}
