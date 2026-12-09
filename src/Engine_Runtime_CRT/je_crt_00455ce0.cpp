// Function: je_crt_00455ce0
// Address:  0x00455ce0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:10:16.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00455ce0
/*
 * Notes:
 * Function: CAreaEffectEvent::RegisterInCurrentArea()
 * Subsystem: Gameplay / Area Event List Management
 * 
 * Role: Registers this CAreaEffectEvent with the active client area's event list (CExoArrayList at CClientArea +0x238), first removing and deleting any existing queued events sharing the same 16-bit event type (m_nEventType at +0x18) before appending this.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CAreaEffectEvent (polymorphic class with virtual method(s), non-virtual empty inline destructor ~CAreaEffectEvent() {}, and unsigned short m_nEventType at +0x18).
 * - Global g_pGameApp (0x0076c924) -> +0xa0 (CClientExoApp*) -> GetCurrentArea() (0x004246d0).
 * - CClientArea +0x238: CExoArrayList<CAreaEffectEvent*> m_aEvents (m_nCount at +0x0, m_nAllocated at +0x4, m_pElements at +0x8; DelIndex at 0x00471480, Allocate at 0x00459c50).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves pArea = g_pGameApp->m_pClientApp->GetCurrentArea().
 * 2. Loops i = 0 .. pArea->m_aEvents.m_nCount - 1 using bounds-checked operator[] (exobase.h line 0x72b).
 * 3. For each entry pExisting with pExisting->m_nEventType == this->m_nEventType, removes it via DelIndex(i) and frees it with delete pExisting (inlining the non-virtual destructor vtable reset + operator delete at 0x006b2306).
 * 4. Appends this via inline CExoArrayList::Add (asserting exobase.h line 0x77c on count > allocated, doubling capacity or initializing to 16 via Allocate when full).
 * 
 * Compiler Notes:
 * Accessing pArea->m_aEvents directly rather than binding a reference local emits cmp DWORD PTR [eax+0x238], edi followed by lea esi, [eax+0x238], and the non-virtual inline destructor omits a redundant NULL check because pExisting was already dereferenced for m_nEventType.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);
    void DelIndex(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(T elem) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pExoDebug->Assert(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nCount] = elem;
        m_nCount++;
    }
};

class CAreaEffectEvent {
public:
    unsigned char m_pad04[0x14];
    unsigned short m_nEventType;

    virtual void Execute() = 0;
    ~CAreaEffectEvent() {}

    void RegisterInCurrentArea();
};

struct CClientArea {
    unsigned char m_pad000[0x238];
    CExoArrayList<CAreaEffectEvent*> m_aEvents;
};

struct CClientExoApp {
    CClientArea* GetCurrentArea();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
};

extern CGameApp* g_pGameApp;

void CAreaEffectEvent::RegisterInCurrentArea() {
    CClientArea* pArea = g_pGameApp->m_pClientApp->GetCurrentArea();

    for (int i = 0; i < pArea->m_aEvents.m_nCount; i++) {
        CAreaEffectEvent* pExisting = pArea->m_aEvents[i];
        if (pExisting->m_nEventType == m_nEventType) {
            pArea->m_aEvents.DelIndex(i);
            delete pExisting;
        }
    }

    pArea->m_aEvents.Add(this);
}
