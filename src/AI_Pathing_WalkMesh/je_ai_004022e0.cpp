// Function: je_ai_004022e0
// Address:  0x004022e0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:09:43.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004022e0
/*
 * Notes:
 * CEventMgr::PopEvent dequeues the front event node from the event queue at offset +0x50 and unpacks its fields into six caller-supplied output pointers. If m_queue50.m_pHead is null, it immediately returns 0. Otherwise, it calls PopFront() to retrieve a heap-allocated CEventNode, copies its five 32-bit metadata fields (+0x00..+0x10) into *p0..*p4, and copies the 8-byte event payload reference returned by pNode->GetRef() into *pOutRef (running CEventRef::~CEventRef inline on the temporary, which poisons the destroyed handle with type 6 and magic sentinel 0xabacadab). It then deletes pNode, inlining CEventNode::~CEventNode to call m_ref14.Release() under EH state 0, poisoning m_ref14 with (6, 0xabacadab), freeing pNode via operator delete, and returning 1. Modders debugging AI/event queues can watch for the 0xabacadab poison value to detect use-after-destroy on CEventRef handles.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CEventRef {
public:
    uint32_t m_nType;
    uint32_t m_nMagic;

    ~CEventRef() {
        m_nType = 6;
        m_nMagic = 0xabacadab;
    }
    void Release();
};

class CEventNode {
public:
    uint32_t m_f00;
    uint32_t m_f04;
    uint32_t m_f08;
    uint32_t m_f0C;
    uint32_t m_f10;
    CEventRef m_ref14;

    CEventRef GetRef();
    ~CEventNode() {
        m_ref14.Release();
    }
};

class CEventQueue {
public:
    void* m_pHead;
    CEventNode* PopFront();
};

class CEventMgr {
public:
    uint8_t m_pad00[0x50];
    CEventQueue m_queue50;

    int32_t PopEvent(uint32_t* p0, uint32_t* p1, uint32_t* p2, uint32_t* p3, uint32_t* p4, CEventRef* pOutRef);
};

int32_t CEventMgr::PopEvent(uint32_t* p0, uint32_t* p1, uint32_t* p2, uint32_t* p3, uint32_t* p4, CEventRef* pOutRef) {
    if (m_queue50.m_pHead == 0) {
        return 0;
    }
    CEventNode* pNode = m_queue50.PopFront();
    *p0 = pNode->m_f00;
    *p1 = pNode->m_f04;
    *p2 = pNode->m_f08;
    *p3 = pNode->m_f0C;
    *p4 = pNode->m_f10;
    *pOutRef = pNode->GetRef();
    delete pNode;
    return 1;
}
