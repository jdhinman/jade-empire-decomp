// Function: je_crt_0040a680
// Address:  0x0040a680 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:09:01.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a680
/*
 * Notes:
 * CFileUtility::ReadWholeFile reads an entire binary file specified by a CExoString path into a newly allocated heap buffer and reports its byte length via out-parameters (*ppOutBuffer, *pOutSize).
 * 
 * It begins by zeroing both *ppOutBuffer and *pOutSize and opening pPath->CStr() with CRT fopen(..., "rb"). If fopen fails, it returns error code 1. Otherwise it seeks to EOF via fseek(pFile, 0, SEEK_END); if the seek fails, it closes pFile and returns error code 2. It then queries the file length with ftell(pFile), stores it into *pOutSize, and allocates *ppOutBuffer = new char[*pOutSize]. Next it rewinds via fseek(pFile, 0, SEEK_SET) and reads the full payload in a single element via fread(*ppOutBuffer, *pOutSize, 1, pFile). If either the rewind fails or fread does not return 1, it frees *ppOutBuffer with delete[], clears *ppOutBuffer and *pOutSize back to 0, closes pFile, and returns error code 2. On success, it closes pFile and returns 0.
 */

#include <stdio.h>

class CExoString {
public:
    const char* CStr();
};

class CFileUtility {
public:
    int ReadWholeFile(CExoString* pPath, char** ppOutBuffer, unsigned int* pOutSize, int nUnused);
};

int CFileUtility::ReadWholeFile(CExoString* pPath, char** ppOutBuffer, unsigned int* pOutSize, int nUnused) {
    *ppOutBuffer = 0;
    *pOutSize = 0;

    FILE* pFile = fopen(pPath->CStr(), "rb");
    if (!pFile) {
        return 1;
    }

    if (fseek(pFile, 0, SEEK_END) != 0) {
        fclose(pFile);
        return 2;
    }

    *pOutSize = ftell(pFile);
    *ppOutBuffer = new char[*pOutSize];

    if (fseek(pFile, 0, SEEK_SET) != 0 || fread(*ppOutBuffer, *pOutSize, 1, pFile) != 1) {
        delete[] *ppOutBuffer;
        *ppOutBuffer = 0;
        *pOutSize = 0;
        fclose(pFile);
        return 2;
    }

    fclose(pFile);
    return 0;
}
