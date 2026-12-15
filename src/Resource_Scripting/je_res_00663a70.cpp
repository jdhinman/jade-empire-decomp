// Function: je_res_00663a70
// Address:  0x00663a70 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:16:12.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663a70
/*
 * Notes:
 * Destructor for the BioWare Aurora spreadsheet reader class (CExcelReader::~CExcelReader, derived from CExcelReaderBase, originally in CExcelReader.cpp). Responsible for closing the active spreadsheet stream, freeing all dynamically allocated row/header/raw buffers, and releasing all embedded CExoArrayList tables and the string table.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CExcelReader (size >= 0x4994 bytes).
 * - Offset 0x0000: CExcelReaderBase vptr (inline empty virtual destructor restores base vtable at function exit).
 * - Offset 0x0004: m_pResource pointer (cleared to NULL if non-null).
 * - Offset 0x0008: CExcelStringTable (0x234 bytes, out-of-line destructor).
 * - Offset 0x023c: CExoArrayList<char*> m_rowBuffers (element pointer at 0x23c, count at 0x240); each row buffer is freed in a loop before the array itself is destroyed.
 * - Offset 0x48c8: CExoArrayList<int> m_columnOffsets.
 * - Offsets 0x4958..0x4960: m_nDataSize, m_pHeaderData, m_pRawData (buffers freed and zeroed).
 * - Offsets 0x4964, 0x4970, 0x4984: CExoArrayList members for cell indices, 12-byte CExcelRow entries (non-trivial destructor invoked via __ehvec_dtor), and sheet offsets; their counts are zeroed prior to stream teardown.
 * - Offset 0x4990: CExcelStream m_stream (Close() called in body, then destroyed).
 * 
 * Compiler Codegen:
 * Uses an 8-state MSVC 7.1 C++ EH frame (states 7 down to 0). Including <new> provides throw() on operator delete[], enabling /EHsc to elide EH state writes for the four POD CExoArrayList destructors while retaining state 4 for CExoArrayList<CExcelRow> and state 0 for CExcelStringTable. EDI is lazily saved around the row-free loop and the __ehvec_dtor sequence.
 */

#include "je_common.h"
#include <new>

class CExcelReaderBase {
public:
    virtual ~CExcelReaderBase() {}
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CExcelStringTable {
public:
    ~CExcelStringTable();
    unsigned char m_padTable[0x234];
};

class CExcelRow {
public:
    ~CExcelRow();
    int m_data[3];
};

class CExcelStream {
public:
    void Close();
    ~CExcelStream();
    int m_nHandle;
};

class CExcelReader : public CExcelReaderBase {
public:
    virtual ~CExcelReader();

    void* m_pResource;                          // 0x0004
    CExcelStringTable m_stringTable;            // 0x0008
    CExoArrayList<char*> m_rowBuffers;          // 0x023c
    unsigned char m_pad248[0x4680];             // 0x0248
    CExoArrayList<int> m_columnOffsets;         // 0x48c8
    unsigned char m_pad48d4[0x84];              // 0x48d4
    int m_nDataSize;                            // 0x4958
    char* m_pHeaderData;                        // 0x495c
    char* m_pRawData;                           // 0x4960
    CExoArrayList<int> m_cellIndices;           // 0x4964
    CExoArrayList<CExcelRow> m_rows;            // 0x4970
    unsigned char m_pad497c[0x8];               // 0x497c
    CExoArrayList<int> m_sheetOffsets;          // 0x4984
    CExcelStream m_stream;                      // 0x4990
};

CExcelReader::~CExcelReader() {
    m_rows.m_nNum = 0;
    m_sheetOffsets.m_nNum = 0;
    m_stream.Close();

    m_cellIndices.m_nNum = 0;
    if (m_pHeaderData != 0) {
        delete[] m_pHeaderData;
        m_pHeaderData = 0;
    }

    m_nDataSize = 0;
    if (m_pRawData != 0) {
        delete[] m_pRawData;
        m_pRawData = 0;
    }

    if (m_pResource != 0) {
        m_pResource = 0;
    }

    for (int i = 0; i < m_rowBuffers.m_nNum; ++i) {
        delete[] m_rowBuffers.m_pElements[i];
    }
}
