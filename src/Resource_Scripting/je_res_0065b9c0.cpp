// Function: je_res_0065b9c0
// Address:  0x0065b9c0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:18:18.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b9c0
/*
 * Notes:
 * CExoFile::Write(const void* pBuffer, uint32_t nElementSize, uint32_t nElementCount) is the binary file write method of BioWare's Aurora/Odyssey engine file wrapper class (originally implemented in .\exofile.cpp).
 * 
 * Using the __thiscall convention (this pointer in ECX, 3 stack parameters, ret 0xc), it first checks the Win32 file handle m_hFile at +0x04 against INVALID_HANDLE_VALUE (0xffffffff) and returns 0 immediately if the file is not open. It then zero-initializes a 4-byte local DWORD nBytesWritten on the stack and checks the write-access flag m_bWriteAccess at +0x08. If the file was not opened for writing, it reports an assertion via g_pExoBase->m_pExoDebug (at +0x08) with line number 951 (0x3b7), filename ".\exofile.cpp", and message "CExoFile::Write() File not opened with write privileges.", then returns 0.
 * 
 * When write access is enabled, the method computes the total byte count as nElementSize * nElementCount and invokes KERNEL32.dll!WriteFile(m_hFile, pBuffer, nTotalBytes, &nBytesWritten, NULL). If WriteFile succeeds (returns non-zero), it returns nBytesWritten; otherwise it returns 0. Under MSVC 7.1 /O2 /Oy, the single 4-byte local is allocated via push ecx / pop ecx without a frame pointer, and the return check compiles to the branchless sequence neg eax / sbb eax, eax / and eax, DWORD PTR [esp].
 */

#include "je_common.h"
#include <windows.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoFile {
public:
    uint32_t Write(const void* pBuffer, uint32_t nElementSize, uint32_t nElementCount);

    uint32_t m_nPad00;
    HANDLE m_hFile;          // 0x04
    int m_bWriteAccess;      // 0x08
};

uint32_t CExoFile::Write(const void* pBuffer, uint32_t nElementSize, uint32_t nElementCount)
{
    if (m_hFile == INVALID_HANDLE_VALUE) {
        return 0;
    }

    DWORD nBytesWritten = 0;
    if (!m_bWriteAccess) {
        g_pExoBase->m_pExoDebug->Assert(0x3b7, ".\\exofile.cpp", "CExoFile::Write() File not opened with write privileges.");
        return 0;
    }

    if (WriteFile(m_hFile, pBuffer, nElementSize * nElementCount, &nBytesWritten, NULL)) {
        return nBytesWritten;
    }
    return 0;
}
