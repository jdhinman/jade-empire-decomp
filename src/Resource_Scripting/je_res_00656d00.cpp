// Function: je_res_00656d00
// Address:  0x00656d00 (732 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:27:59.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656d00
/*
 * Notes:
 * Subsystem & Role:
 * CExoResMan::AddKeyTable (exoresman.cpp) registers or refreshes a resource key table (KEY/BIF, directory, ERF/MOD, or RIM archive) inside the Aurora Engine resource manager CExoResMan.
 * 
 * Parameters & Key Offsets:
 * - this (CExoResMan*, ecx): holds four CExoLinkedList<CExoKeyTable> lists at +0x10 (fixed KEY tables, type 1), +0x1c (directory tables, type 2), +0x28 (encapsulated ERF tables, type 3), and +0x34 (RIM tables, type 4), each 12 bytes (head, tail, count).
 * - sName (const CExoString&): archive or directory path identifier matched against CExoKeyTable::m_sName (+0x2c).
 * - nType (unsigned long): table category 1..4 selecting the target list and top-nibble ID mask (0x00000000, 0x80000000, 0x40000000, or 0x20000000); type 2 also sets the bUseFlag boolean to 1.
 * - pKeyData, nPriority (stored to CExoKeyTable::m_nPriority at +0x14), nArg5, nArg6: passed through to RebuildTable or BuildNewTable.
 * 
 * Algorithm & Side Effects:
 * 1. Dispatches nType via a 4-way jump table; any invalid type logs a debug warning at .\exoresman.cpp line 1809 (0x711) and returns 0.
 * 2. Walks the selected linked list checking whether an entry with matching m_sName already exists. If found, calls RebuildTable(pKeyData, nArg5); for RIM tables (mask 0x20000000), if m_nKeyCount (+0x4c) is zero after rebuilding, removes and deletes the table, logs "Tried to load Empty Rim or Other RIM error occured" at line 1858 (0x742), and returns 0; otherwise returns 1.
 * 3. While scanning existing tables, records each entry's low 28-bit ID (m_nTableID & 0x0fffffff at +0x44) into a 64-bit bitset (unsigned long nUsedIds[2]) and increments nCount. If nCount >= 63, formats an assert message into a 256-byte buffer, calls CExoDebug::Assert at line 1894 (0x766), and returns 0.
 * 4. Finds the lowest unused ID in 0..63, ORs in the category mask, allocates a new CExoKeyTable (0x50 bytes) via operator new, inserts it at the tail for RIMs (nType == 4) or head for other types, calls BuildNewTable, sets m_nPriority, and cleans up on failure.
 * 
 * Compiler Codegen Notes:
 * The 256-byte char szMsg[256] buffer triggers /GS stack cookie placement at the top of the 0x118-byte frame, while `new CExoKeyTable()` emits a single-state SEH unwind frame guarding operator new against constructor exceptions. Placing nCount++ before setting the nUsedIds bit reproduces MSVC 7.1's exact add edi, 1 / or [eax], edx scheduling.
 */

