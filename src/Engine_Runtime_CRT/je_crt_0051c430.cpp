// Function: je_crt_0051c430
// Address:  0x0051c430 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:35:55.506Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c430
/*
 * Notes:
 * CGuiControl::DispatchControlEvent (0x0051c430, 196 bytes) routes a GUI control event to any registered handler callback matching nEventId and optionally forwards the event to the resolved target control.
 * 
 * Parameters:
 * - this (ecx): CGuiControl containing m_pPrimaryTarget (+0x14), m_pFallbackTarget (+0x18), m_pDefaultTarget (+0x2c), bitfield m_bPropagateEvent (bit 10 at +0x48, i.e. byte +0x49 bit 2), and m_aEventHandlers (CExoArrayList<SGuiEventHandlerEntry> at +0x68, 12-byte entries).
 * - int nEventId ([esp+0x4]): Event identifier being dispatched.
 * - void* pEventData ([esp+0x8]): Optional event payload pointer.
 * 
 * Algorithm and side effects:
 * 1. Initializes pTarget = m_pDefaultTarget and caches nCount = m_aEventHandlers.m_nCount.
 * 2. For routed input/navigation event ranges [0..4], [0x21..0x28], or [0x29..0x2a], overrides pTarget with m_pPrimaryTarget if non-null, else m_pFallbackTarget.
 * 3. Sets m_bPropagateEvent = 1 (allowing a matched handler callback to clear it to suppress bubbling).
 * 4. Scans m_aEventHandlers[0..nCount-1] (with exobase.h line 1835 / 0x72b bounds assert at 0x006531f0); on the first entry with m_nEventId == nEventId, invokes its member-function callback (pReceiver->*pfnCallback)(pTarget, pEventData) and breaks.
 * 5. If pTarget is non-null and m_bPropagateEvent remains set, invokes pTarget->OnControlEvent(nEventId, pEventData) via vtable +0x18.
 * 
 * Compiler notes:
 * Modeling the +0x49 bit-2 flag as a C++ bitfield (m_bPropagateEvent : 1 at bit 10 of +0x48) shifts graph-coloring priority so nCount takes ebp and the 12-byte stride takes ebx, matching all 78 instructions at 100.00%.
 */

struct SExoAssertHandler {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    SExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

class CGuiEventReceiver {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void OnControlEvent(int nEventId, void* pEventData);
};

typedef void (CGuiEventReceiver::*GuiEventCallbackFn)(CGuiEventReceiver* pTarget, void* pEventData);

struct SGuiEventHandlerEntry {
    CGuiEventReceiver* m_pReceiver;
    GuiEventCallbackFn m_pfnCallback;
    int m_nEventId;
};

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssertHandler->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiControl {
public:
    unsigned char m_pad00[0x14];
    CGuiEventReceiver* m_pPrimaryTarget;
    CGuiEventReceiver* m_pFallbackTarget;
    unsigned char m_pad1C[0x10];
    CGuiEventReceiver* m_pDefaultTarget;
    unsigned char m_pad30[0x18];
    unsigned int m_nPadBits : 10;
    unsigned int m_bPropagateEvent : 1;
    unsigned char m_pad4C[0x1c];
    CExoArrayList<SGuiEventHandlerEntry> m_aEventHandlers;

    void DispatchControlEvent(int nEventId, void* pEventData);
};

void CGuiControl::DispatchControlEvent(int nEventId, void* pEventData) {
    CGuiEventReceiver* pTarget = m_pDefaultTarget;
    int nCount = m_aEventHandlers.m_nCount;

    if ((nEventId >= 0 && nEventId <= 4) ||
        (nEventId >= 0x21 && nEventId <= 0x28) ||
        (nEventId >= 0x29 && nEventId <= 0x2a))
    {
        if (m_pPrimaryTarget) {
            pTarget = m_pPrimaryTarget;
        } else {
            pTarget = m_pFallbackTarget;
        }
    }

    m_bPropagateEvent = 1;

    for (int i = 0; i < nCount; ++i) {
        SGuiEventHandlerEntry& entry = m_aEventHandlers[i];
        if (entry.m_nEventId == nEventId) {
            (entry.m_pReceiver->*entry.m_pfnCallback)(pTarget, pEventData);
            break;
        }
    }

    if (pTarget && m_bPropagateEvent) {
        pTarget->OnControlEvent(nEventId, pEventData);
    }
}
