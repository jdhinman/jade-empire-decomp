// Function: je_res_0065c070
// Address:  0x0065c070 (485 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:27:27.870Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c070
/*
 * Notes:
 * Role & Subsystem: CExoTextResource::LoadResource (Resource_Scripting.cpp) loads a text-based Aurora resource through CExoResMan, copies it into a null-terminated heap buffer, strips trailing CR/LF characters, and replaces every line terminator with a NUL byte for line-by-line parsing.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CExoTextResource instance with m_pBuffer at +0x00 (char*), m_pBufferEnd at +0x04 (char*), and m_bUnixNewlines at +0x08 (int; 1 if LF-only, 0 if CRLF).
 * - szResRef (const char*): resource name converted via CExoString (12 bytes) and CResRef (16 bytes).
 * - nResType (unsigned short): Aurora resource type ID passed to g_pExoResMan->SetResObject.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates a 0x28-byte CRes via operator new, registers it with g_pExoResMan->SetResObject(CResRef(sName), nResType, pRes) using a scoped CExoString, and calls pRes->Demand() (vtable +0x04).
 * 2. If Demand() fails, cancels the request (vtable +0x18) and calls g_pExoResMan->ReleaseResObject(pRes); if ReleaseResObject returns 0, deletes pRes and returns NULL.
 * 3. Queries pRes->GetSize(), frees any previous m_pBuffer, allocates nSize + 1 bytes via malloc, stores m_pBufferEnd = m_pBuffer + nSize + 1, copies pRes->GetData() with memcpy, and NUL-terminates m_pBuffer[nSize].
 * 4. Strips trailing '\n' and '\r' bytes from the end using a separate nIdx = nSize - 1 counter.
 * 5. Detects line-ending style with strstr(pBuf, "\r\n"), falling back to strchr(pBuf, '\n') and setting m_bUnixNewlines accordingly, then replaces each terminator's leading byte with '\0'.
 * 6. Cancels and releases pRes (deleting it if unowned) and returns m_pBuffer.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 emits C++ EH states for new CRes() (state 0) and the scoped CExoString destructor (state 1), uses rep movsd/movsb for intrinsic memcpy, and places return 0 inside the !ReleaseResObject branch so 0x65c146 has two predecessors.
 */

#include <stdlib.h>
#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* szSource);
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const CExoString& sName);
};

class CRes {
public:
    unsigned char m_pad04[0x24];

    CRes();
    virtual ~CRes();
    virtual int Demand();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void CancelRequest();

    int GetSize();
    void* GetData();
};

class CExoResMan {
public:
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CExoTextResource {
public:
    char* m_pBuffer;
    char* m_pBufferEnd;
    int m_bUnixNewlines;

    char* LoadResource(const char* szResRef, unsigned short nResType);
};

char* CExoTextResource::LoadResource(const char* szResRef, unsigned short nResType) {
    CRes* pRes = new CRes();
    {
        CExoString sName(szResRef);
        g_pExoResMan->SetResObject(CResRef(sName), nResType, pRes);
    }

    if (!pRes->Demand()) {
        pRes->CancelRequest();
        if (!g_pExoResMan->ReleaseResObject(pRes)) {
            delete pRes;
            return 0;
        }
    }

    int nSize = pRes->GetSize();
    if (m_pBuffer != 0) {
        free(m_pBuffer);
    }

    m_pBuffer = (char*)malloc(nSize + 1);
    if (m_pBuffer != 0) {
        m_pBufferEnd = m_pBuffer + nSize + 1;
        memcpy(m_pBuffer, pRes->GetData(), nSize);
        m_pBuffer[nSize] = '\0';

        int nIdx = nSize - 1;
        while (m_pBuffer[nIdx] == '\n' || m_pBuffer[nIdx] == '\r') {
            m_pBuffer[nIdx] = '\0';
            nIdx--;
        }

        char* pBuf = m_pBuffer;
        char* pLineEnd = strstr(pBuf, "\r\n");
        if (pLineEnd == 0) {
            pLineEnd = strchr(pBuf, '\n');
            m_bUnixNewlines = 1;
        } else {
            m_bUnixNewlines = 0;
        }

        while (pLineEnd != 0) {
            *pLineEnd = '\0';
            pLineEnd++;
            if (m_bUnixNewlines != 0) {
                pLineEnd = strchr(pLineEnd, '\n');
            } else {
                pLineEnd = strstr(pLineEnd, "\r\n");
            }
        }
    }

    pRes->CancelRequest();
    if (!g_pExoResMan->ReleaseResObject(pRes)) {
        delete pRes;
    }

    return m_pBuffer;
}
