// Function: je_res_00656fe0
// Address:  0x00656fe0 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:26:38.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656fe0
/*
 * Notes:
 * Subsystem & Purpose: CExoResMan::CancelRequest(CRes* pRes) (je_res_00656fe0, VA 0x00656fe0, 261 bytes, exoresman.cpp / Resource_Scripting subsystem) cancels a pending asynchronous resource read request on a CRes object, closes or destroys the underlying async file handle for fixed BIF or image-table sources, and unlinks the resource from the pending read queue when its request count drops to zero.
 * 
 * Calling Convention & Registers: __thiscall member function with `this` (CExoResMan*) in ECX (saved in EDI) and one stack argument `CRes* pRes` at [esp+0x8] (saved in ESI, callee-cleaned via ret 0x4), returning the remaining request count (`int32_t`) or 0 in EAX. No local frame is allocated; the dead `pRes` stack slot is reused for `CExoLinkedListNode* pPos` during list traversal.
 * 
 * Struct Layout, Callees & Caller: On CRes: +0x06 uint16_t m_nRequests, +0x08 uint32_t m_nID (bits 30..31 encode table type: 0=Fixed/BIF, 3=Image; bits 20..29 encode BIF file index), +0x0c m_nFlags (bitmask 0x14 = Ready 0x04 | AsyncRequested 0x10). On CExoResMan: +0x4c CExoLinkedListRes m_lToBeRead (head node+0x8 = CRes*), +0x5c CExoAsyncFile* m_pAsyncFile. On CExoKeyTable: +0x4c CExoPackedFile** m_ppPackedFiles (virtual CloseAsyncFile at vtable +0x0c). Calls CExoDebug::WriteToErrorFile (line 0x7cb), CExoResMan::GetTable (0x00655c70), CExoAsyncFile::~CExoAsyncFile (0x0065b670) + operator delete (0x006b2306), CExoLinkedList::GetNext (0x00654bc0), and CExoLinkedList::Remove (0x00654c40). Called by CRes::CancelRequest (je_res_00657890).
 * 
 * Edge Cases & Invariants: Rejects null pRes silently, logs an error if neither Ready nor Requested flag (0x14) is set, and guards against underflow on uint16_t m_nRequests before decrementing. When pRes is still queued in m_lToBeRead, m_nRequests is decremented a second time and clamped to 0 before removing the node; note m_pAsyncFile is deleted when type==3 and m_nRequests==0 without nulling.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /G7, wrapping the post-GetTable body in `if (pKeyTable) { ... return pRes->m_nRequests; } return 0;` (rather than `if (!pKeyTable) return 0;`) alters early-exit merging so VC7.1 schedules `pop edi` ahead of `mov WORD PTR [esi+0x6], 0x0` at L21, achieving a 100% 92/92 instruction match.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteToErrorFile(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoPackedFile {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void CloseAsyncFile();
};

struct CExoKeyTable {
    uint8_t m_pad00[0x4c];
    CExoPackedFile** m_ppPackedFiles;
};

struct CExoAsyncFile {
    ~CExoAsyncFile();
};

struct CRes {
    uint8_t m_pad00[0x6];
    uint16_t m_nRequests;
    uint32_t m_nID;
    uint8_t m_nFlags;
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CRes* m_pObject;
};

struct CExoLinkedListRes {
    CExoLinkedListNode* m_pHead;

    inline CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    inline CRes* GetHead() { return m_pHead ? m_pHead->m_pObject : 0; }
    CRes* GetNext(CExoLinkedListNode*& rpPos);
    void Remove(CExoLinkedListNode* pPos);
};

struct CExoResMan {
    uint8_t m_pad00[0x4c];
    CExoLinkedListRes m_lToBeRead;
    uint8_t m_pad50[0xc];
    CExoAsyncFile* m_pAsyncFile;

    CExoKeyTable* GetTable(CRes* pRes);
    int32_t CancelRequest(CRes* pRes);
};

int32_t CExoResMan::CancelRequest(CRes* pRes) {
    if (!pRes) {
        return 0;
    }
    if (!(pRes->m_nFlags & 0x14)) {
        g_pExoBase->m_pDebug->WriteToErrorFile(
            0x7cb,
            ".\exoresman.cpp",
            "CExoResMan::CancelRequest(): The resource was not requested.");
        return 0;
    }
    if (pRes->m_nRequests <= 0) {
        pRes->m_nRequests = 0;
        return 0;
    }
    pRes->m_nRequests--;

    CExoKeyTable* pKeyTable = GetTable(pRes);
    if (pKeyTable) {
        switch (pRes->m_nID >> 30) {
            case 0: {
                uint32_t nBifIndex = (pRes->m_nID >> 20) & 0x3ff;
                pKeyTable->m_ppPackedFiles[nBifIndex]->CloseAsyncFile();
                break;
            }
            case 3: {
                if (m_pAsyncFile && pRes->m_nRequests == 0) {
                    delete m_pAsyncFile;
                }
                break;
            }
        }

        CExoLinkedListNode* pPos = m_lToBeRead.GetHeadPos();
        CRes* pCur = m_lToBeRead.GetHead();
        while (pCur) {
            if (pCur == pRes) {
                pRes->m_nRequests--;
                if (pRes->m_nRequests <= 0) {
                    pRes->m_nRequests = 0;
                    m_lToBeRead.Remove(pPos);
                }
                return pRes->m_nRequests;
            }
            pCur = m_lToBeRead.GetNext(pPos);
        }

        return pRes->m_nRequests;
    }
    return 0;
}
