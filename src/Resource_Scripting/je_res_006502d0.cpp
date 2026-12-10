// Function: je_res_006502d0
// Address:  0x006502d0 (418 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:42:45.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006502d0
/*
 * Notes:
 * Subsystem: GFF Binary Resource Loader (`CResGFF::OnResourceServiced`, Resource_Scripting.cpp / `resgff.cpp`).
 * Role: Validates a newly serviced raw GFF resource buffer (`m_pData`), frees any previously heap-allocated GFF tables if the instance was not backed by a resource buffer, verifies the 4-byte file type and `"V3.2"` format version headers, and binds internal table pointers to their offsets within the mapped GFF image.
 * 
 * Parameters & Key Struct Offsets (`CResGFF*` in `ecx`):
 * - `+0x10`: `void* m_pData` (raw serviced resource buffer from base `CRes`).
 * - `+0x40`: `CGFFHeader* m_pHeader` (56-byte GFF header: `+0x00` file type FourCC, `+0x04` version FourCC, `+0x08..+0x34` offset/count pairs for Structs, Fields, Labels, FieldData, FieldIndices, and ListIndices).
 * - `+0x44, +0x4c, +0x54, +0x5c, +0x64, +0x70`: cached pointers to the six GFF sections.
 * - `+0x8d..+0x90`: `unsigned char m_sFileType[4]` (expected 4-character GFF type tag, e.g. `"UTC "`, `"ARE "`).
 * - `+0x94`: `int m_bDataLoaded`, `+0x98`: `int m_bLoadedFromRes` (0 when sections were separately heap-allocated for writing).
 * 
 * Algorithm & Modding Hooks:
 * Returns `0` immediately if `m_pData == 0`. If `m_pHeader != 0 && !m_bLoadedFromRes`, frees all seven section buffers in reverse order (`ListIndices` down to `Header`) and nulls their pointers. Maps `m_pHeader = (CGFFHeader*)m_pData` and compares `m_pHeader->m_nFileType` against the little-endian packed `m_sFileType[0..3]` (emitting `resgff.cpp` line `0xe5`/`0xe6` asserts on mismatch) and `m_pHeader->m_nFileVersion` against the packed `"V3.2"` global string (`0x769d58`, line `0xed` assert on mismatch). Binds each non-empty section pointer as `(char*)m_pHeader + offset`, sets `m_bLoadedFromRes = 1` and `m_bDataLoaded = 1`, and returns `1`. Modders supporting custom GFF versions or relaxed type checks can hook `OnResourceServiced` directly.
 */

#include <stdlib.h>

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, const char* sMsg);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;
extern const unsigned char* g_pGFFVersion;

struct CGFFHeader {
    unsigned int m_nFileType;           // +0x00
    unsigned int m_nFileVersion;        // +0x04
    unsigned int m_nStructOffset;       // +0x08
    unsigned int m_nStructCount;        // +0x0c
    unsigned int m_nFieldOffset;        // +0x10
    unsigned int m_nFieldCount;         // +0x14
    unsigned int m_nLabelOffset;        // +0x18
    unsigned int m_nLabelCount;         // +0x1c
    unsigned int m_nFieldDataOffset;    // +0x20
    unsigned int m_nFieldDataCount;     // +0x24
    unsigned int m_nFieldIndicesOffset; // +0x28
    unsigned int m_nFieldIndicesCount;  // +0x2c
    unsigned int m_nListIndicesOffset;  // +0x30
    unsigned int m_nListIndicesCount;   // +0x34
};

class CResGFF {
public:
    unsigned char m_pad00[0x10];
    void* m_pData;                      // +0x10
    unsigned char m_pad14[0x2c];
    CGFFHeader* m_pHeader;              // +0x40
    void* m_pStructs;                   // +0x44
    unsigned char m_pad48[0x4];
    void* m_pFields;                    // +0x4c
    unsigned char m_pad50[0x4];
    void* m_pLabels;                    // +0x54
    unsigned char m_pad58[0x4];
    void* m_pFieldData;                 // +0x5c
    unsigned char m_pad60[0x4];
    void* m_pFieldIndices;              // +0x64
    unsigned char m_pad68[0x8];
    void* m_pListIndices;               // +0x70
    unsigned char m_pad74[0x19];
    unsigned char m_sFileType[4];       // +0x8d..+0x90
    unsigned char m_pad91[0x3];
    int m_bDataLoaded;                  // +0x94
    int m_bLoadedFromRes;               // +0x98

    int OnResourceServiced();
};

static __forceinline unsigned int PackFourCC(const unsigned char* p) {
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8) | ((unsigned int)p[2] << 16) | ((unsigned int)p[3] << 24);
}

int CResGFF::OnResourceServiced() {
    if (m_pData == 0) {
        return 0;
    }

    if (m_pHeader != 0 && m_bLoadedFromRes == 0) {
        free(m_pListIndices);
        m_pListIndices = 0;
        free(m_pFieldIndices);
        m_pFieldIndices = 0;
        free(m_pFieldData);
        m_pFieldData = 0;
        free(m_pLabels);
        m_pLabels = 0;
        free(m_pFields);
        m_pFields = 0;
        free(m_pStructs);
        m_pStructs = 0;
        free(m_pHeader);
        m_pHeader = 0;
    }

    m_pHeader = (CGFFHeader*)m_pData;

    if (m_pHeader->m_nFileType != ((unsigned int)m_sFileType[0] | ((unsigned int)m_sFileType[1] << 8) | ((unsigned int)m_sFileType[2] << 16) | ((unsigned int)m_sFileType[3] << 24))) {
        m_pHeader = 0;
        if (m_sFileType[0] == 0) {
            g_pApp->m_pAssert->AssertFail(0xe5, ".\\resgff.cpp", "CResGFF::OnResourceServiced() File type not set before demanding GFF");
        }
        if (m_sFileType[0] != 0) {
            g_pApp->m_pAssert->AssertFail(0xe6, ".\\resgff.cpp", "CResGFF::OnResourceServiced() File type does not match");
        }
        return 0;
    }

    if (m_pHeader->m_nFileVersion != PackFourCC(g_pGFFVersion)) {
        m_pHeader = 0;
        g_pApp->m_pAssert->AssertFail(0xed, ".\\resgff.cpp", "CResGFF::OnResourceServiced() GFF is invalid version");
        return 0;
    }

    if (m_pHeader->m_nStructCount != 0) {
        m_pStructs = (char*)m_pHeader + m_pHeader->m_nStructOffset;
    }
    if (m_pHeader->m_nFieldCount != 0) {
        m_pFields = (char*)m_pHeader + m_pHeader->m_nFieldOffset;
    }
    if (m_pHeader->m_nLabelCount != 0) {
        m_pLabels = (char*)m_pHeader + m_pHeader->m_nLabelOffset;
    }
    if (m_pHeader->m_nFieldDataCount != 0) {
        m_pFieldData = (char*)m_pHeader + m_pHeader->m_nFieldDataOffset;
    }
    if (m_pHeader->m_nFieldIndicesCount != 0) {
        m_pFieldIndices = (char*)m_pHeader + m_pHeader->m_nFieldIndicesOffset;
    }
    if (m_pHeader->m_nListIndicesCount != 0) {
        m_pListIndices = (char*)m_pHeader + m_pHeader->m_nListIndicesOffset;
    }

    m_bLoadedFromRes = 1;
    m_bDataLoaded = 1;
    return 1;
}
