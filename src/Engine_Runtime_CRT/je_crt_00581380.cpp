// Function: je_crt_00581380
// Address:  0x00581380 (1068 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:22.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00581380
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall GFF entry list loader (VA 0x00581380, 1068 bytes, 2 stack args, ret 0x8, 0x50-byte local frame with MSVC /EHsc SEH states 0..6). Operates on a 16-byte EntryListLoader object containing an inline CExoArrayList<GffEntry*> header at +0x00 (m_nCount at +0x00, m_nCapacity at +0x04, m_pElements at +0x08) and a sort-mode flag at +0x0c initialized from arg2. First allocates a 0xa0-byte CResGFF instance and formats a filename from arg1 (ResRef) into a 12-byte ExoString (+0x00 m_sString, +0x04 m_nBufferLength, +0x08 m_nLength). If GetDataFromFile returns non-zero, it deletes the GFF object and falls back to loading resource type 0x7f5 via CResGFF(0x7f5, typeTag, resRef), aborting and returning 0 if the loaded flag at CResGFF+0x94 is zero. It then opens the top-level CResStruct (4 bytes, initialized to -1) and target CResList (8 bytes, initialized to -1,-1), returning 0 on failure. Next it allocates a temporary array of 24-byte GffEntry structs (inheriting a 20-byte LocString base: 12-byte ExoString at +0x00, int32 m_nStrRef=-1 at +0x0c, int32 m_nField10=1 at +0x10; followed by uint32 m_nValue at +0x14), reads each list element via ReadFieldLocString and ReadFieldDWORD, sorts the temporary array with qsort using one of two comparators selected by sortMode, and clones each sorted entry onto the heap into the object array list (triggering an assertion at line 0x77c via g_pAssertSystem->logger if m_nCount > m_nCapacity, and doubling capacity from 16 on growth). Edge cases: returns 0 without freeing the temporary GffEntry[] buffer if GetListElement fails mid-loop, and similarly leaks the temporary GffEntry[] buffer on normal return 1 after deleting the CResGFF instance.
 */

#include "je_common.h"
#include <stdlib.h>

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szFileFormat[];
extern const char g_szGffType[];
extern const char g_szListField[];
extern const char g_szNameField[];
extern const char g_szIdField[];

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nLength;

    ExoString();
    ~ExoString();
    ExoString &operator=(const ExoString &other);
    const char *CStr();
};

extern void FormatExoString(ExoString *outStr, const char *fmt, ...);

struct LocString {
    ExoString m_sString;
    int32_t m_nStrRef;
    int32_t m_nField10;

    LocString() : m_nStrRef(-1), m_nField10(1) {}
    LocString &operator=(const LocString &rhs) {
        m_nStrRef = rhs.m_nStrRef;
        m_sString = rhs.m_sString;
        m_nField10 = rhs.m_nField10;
        return *this;
    }
};

struct GffEntry : public LocString {
    uint32_t m_nValue;
};

struct ResRefArg {
    const char *GetResRefStr();
};

struct GffStruct {
    uint32_t m_nId;
    GffStruct() : m_nId(0xffffffff) {}
};

struct GffList {
    uint32_t m_nField0;
    uint32_t m_nField4;
    GffList() : m_nField0(0xffffffff), m_nField4(0xffffffff) {}
};

struct ResGff {
    uint32_t m_pad[0x24];
    int32_t m_bLoaded;
    uint32_t m_pad98[2];

    ResGff();
    ResGff(uint32_t resType, const char *typeTag, ResRefArg *resRef);
    virtual ~ResGff();

    int32_t GetDataFromFile(const char *path);
    int32_t GetTopLevelStruct(GffStruct *outStruct);
    int32_t GetList(GffList *outList, GffStruct *parentStruct, const char *label);
    uint32_t GetListCount(GffList *list);
    int32_t GetListElement(GffStruct *outStruct, GffList *list, uint32_t index);
    LocString ReadFieldLocString(GffStruct *gffStruct, const char *label, int32_t *outSuccess, const LocString &defaultVal);
    uint32_t ReadFieldDWORD(GffStruct *gffStruct, const char *label, int32_t *outSuccess, uint32_t defaultVal);
};

extern int __cdecl CompareEntriesA(const void *a, const void *b);
extern int __cdecl CompareEntriesB(const void *a, const void *b);

struct EntryListLoader {
    int32_t m_nCount;
    int32_t m_nCapacity;
    GffEntry **m_pElements;
    int32_t m_bSortMode;

    void Allocate(int32_t newCap);

    void Add(GffEntry *item) {
        if (m_nCount > m_nCapacity) {
            g_pAssertSystem->logger->Report(0x77c, g_szAssertFile, 0);
        }
        if (m_nCount == m_nCapacity) {
            int32_t newCap = m_nCapacity ? (m_nCapacity + m_nCapacity) : 16;
            Allocate(newCap);
        }
        m_pElements[m_nCount] = item;
        m_nCount++;
    }

    int32_t sub_00581380(ResRefArg *resRef, int32_t sortMode);
};

int32_t EntryListLoader::sub_00581380(ResRefArg *resRef, int32_t sortMode) {
    m_bSortMode = sortMode;

    GffStruct topStruct;
    ResGff *gff = new ResGff();
    ExoString fileName;
    FormatExoString(&fileName, g_szFileFormat, resRef->GetResRefStr());

    int32_t bFileErr = gff->GetDataFromFile(fileName.CStr());
    if (bFileErr != 0) {
        delete gff;
        gff = new ResGff(0x7f5, g_szGffType, resRef);
        if (gff->m_bLoaded == 0) {
            delete gff;
            return 0;
        }
    }

    if (!gff->GetTopLevelStruct(&topStruct)) {
        delete gff;
        return 0;
    }

    GffList list;
    GffStruct elemStruct;
    if (!gff->GetList(&list, &topStruct, g_szListField)) {
        delete gff;
        return 0;
    }

    GffEntry *entries = new GffEntry[gff->GetListCount(&list)];
    int32_t bSuccess;

    for (uint32_t i = 0; i < gff->GetListCount(&list); i++) {
        if (!gff->GetListElement(&elemStruct, &list, i)) {
            delete gff;
            return 0;
        }
        (LocString &)entries[i] = gff->ReadFieldLocString(&elemStruct, g_szNameField, &bSuccess, LocString());
        entries[i].m_nValue = gff->ReadFieldDWORD(&elemStruct, g_szIdField, &bSuccess, 0);
    }

    if (sortMode != 0) {
        qsort(entries, gff->GetListCount(&list), sizeof(GffEntry), CompareEntriesA);
    } else {
        qsort(entries, gff->GetListCount(&list), sizeof(GffEntry), CompareEntriesB);
    }

    for (uint32_t j = 0; j < gff->GetListCount(&list); j++) {
        GffEntry *entry = new GffEntry();
        *entry = entries[j];
        Add(entry);
    }

    delete gff;
    return 1;
}
