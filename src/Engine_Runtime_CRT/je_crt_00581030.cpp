// Function: je_crt_00581030
// Address:  0x00581030 (560 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:11:30.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00581030
/*
 * Notes:
 * Purpose: sub_00581030 is a __thiscall serialization method on a CExoArrayList-like container (m_nNum at +0x0, m_nArraySize at +0x4, EntryItem** m_pElement at +0x8) that exports all array entries into a BioWare GFF file on disk. It allocates a 0xa0-byte CResGFF instance with virtual destructor (vtable slot 0 scalar deleting destructor called on cleanup), initializes a top-level CResStruct (4 bytes, m_nID = -1) via CreateGFFFile with an implicitly constructed 12-byte ExoString temporary, and attaches a CResList (8 bytes, two int32_t fields initialized to -1) via AddList. For each entry i in [0, m_nNum), it appends a child CResStruct via AddStructToList(structID = 0) and writes two fields: the entry payload at offset +0x0 (passed by reference/pointer) and a 32-bit field at EntryItem+0x14. Each indexed access runs an inlined bounds check (i < 0 || i >= m_nNum) invoking the global assert handler at (*g_pAssertSystem)+0x8 with line number 0x72b. After the loop, it constructs a 12-byte filename string, formats it using the __cdecl variadic Format method with pCtx->GetBaseName(), and calls WriteGFFFile with resource type 0x7f5 (2037). ABI/SEH & Edge Cases: Uses MSVC 7.1 /EHsc with three EH states (0 for operator new CResGFF, 1 for the temporary ExoString in CreateGFFFile, 2 for the local sFilename). If m_nNum <= 0, the loop is skipped and an empty list GFF is still written. Any failure in CreateGFFFile, AddList, AddStructToList, or WriteGFFFile safely deletes pGFF (null-checked) and returns 0; success returns 1.
 */

#include "je_common.h"

class ExoString12 {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString12();
    ExoString12(const char* sz);
    ~ExoString12();
    void Format(const char* fmt, ...);
};

struct CResStruct {
    int32_t m_nID;
    CResStruct() : m_nID(-1) {}
};

struct CResList {
    int32_t m_nID;
    int32_t m_nSize;
    CResList() : m_nID(-1), m_nSize(-1) {}
};

struct EntryItem {
    uint32_t m_data[5];
    uint32_t m_nValue;
};

struct AssertHandler {
    void Report(int32_t line, const char* file, int32_t flag);
};

struct AssertSystem {
    uint32_t pad0;
    uint32_t pad4;
    AssertHandler* m_pHandler;
};

extern AssertSystem* g_pAssertSystem;

class CResGFF {
public:
    uint8_t m_pad[0x9c];

    CResGFF();
    virtual ~CResGFF();

    int32_t CreateGFFFile(CResStruct* pStruct, const ExoString12& sType);
    int32_t AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    int32_t AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructID);
    int32_t WriteFieldEntry(CResStruct* pStruct, const EntryItem& item, const char* szLabel);
    int32_t WriteFieldDword(CResStruct* pStruct, uint32_t nValue, const char* szLabel);
    int32_t WriteGFFFile(const ExoString12& sFile, uint32_t nResType);
};

class CFileContext {
public:
    const char* GetBaseName();
};

class CEntryArray {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    EntryItem** m_pElement;

    EntryItem*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pAssertSystem->m_pHandler->Report(0x72b, "array", 0);
        }
        return m_pElement[nIndex];
    }

    int32_t sub_00581030(CFileContext* pCtx);
};

int32_t CEntryArray::sub_00581030(CFileContext* pCtx) {
    CResStruct topStruct;
    CResGFF* pGFF = new CResGFF();

    if (!pGFF->CreateGFFFile(&topStruct, "TYPE")) {
        delete pGFF;
        return 0;
    }

    CResList list;
    CResStruct elemStruct;
    if (!pGFF->AddList(&list, &topStruct, "List")) {
        delete pGFF;
        return 0;
    }

    for (int32_t i = 0; i < m_nNum; ++i) {
        if (!pGFF->AddStructToList(&elemStruct, &list, 0)) {
            delete pGFF;
            return 0;
        }
        pGFF->WriteFieldEntry(&elemStruct, *(*this)[i], "Field1");
        pGFF->WriteFieldDword(&elemStruct, (*this)[i]->m_nValue, "Field2");
    }

    ExoString12 sFilename;
    sFilename.Format("%s", pCtx->GetBaseName());

    if (!pGFF->WriteGFFFile(sFilename, 0x7f5)) {
        delete pGFF;
        return 0;
    }

    delete pGFF;
    return 1;
}
