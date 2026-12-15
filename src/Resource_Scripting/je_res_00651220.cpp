// Function: je_res_00651220
// Address:  0x00651220 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:06:16.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651220
/*
 * Notes:
 * CResGFF::CreateGFFFile (Resource_Scripting.cpp, VA 0x00651220) initializes a new BioWare GFF (Generic File Format) v3.2 document in memory, writes its 4-character file type and version header tags, and allocates the root GFF struct.
 * 
 * Parameters & Key Offsets:
 * - this (CResGFF*): m_pHeader (CResGFFHeader*) at +0x40 (m_nFileType at +0x0, m_nFileVersion at +0x4); m_bLoaded (int) at +0x98.
 * - pStruct (CResStruct*): receives the root struct index at +0x0 (initialized to 0xFFFFFFFF).
 * - sType (const CGFFString&): 4-character GFF file type identifier (e.g., "GFF ", "UTC ", "ARE ").
 * - Global g_sGFFVersion (const char* at 0x00769d58) points to "V3.2".
 * 
 * Algorithm & Codegen Details:
 * - Constructs local CGFFString sVersion(g_sGFFVersion) with SEH unwind protection (state 0); returns 0 if pStruct is NULL or either sType or sVersion has length < 4.
 * - Calls DestroyData() if m_bLoaded is non-zero, then InitializeForWriting() to allocate header/tables.
 * - Packs the 4-byte little-endian FourCC values for m_pHeader->m_nFileType and m_pHeader->m_nFileVersion in a single bitwise-OR expression, which MSVC 7.1 compiles into the single-register xor ebx,ebx / mov bh,al / mov bl,al / shl ebx,8 sequence, keeping pStruct in ebp and sType in edi.
 * - Allocates the root struct via AddStruct(0xFFFFFFFF), returning 1 on success or 0 if allocation fails.
 */

#include "je_common.h"

extern const char* g_sGFFVersion;

class CGFFString {
public:
    unsigned int m_words[3];

    CGFFString(const char* sText);
    ~CGFFString();

    unsigned int GetLength() const;
    unsigned char operator[](int nIndex) const;
};

struct CResStruct {
    unsigned int m_nStructIndex;
};

struct CResGFFHeader {
    unsigned int m_nFileType;
    unsigned int m_nFileVersion;
};

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    CResGFFHeader* m_pHeader;
    unsigned char m_pad44[0x54];
    int m_bLoaded;

    void DestroyData();
    void InitializeForWriting();
    unsigned int AddStruct(unsigned int nType);

    int CreateGFFFile(CResStruct* pStruct, const CGFFString& sType);
};

int CResGFF::CreateGFFFile(CResStruct* pStruct, const CGFFString& sType) {
    CGFFString sVersion(g_sGFFVersion);
    if (!pStruct) {
        return 0;
    }

    pStruct->m_nStructIndex = 0xFFFFFFFF;

    if (sType.GetLength() < 4 || sVersion.GetLength() < 4) {
        return 0;
    }

    if (m_bLoaded) {
        DestroyData();
    }

    InitializeForWriting();

    m_pHeader->m_nFileType = ((unsigned int)sType[3] << 24)
                           | ((unsigned int)sType[2] << 16)
                           | ((unsigned int)sType[1] << 8)
                           | (unsigned int)sType[0];
    m_pHeader->m_nFileVersion = ((unsigned int)sVersion[3] << 24)
                              | ((unsigned int)sVersion[2] << 16)
                              | ((unsigned int)sVersion[1] << 8)
                              | (unsigned int)sVersion[0];

    pStruct->m_nStructIndex = AddStruct(0xFFFFFFFF);
    if (pStruct->m_nStructIndex == 0xFFFFFFFF) {
        return 0;
    }

    return 1;
}
