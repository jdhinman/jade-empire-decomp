// Function: je_render_0060c720
// Address:  0x0060c720 (328 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:25:00.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c720
/*
 * Notes:
 * CAuroraObject::DispatchEvent(const char* szEventName, void* pEventData) (VA 0x0060c720, 328 bytes) dispatches a named event to all matching registered callbacks on an Aurora renderer object while safely handling reentrant callback mutation or object destruction.
 * 
 * On entry, it constructs an RAII CAuroraSafePtr stack guard initialized with this under an SEH unwind frame (state 0). If this is non-null, the guard registers its stack address in this->m_arrSafePtrs at offset +0x004 (elements at +0x004, count at +0x008, capacity at +0x00c), growing capacity via Allocate(capacity ? capacity * 2 : 8) (0x0041fe86) when full.
 * 
 * Dispatch executes in two reverse passes over m_arrCallbacks at offset +0x214 (elements at +0x214, count at +0x218). Pass 1 sets the m_bPending byte (+0x2d) to 1 on every registered CAuroraCallback. Pass 2 iterates backward from count - 1 down to 0: for each callback with m_bPending set, it clears m_bPending and checks whether m_szEventName[0] (+0x00) is '\0', '*', or matches szEventName via _stricmp (0x006b56cc). On match, it invokes m_pfnCallback(this, szEventName, m_pUserData, pEventData) (+0x20, user data +0x24, __cdecl). After each callback, if guard.m_pObject was nulled (the object was destroyed during the callback), it returns immediately; otherwise it clamps the loop index to m_arrCallbacks.m_nNum in case callbacks were removed. On normal exit, ~CAuroraSafePtr removes the guard from m_arrSafePtrs by linear scan and leftward shift.
 */

#include "je_common.h"

extern "C" int32_t __cdecl _stricmp(const char* s1, const char* s2);

class CAuroraObject;
class CAuroraSafePtr;

typedef void (__cdecl *AuroraCallbackFn)(CAuroraObject* pObject, const char* szEventName, void* pUserData, void* pEventData);

struct CAuroraCallback {
    char m_szEventName[32];         // 0x00
    AuroraCallbackFn m_pfnCallback; // 0x20
    void* m_pUserData;              // 0x24
    uint8_t m_pad28[5];             // 0x28 .. 0x2d
    uint8_t m_bPending;             // 0x2d
};

template <class T>
class CAuroraPointerArray {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);

    void Add(T elem) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }

    int32_t IndexOf(T elem) {
        for (int32_t i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void Remove(T elem) {
        int32_t nIndex = IndexOf(elem);
        m_nNum--;
        for (int32_t i = nIndex; i < m_nNum; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

class CAuroraObject {
public:
    uint32_t m_nHeader;                                   // 0x000
    CAuroraPointerArray<CAuroraSafePtr*> m_arrSafePtrs;   // 0x004 .. 0x010
    uint8_t m_pad010[0x204];                              // 0x010 .. 0x214
    CAuroraPointerArray<CAuroraCallback*> m_arrCallbacks; // 0x214 .. 0x220

    void DispatchEvent(const char* szEventName, void* pEventData);
};

class CAuroraSafePtr {
public:
    CAuroraObject* m_pObject;

    CAuroraSafePtr(CAuroraObject* pObject) {
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->m_arrSafePtrs.Add(this);
        }
    }

    ~CAuroraSafePtr() {
        if (m_pObject) {
            m_pObject->m_arrSafePtrs.Remove(this);
        }
    }
};

void CAuroraObject::DispatchEvent(const char* szEventName, void* pEventData) {
    CAuroraSafePtr guard(this);

    for (int32_t i = m_arrCallbacks.m_nNum - 1; i >= 0; --i) {
        m_arrCallbacks.m_pElements[i]->m_bPending = 1;
    }

    for (int32_t j = m_arrCallbacks.m_nNum - 1; j >= 0; --j) {
        CAuroraCallback* pCb = m_arrCallbacks.m_pElements[j];
        if (pCb->m_bPending) {
            pCb->m_bPending = 0;
            if (pCb->m_szEventName[0] == '\0' ||
                pCb->m_szEventName[0] == '*' ||
                _stricmp(pCb->m_szEventName, szEventName) == 0) {
                pCb->m_pfnCallback(this, szEventName, pCb->m_pUserData, pEventData);
                if (!guard.m_pObject) {
                    return;
                }
                if (j > m_arrCallbacks.m_nNum) {
                    j = m_arrCallbacks.m_nNum;
                }
            }
        }
    }
}
