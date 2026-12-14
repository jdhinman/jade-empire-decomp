// Function: je_render_005d9ef0
// Address:  0x005d9ef0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:32:23.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9ef0
/*
 * Notes:
 * CAsyncTextureHandle::CAsyncTextureHandle (0x005d9ef0, 155 bytes) constructs an asynchronous texture resource handle, registering its resource name in the global async resource table (or zero-initializing when NULL), resetting reference/request state, and appending itself to the global handle registry array.
 * 
 * Parameters & Key Fields:
 * - this (CAsyncTextureHandle*): 0x24-byte handle object with:
 *   - m_nListIndex (+0x00, int): Index assigned upon insertion into g_AsyncHandleList.
 *   - m_nRefCount (+0x04, int): Cleared to 0.
 *   - m_szResRef (+0x08, char[16]): 16-byte null-terminated resource name buffer.
 *   - m_nRequestId (+0x18, int): Cleared to 0.
 *   - m_nSlotId (+0x1c, int): Slot index returned by RegisterResourceName (0x00647890), or -1 if szName is NULL.
 *   - m_pResource (+0x20, void*): Cleared to NULL.
 * - szName (const char*): Optional resource name to register and copy (truncated to 15 chars plus null terminator).
 * - g_AsyncHandleList (0x0079be50): Global CExoArrayList-style dynamic array (m_pElements at +0x0, m_nCount at +0x4, m_nAllocated at +0x8) growing via Allocate(m_nAllocated ? m_nAllocated * 2 : 8) (0x00648350).
 * - g_AsyncResourceTable (0x0079be60): Global resource name table.
 * 
 * Algorithm & Side Effects:
 * 1. If szName is NULL, sets m_nSlotId = -1 and zeroes m_szResRef (16 bytes); otherwise registers szName, copies up to 16 bytes via strncpy (0x006b2db0), and forces m_szResRef[15] = '\0'.
 * 2. Zeroes m_nRefCount, m_nRequestId, and m_pResource, records m_nListIndex = g_AsyncHandleList.m_nCount, and appends this to g_AsyncHandleList.
 * 3. Returns this in eax.
 */

#include "je_common.h"
#include <string.h>

class CAsyncResourceTable {
public:
    int RegisterResourceName(const char* szName);
};

class CAsyncTextureHandle;

class CAsyncHandleList {
public:
    CAsyncTextureHandle** m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);
    void Add(CAsyncTextureHandle* pHandle) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount] = pHandle;
        m_nCount += 1;
    }
};

extern CAsyncHandleList g_AsyncHandleList;
extern CAsyncResourceTable g_AsyncResourceTable;

class CAsyncTextureHandle {
public:
    int m_nListIndex;
    int m_nRefCount;
    char m_szResRef[16];
    int m_nRequestId;
    int m_nSlotId;
    void* m_pResource;

    CAsyncTextureHandle(const char* szName);
};

CAsyncTextureHandle::CAsyncTextureHandle(const char* szName) {
    if (szName == 0) {
        m_nSlotId = -1;
        memset(m_szResRef, 0, 16);
    } else {
        m_nSlotId = g_AsyncResourceTable.RegisterResourceName(szName);
        strncpy(m_szResRef, szName, 16);
        m_szResRef[15] = '\0';
    }
    m_nRefCount = 0;
    m_nRequestId = 0;
    m_pResource = 0;
    m_nListIndex = g_AsyncHandleList.m_nCount;
    g_AsyncHandleList.Add(this);
}
