// Function: je_res_006570f0
// Address:  0x006570f0 (1095 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:07.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006570f0
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method CExoResMan::Demand(CRes *pRes) (VA 0x006570F0, 1095 bytes, ret 0x4, local_frame=0x64 with /GS stack cookie and /EHsc SEH frame). Synchronously demands and returns the resource data buffer (`pRes->m_pResource` at CRes+0x10) for a given CRes handle. Struct layouts: CRes has vtable (+0x00, slot +0x14 = OnResourceServiced), uint16_t m_nDemands (+0x04), uint16_t m_nRequests (+0x06), uint32_t m_nID (+0x08; bits 30..31 encode table type 0=Fixed/BIF, 1=Encapsulated/ERF, 2=Directory, 3=Image; bits 20..29 encode BIF index), uint32_t m_nFlags (+0x0c; bit 0x4=Ready, bit 0x10=AsyncRequested), and void* m_pResource (+0x10). CExoResMan holds CResLinkedList m_lstAsyncRes (+0x4c, head node+0x8 = CRes*), CRes* m_pAsyncRes (+0x58), and CExoAsyncFile* m_pAsyncFile (+0x5c); CKeyTable holds CExoResFile** m_ppResFiles at +0x4c (vtable +0x04 = AddRefFile, +0x0c = CloseAsyncFile). Fast path: rejects null pRes or m_nID == 0xFFFFFFFF; if Ready (0x4) and m_pResource is non-null, increments m_nDemands (adding a file ref for type 1 when m_nDemands == 0) and returns m_pResource, otherwise asserts at line 0x843 and falls through. Async path: if Requested (0x10), logs at line 0x84a, returns m_pResource early if m_pAsyncFile is null, asserts at line 0x851 if pRes != m_pAsyncRes, polls IsAsyncReadComplete(0) with Sleep(5), transitions flags (~0x10 | 0x4), closes or deletes the async file by source type, promotes m_nRequests to m_nDemands, invokes OnResourceServiced(), pops m_lstAsyncRes, advances m_pAsyncRes to the new list head (note: returns m_pAsyncRes->m_pResource when serviced, or NULL if unserviced; asserts at line 0x8a9 and falls through to synchronous load if m_pResource was null). Synchronous path: dispatches on (m_nID >> 30) to the four DemandFrom* helpers (default returns NULL), optionally logs to g_pDemandLogFile via fprintf or logs 2DA loads (nType == 0x7e1) via five 12-byte CResLogString temporaries constructed via implicit const char* conversion and passed to an inlined CExoDebugLogger::WriteLogString wrapper (triggering SEH states 0..4 and evaluating m_pLogger into ebp before CStr()), then updates m_nDemands and returns m_pResource. MSVC 7.1 /G7 coalesces nType into the dead pRes stack slot (+0x8), emits add WORD PTR [edi+0x4], 1, and shrink-wraps push ebx past the Ready fast-path.
 */

#include "je_common.h"
#include <string.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);
extern "C" int __cdecl fprintf(void *stream, const char *fmt, ...);

struct CResLogString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CResLogString(const char *szSource);
    ~CResLogString();
    CResLogString operator+(const CResLogString &rhs) const;
    const char *CStr() const;
};

struct CExoDebugLogger {
    void Report(int32_t line, const char *file, const char *expr);
    void __cdecl LogMessage(const char *fmt, ...);
    __forceinline void WriteLogString(const CResLogString &sMsg) {
        LogMessage(sMsg.CStr());
    }
};

struct CExoDebugSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    CExoDebugLogger *m_pLogger;
};

struct CResRefEntry {
    char m_resRef[16];

    void Clear() {
        memset(m_resRef, 0, 16);
    }
    void GetResRefStr(char *szOut) const;
    const char *GetResRefCStr() const;
};

struct CExoResFile {
    virtual void Destruct();
    virtual void AddRefFile();
    virtual void CloseFile();
    virtual void CloseAsyncFile();
};

struct CKeyTable {
    uint32_t m_pad[0x4c / 4];
    CExoResFile **m_ppResFiles;
};

struct CExoAsyncFile {
    ~CExoAsyncFile();
    int32_t IsAsyncReadComplete(int32_t bWait);
};

struct CRes {
    virtual void Destruct();
    virtual void CancelRequest();
    virtual void GetData();
    virtual void GetSize();
    virtual void OnResourceFreed();
    virtual int32_t OnResourceServiced();

    uint16_t m_nDemands;
    uint16_t m_nRequests;
    uint32_t m_nID;
    uint32_t m_nFlags;
    void *m_pResource;

    void GetResRefAndType(CResRefEntry *pResRef, uint16_t *pType);
};

struct CResListNode {
    CResListNode *m_pPrev;
    CResListNode *m_pNext;
    CRes *m_pObject;
};

struct CResLinkedList {
    CResListNode *m_pHead;
    CResListNode *m_pTail;
    uint32_t m_nCount;

    void RemoveHead();
    CRes *GetHead() const {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pObject;
    }
};

struct CResTypeTable {
    CResLogString *GetExtFromType(uint16_t nType);
};