#include <stdio.h>

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;

    int operator==(const CExoString& sOther) const;
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
    void Warning(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoKeyTable {
    unsigned char m_pad00[0x14];
    int m_nPriority;                    // +0x14
    unsigned char m_pad18[0x14];
    CExoString m_sName;                 // +0x2c
    unsigned char m_pad34[0x10];
    unsigned long m_nTableID;           // +0x44
    unsigned char m_pad48[0x04];
    unsigned long m_nKeyCount;          // +0x4c

    CExoKeyTable();
    ~CExoKeyTable();

    void RebuildTable(unsigned char* pKeyData, int nArg5);
    int BuildNewTable(unsigned long nType, const CExoString& sName, unsigned long nTableID,
                      int bUseFlag, unsigned char* pKeyData, int nArg5, int nArg6);
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CExoKeyTable* m_pObject;
};

struct CExoLinkedListKeyTable {
    CExoLinkedListNode* m_pHead;        // +0x00
    CExoLinkedListNode* m_pTail;        // +0x04
    unsigned long m_nCount;             // +0x08

    CExoKeyTable* GetAtPos(CExoLinkedListNode* pPos);
    CExoKeyTable* GetNext(CExoLinkedListNode*& pPos);
    CExoKeyTable* Remove(CExoLinkedListNode* pPos);
    CExoLinkedListNode* AddTail(CExoKeyTable* pObject);
    CExoLinkedListNode* AddHead(CExoKeyTable* pObject);
};

struct CExoResMan {
    unsigned char m_pad00[0x10];
    CExoLinkedListKeyTable m_lstFixedKeyTables;     // +0x10
    CExoLinkedListKeyTable m_lstDirectoryKeyTables; // +0x1c
    CExoLinkedListKeyTable m_lstEncapsulatedTables; // +0x28
    CExoLinkedListKeyTable m_lstRimKeyTables;       // +0x34

    int AddKeyTable(const CExoString& sName, unsigned long nType, unsigned char* pKeyData,
                    int nPriority, int nArg5, int nArg6);
};

int CExoResMan::AddKeyTable(const CExoString& sName, unsigned long nType, unsigned char* pKeyData,
                            int nPriority, int nArg5, int nArg6) {
    unsigned long nTableID = 0;
    int bUseFlag = 0;
    CExoLinkedListKeyTable* pList;
    unsigned long nTableTypeMask;

    switch (nType) {
    case 1:
        pList = &m_lstFixedKeyTables;
        nTableTypeMask = 0x00000000;
        break;
    case 2:
        pList = &m_lstDirectoryKeyTables;
        nTableTypeMask = 0x80000000;
        bUseFlag = 1;
        break;
    case 3:
        pList = &m_lstEncapsulatedTables;
        nTableTypeMask = 0x40000000;
        break;
    case 4:
        pList = &m_lstRimKeyTables;
        nTableTypeMask = 0x20000000;
        break;
    default:
        g_pExoBase->m_pDebug->Warning(0x711, ".\\exoresman.cpp", 0);
        return 0;
    }

    unsigned long nUsedIds[2];
    nUsedIds[0] = 0;
    nUsedIds[1] = 0;
    unsigned int nCount = 0;

    CExoLinkedListNode* pPos = pList->m_pHead;
    if (pPos != 0) {
        CExoKeyTable* pTable = pList->GetAtPos(pPos);
        while (pPos != 0) {
            if (pTable != 0) {
                if (pTable->m_sName == sName) {
                    pTable->RebuildTable(pKeyData, nArg5);
                    if (nTableTypeMask == 0x20000000 && pTable->m_nKeyCount == 0) {
                        pList->Remove(pPos);
                        delete pTable;
                        g_pExoBase->m_pDebug->Warning(0x742, ".\\exoresman.cpp",
                                                      "Tried to load Empty Rim or Other RIM error occured");
                        return 0;
                    }
                    return 1;
                }
                unsigned long nId = pTable->m_nTableID & 0x0fffffff;
                nCount++;
                nUsedIds[nId >> 5] |= (1 << (nId & 0x1f));
            }
            pTable = pList->GetNext(pPos);
        }
        if (nCount >= 63) {
            char szMsg[256];
            sprintf(szMsg, "ASSERT CExoResMan::AddKeyTable MaxID:64 CurrID:%i", nCount);
            g_pExoBase->m_pDebug->Assert(0x766, ".\\exoresman.cpp", szMsg);
            return 0;
        }
    }

    for (int i = 0; i < 64; i++) {
        if ((nUsedIds[i >> 5] & (1 << (i & 31))) == 0) {
            nTableID = i;
            break;
        }
    }
    nTableID |= nTableTypeMask;

    CExoKeyTable* pNewTable = new CExoKeyTable();
    CExoLinkedListNode* pNewPos;
    if (nType == 4) {
        pNewPos = pList->AddTail(pNewTable);
    } else {
        pNewPos = pList->AddHead(pNewTable);
    }

    int bResult = pNewTable->BuildNewTable(nType, sName, nTableID, bUseFlag, pKeyData, nArg5, nArg6);
    pNewTable->m_nPriority = nPriority;
    if (!bResult) {
        pList->Remove(pNewPos);
        delete pNewTable;
    }
    return bResult;
}
