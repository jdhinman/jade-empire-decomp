// Function: je_game_00468560
// Address:  0x00468560 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:41:30.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00468560
/*
 * Notes:
 * CGameEffectHandler::~CGameEffectHandler is the virtual destructor for an Aurora game-logic effect handler object that releases three owned heap allocations and destroys an embedded effect list.
 * 
 * Upon entry, it restores the CGameEffectHandler vtable pointer at offset +0x00. It first checks and deletes m_pSubData (offset +0x34), invoking its non-virtual destructor followed by global operator delete. Next, it checks and deletes m_pTimer (offset +0x19C) via its non-virtual destructor and operator delete. It then passes the address of the embedded m_nEffectList field (offset +0x16C) to the C-linkage helper DestroyEffectList. Finally, if the polymorphic m_pAttachment pointer (offset +0x1B0) is non-null, it invokes its scalar deleting destructor (vtable offset +0x00 with flag 1) and clears m_pAttachment to null.
 * 
 * Under MSVC 7.1 /O2 /EHsc, because all heap-owned members are raw pointers rather than embedded objects with non-trivial destructors, no SEH frame is emitted and edi/esi hold the current sub-object pointer and this pointer across all 34 instructions with zero stack delta.
 */

class CEffectSubData {
public:
    ~CEffectSubData();
};

class CEffectTimer {
public:
    ~CEffectTimer();
};

class CEffectAttachment {
public:
    virtual ~CEffectAttachment();
};

extern "C" void DestroyEffectList(void* pList);

class CGameEffectHandler {
public:
    int m_nPad4[12];
    CEffectSubData* m_pSubData;
    int m_nPad38[77];
    int m_nEffectList;
    int m_nPad170[11];
    CEffectTimer* m_pTimer;
    int m_nPad1A0[4];
    CEffectAttachment* m_pAttachment;

    virtual ~CGameEffectHandler();
};

CGameEffectHandler::~CGameEffectHandler() {
    if (m_pSubData != 0) {
        delete m_pSubData;
    }
    if (m_pTimer != 0) {
        delete m_pTimer;
    }
    DestroyEffectList(&m_nEffectList);
    if (m_pAttachment != 0) {
        delete m_pAttachment;
        m_pAttachment = 0;
    }
}
