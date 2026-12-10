// Function: je_crt_0051abe0
// Address:  0x0051abe0 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:27:19.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051abe0
/*
 * Notes:
 * CEventDispatcher::RemoveListener (0x0051ABE0) unregisters a listener target from the event dispatcher's bucket array for either a specific event ID or the wildcard event ID (g_nAnyEventId), destroying and removing any event bucket whose listener count drops to zero.
 * 
 * Parameters (thiscall):
 * - this (ECX): CEventDispatcher* dispatcher instance holding `CEventBucketArray m_aBuckets` at +0x04.
 * - pListener ([esp+4]): void* target listener pointer to remove.
 * - nEventId ([esp+8]): uint32_t event ID filter, or `g_nAnyEventId` (0x0075B394, initialized to 0xFFFFFFFF) to search all buckets.
 * 
 * Key Structure Offsets:
 * - CEventDispatcher + 0x04: CEventBucketArray m_aBuckets (`m_nNumElements` at +0x04, `m_nArraySize` at +0x08, `m_pElements` at +0x0C; `RemoveAt` at 0x0057EBE0).
 * - CEventBucket: virtual destructor at vtable +0x00, `uint32_t m_nEventId` at +0x04, `int32_t m_nListenerCount` at +0x0C, and `int32_t RemoveTarget(void*)` at 0x0051B1B0.
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots `int32_t nCount = m_aBuckets.m_nNumElements` and iterates `i = 0 .. nCount - 1`.
 * 2. For each bucket matching `nEventId == g_nAnyEventId || m_aBuckets[i]->m_nEventId == nEventId`, calls `m_aBuckets[i]->RemoveTarget(pListener)`.
 * 3. On the first bucket from which the target was removed (non-zero return), checks `m_aBuckets[i]->m_nListenerCount == 0`: if empty, deletes the bucket via its virtual deleting destructor and removes slot `i` via `m_aBuckets.RemoveAt(i)`.
 * 4. Returns immediately after removing the first matching listener entry.
 * 
 * Compiler Codegen Notes:
 * Inlining `CEventBucketArray::operator[]` (`__forceinline`) reproduces all four bounds-check assertions against `../commoninclude\exobase.h` line 0x72B while snapshotting `nCount` into `ebx` before the loop matches the exact `cmp esi, ebx` loop condition.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_nAnyEventId;

class CEventBucket {
public:
    virtual ~CEventBucket();

    uint32_t m_nEventId;
    uint32_t m_nField08;
    int32_t m_nListenerCount;

    int32_t RemoveTarget(void* pTarget);
};

class CEventBucketArray {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    CEventBucket** m_pElements;

    CEventBucket*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int32_t nIndex);
};

class CEventDispatcher {
public:
    uint32_t m_nField00;
    CEventBucketArray m_aBuckets;

    void RemoveListener(void* pListener, uint32_t nEventId);
};

void CEventDispatcher::RemoveListener(void* pListener, uint32_t nEventId) {
    int32_t nCount = m_aBuckets.m_nNumElements;
    for (int32_t i = 0; i < nCount; ++i) {
        if (nEventId == g_nAnyEventId || m_aBuckets[i]->m_nEventId == nEventId) {
            if (m_aBuckets[i]->RemoveTarget(pListener)) {
                if (m_aBuckets[i]->m_nListenerCount == 0) {
                    delete m_aBuckets[i];
                    m_aBuckets.RemoveAt(i);
                }
                return;
            }
        }
    }
}
