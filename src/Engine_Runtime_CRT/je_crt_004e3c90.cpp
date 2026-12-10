// Function: je_crt_004e3c90
// Address:  0x004e3c90 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:17:54.793Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3c90
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine audio/modal state manager (`CModalStateManager::SilenceConflictingState` in `Engine_Runtime_CRT.cpp`). Walks an embedded `CExoLinkedList` of active modal state entries to locate the first active, unsuppressed entry matching the incoming entry's category (excluding category `3`) and stops its attached audio handle.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CModalStateManager*` in `ecx`; `pIncoming` (`CActiveModalState*`) on stack (`ret 0x4`).
 * - `+0x04` (`m_oStateList`, `CExoLinkedList`): `+0x08` = `m_pHead` (`CExoLinkedListNode*` whose payload pointer `m_pData` sits at node `+0x08`), advanced via `GetNext(CExoLinkedListNode**)` (`0x654c00`).
 * - `CActiveModalState`: `+0x6c` (`m_bSuppressed`, `int`), `+0x84` (`m_bIsActive`, `unsigned char`), `+0x85` (`m_nCategory`, `unsigned char`), `+0x88` (`m_pAttachedAudio`, `int`/pointer), stopped via `StopModalAudio()` (`0x511d80`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes iterator `pNode = m_oStateList.m_pHead` and `pCur = m_oStateList.GetHead()`.
 * 2. While `pNode != 0`:
 *    - Tests `pIncoming->m_nCategory != 3`, `pIncoming->m_nCategory == pCur->m_nCategory`, `pIncoming != pCur`, `pCur->m_bIsActive != 0`, and `pCur->m_bSuppressed == 0`.
 *    - On the first match, if `pCur->m_pAttachedAudio != 0`, calls `pCur->StopModalAudio()` and immediately returns.
 *    - Otherwise advances via `pCur = m_oStateList.GetNext(&pNode)`.
 * 
 * Modding & Codegen Notes:
 * Category `3` entries are exempt from mutual exclusion so layered/concurrent audio states do not interrupt each other. MSVC 7.1 caches `pIncoming` in `edi` (shrink-wrapped inside `pNode != 0`) and stores the list iterator node pointer in a 4-byte stack slot (`push ecx`).
 */

class CActiveModalState {
public:
    unsigned char m_pad00[0x6C];
    int m_bSuppressed;
    unsigned char m_pad70[0x14];
    unsigned char m_bIsActive;
    unsigned char m_nCategory;
    unsigned char m_pad86[2];
    int m_pAttachedAudio;

    void StopModalAudio();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CActiveModalState* m_pData;
};

class CExoLinkedList {
public:
    int m_nCount;
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;

    CActiveModalState* GetHead() {
        if (!m_pHead) {
            return 0;
        }
        return m_pHead->m_pData;
    }
    CExoLinkedListNode* GetHeadPos() {
        return m_pHead;
    }
    CActiveModalState* GetNext(CExoLinkedListNode** ppPos);
};

class CModalStateManager {
public:
    unsigned char m_pad00[4];
    CExoLinkedList m_oStateList;

    void SilenceConflictingState(CActiveModalState* pIncoming);
};

void CModalStateManager::SilenceConflictingState(CActiveModalState* pIncoming) {
    CExoLinkedListNode* pNode = m_oStateList.GetHeadPos();
    CActiveModalState* pCur = m_oStateList.GetHead();
    while (pNode != 0) {
        if (pIncoming->m_nCategory != 3 &&
            pIncoming->m_nCategory == pCur->m_nCategory &&
            pIncoming != pCur &&
            pCur->m_bIsActive != 0 &&
            pCur->m_bSuppressed == 0) {
            if (pCur->m_pAttachedAudio != 0) {
                pCur->StopModalAudio();
            }
            return;
        }
        pCur = m_oStateList.GetNext(&pNode);
    }
}
