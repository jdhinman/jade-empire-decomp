// Function: je_render_005991c0
// Address:  0x005991c0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:04:55.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005991c0
/*
 * Notes:
 * CAurResData::SetData replaces the raw payload buffer owned by an Aurora renderer resource object with a freshly allocated, null-terminated copy of caller-provided bytes.
 * 
 * Parameters: const void* pData (source payload pointer) and int nSize (byte count to copy).
 * 
 * Algorithm: first checks virtual IsReadOnly() (vtable offset +0x34); if true, returns immediately without modifying the resource. Next validates pData != 0 and nSize > 0, returning early otherwise. If m_pBuffer (offset +0x3C) is currently allocated, frees it via delete[] and sets it to null. Allocates a new char[nSize + 1] buffer into m_pBuffer, copies nSize bytes via memcpy (inlined as rep movsd + rep movsb), writes a trailing NUL terminator at m_pBuffer[nSize], and records nSize in m_nSize (offset +0x58).
 * 
 * Under MSVC 7.1 /O2, checking IsReadOnly(), pData, and nSize sequentially shrink-wraps esi, ebp, and edi saves into progressively deeper guards and matches all 43 instructions with zero stack delta.
 */

#include <string.h>

class CAurResData {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30();
    virtual bool IsReadOnly();

    int m_nPad4[14];
    char* m_pBuffer;
    int m_nPad40[6];
    int m_nSize;

    void SetData(const void* pData, int nSize);
};

void CAurResData::SetData(const void* pData, int nSize) {
    if (IsReadOnly()) {
        return;
    }
    if (pData == 0 || nSize <= 0) {
        return;
    }
    if (m_pBuffer != 0) {
        delete[] m_pBuffer;
        m_pBuffer = 0;
    }
    m_pBuffer = new char[nSize + 1];
    memcpy(m_pBuffer, pData, nSize);
    m_pBuffer[nSize] = 0;
    m_nSize = nSize;
}
