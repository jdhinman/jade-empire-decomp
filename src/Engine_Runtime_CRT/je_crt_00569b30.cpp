// Function: je_crt_00569b30
// Address:  0x00569b30 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:27:22.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569b30
/*
 * Notes:
 * CActionDispatcher::QueueEventMessage conditionally allocates and dispatches a type-8 CEventMessage to the global application manager when its second parameter nCount is strictly positive. If nCount <= 0, the method performs no allocation and returns immediately. Otherwise, it invokes operator new(0x64) to allocate a 100-byte CEventMessage, runs the inlined member constructor for the embedded CEventSubData at +0x10 (setting m_nSubId to -1, three dwords to 0, and byte flag +0x20 to 0), then initializes m_nTargetId (+0x04) to -1, m_nSourceId (+0x08) to -1, m_nFlags (+0x0c) to 0, m_nExtraId (+0x60) to -1, and m_nType (+0x00) to 8 before calling g_pAppManager->PostMessage(pMessage, 0). Because new can return null, MSVC 7.1 emits a null-check branch that passes null directly to PostMessage, duplicating the call site cleanly.
 */

struct CEventSubData {
    int m_nSubId;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    unsigned char m_bFlag10;
    unsigned char m_pad11[3];

    CEventSubData() {
        m_nSubId = -1;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_bFlag10 = 0;
    }
};

struct CEventMessage {
    int m_nType;
    int m_nTargetId;
    int m_nSourceId;
    int m_nFlags;
    CEventSubData m_cSubData;
    unsigned int m_pad24[15];
    int m_nExtraId;

    CEventMessage() {
        m_nTargetId = -1;
        m_nSourceId = -1;
        m_nFlags = 0;
        m_nExtraId = -1;
        m_nType = 8;
    }
};

struct CAppManager {
    void PostMessage(CEventMessage* pMessage, int nDelay);
};

extern CAppManager* g_pAppManager;

struct CActionDispatcher {
    void QueueEventMessage(int nUnused, int nCount);
};

void CActionDispatcher::QueueEventMessage(int nUnused, int nCount) {
    if (nCount > 0) {
        g_pAppManager->PostMessage(new CEventMessage(), 0);
    }
}