extern CExoDebugSystem *g_pDebugSystem;
extern const char g_szSourceFile[];
extern const char g_szAsyncWarning[];
extern const char g_szAsyncMismatch[];
extern void *g_pDemandLogFile;
extern CResTypeTable *g_pResTypeTable;
extern const char g_szDemandLogFmt[];
extern const char g_sz2daLogPrefix[];
extern const char g_sz2daLogSuffix[];

struct CExoResMan {
    uint32_t m_pad00[0x4c / 4];
    CResLinkedList m_lstAsyncRes;
    CRes *m_pAsyncRes;
    CExoAsyncFile *m_pAsyncFile;

    CKeyTable *GetKeyTable(CRes *pRes);
    int32_t DemandFromFixed(CRes *pRes, int32_t bAsync);
    int32_t DemandFromEncap(CRes *pRes, int32_t bAsync);
    int32_t DemandFromDir(CRes *pRes, int32_t bAsync);
    int32_t DemandFromImage(CRes *pRes, int32_t bAsync);

    void *sub_006570f0(CRes *pRes);
};

void *CExoResMan::sub_006570f0(CRes *pRes) {
    if (pRes == 0) {
        return 0;
    }
    if (pRes->m_nID == 0xffffffff) {
        return 0;
    }

    if (pRes->m_nFlags & 0x4) {
        if (pRes->m_pResource != 0) {
            if ((pRes->m_nID & 0xc0000000) == 0x40000000 && pRes->m_nDemands == 0) {
                GetKeyTable(pRes)->m_ppResFiles[0]->AddRefFile();
            }
            pRes->m_nDemands++;
            return pRes->m_pResource;
        }
        g_pDebugSystem->m_pLogger->Report(0x843, g_szSourceFile, 0);
    }

    if (pRes->m_nFlags & 0x10) {
        g_pDebugSystem->m_pLogger->Report(0x84a, g_szSourceFile, g_szAsyncWarning);
        if (m_pAsyncFile == 0) {
            return pRes->m_pResource;
        }
        if (pRes != m_pAsyncRes) {
            g_pDebugSystem->m_pLogger->Report(0x851, g_szSourceFile, g_szAsyncMismatch);
        }
        while (!m_pAsyncFile->IsAsyncReadComplete(0)) {
            Sleep(5);
        }
        m_pAsyncRes->m_nFlags &= ~0x10;
        m_pAsyncRes->m_nFlags |= 0x4;

        CKeyTable *pTable = GetKeyTable(m_pAsyncRes);
        if (pTable != 0) {
            switch (m_pAsyncRes->m_nID >> 30) {
            case 2:
            case 3:
                delete m_pAsyncFile;
                break;
            case 1:
                pTable->m_ppResFiles[0]->CloseAsyncFile();
                break;
            case 0:
                pTable->m_ppResFiles[(m_pAsyncRes->m_nID >> 20) & 0x3ff]->CloseAsyncFile();
                break;
            }
            if (m_pAsyncRes->m_pResource != 0) {
                m_pAsyncRes->m_nDemands = m_pAsyncRes->m_nRequests;
                m_pAsyncRes->m_nRequests = 0;
                int32_t bServiced = m_pAsyncRes->OnResourceServiced();
                m_lstAsyncRes.RemoveHead();
                if (m_lstAsyncRes.m_pHead == 0) {
                    m_pAsyncRes = 0;
                    m_pAsyncFile = 0;
                }
                m_pAsyncRes = m_lstAsyncRes.GetHead();
                if (!bServiced) {
                    return 0;
                }
                return m_pAsyncRes->m_pResource;
            }
            g_pDebugSystem->m_pLogger->Report(0x8a9, g_szSourceFile, 0);
        } else {
            return 0;
        }
    }

    int32_t nLoaded;
    switch (pRes->m_nID >> 30) {
    case 0:
        nLoaded = DemandFromFixed(pRes, 0);
        break;
    case 1:
        nLoaded = DemandFromEncap(pRes, 0);
        break;
    case 2:
        nLoaded = DemandFromDir(pRes, 0);
        break;
    case 3:
        nLoaded = DemandFromImage(pRes, 0);
        break;
    default:
        return 0;
    }
    if (nLoaded) {
        CResRefEntry cResRef;
        uint16_t nType;
        if (g_pDemandLogFile != 0) {
            cResRef.Clear();
            pRes->GetResRefAndType(&cResRef, &nType);
            char szResRef[17];
            cResRef.GetResRefStr(szResRef);
            fprintf(g_pDemandLogFile, g_szDemandLogFmt, szResRef, g_pResTypeTable->GetExtFromType(nType)->CStr());
        } else {
            cResRef.Clear();
            pRes->GetResRefAndType(&cResRef, &nType);
            if (nType == 0x7e1) {
                g_pDebugSystem->m_pLogger->WriteLogString(
                    CResLogString(g_sz2daLogPrefix) + cResRef.GetResRefCStr() + g_sz2daLogSuffix
                );
            }
        }

        if ((pRes->m_nID & 0xc0000000) == 0x40000000 && pRes->m_nDemands == 0) {
            GetKeyTable(pRes)->m_ppResFiles[0]->AddRefFile();
        }
        pRes->m_nDemands++;
        return pRes->m_pResource;
    }
    return 0;
}
