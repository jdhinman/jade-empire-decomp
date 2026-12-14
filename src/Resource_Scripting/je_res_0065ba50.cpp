// Function: je_res_0065ba50
// Address:  0x0065ba50 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:16:40.141Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065ba50
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine file I/O helper CExoFile::SeekToBeginning in Resource_Scripting.cpp. Seeks an open Win32 file handle back to byte offset 0 (FILE_BEGIN) via KERNEL32.dll!SetFilePointerEx, returning FALSE immediately if the stored file handle is INVALID_HANDLE_VALUE.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CExoFile* containing Win32 HANDLE m_hFile at +0x04 (compared against INVALID_HANDLE_VALUE = 0xFFFFFFFF).
 * - Imported Win32 API (0x006E1194): KERNEL32.dll!SetFilePointerEx(HANDLE, LARGE_INTEGER, PLARGE_INTEGER, DWORD).
 * 
 * Algorithm & Side Effects:
 * 1. Delegates to inline Seek(0, FILE_BEGIN).
 * 2. Validates m_hFile != INVALID_HANDLE_VALUE; returns FALSE (0) if the file is not open.
 * 3. Initializes a 64-bit LARGE_INTEGER distance of 0 and calls SetFilePointerEx(m_hFile, liDistance, NULL, FILE_BEGIN), returning its Win32 BOOL status.
 * 
 * Compiler Codegen Notes:
 * Inlining Seek(0, FILE_BEGIN) into SeekToBeginning causes MSVC 7.1 /O2 to assign m_hFile to EDX, zero EAX and ECX for the 64-bit LARGE_INTEGER and NULL/FILE_BEGIN arguments, and match all 12 instructions identically.
 */

#include <windows.h>

extern "C" __declspec(dllimport) BOOL __stdcall SetFilePointerEx(
    HANDLE hFile,
    LARGE_INTEGER liDistanceToMove,
    PLARGE_INTEGER lpNewFilePointer,
    DWORD dwMoveMethod
);

class CExoFile {
public:
    unsigned char m_pad00[0x4];
    HANDLE m_hFile;

    BOOL Seek(LONGLONG nOffset, DWORD dwMethod) {
        if (m_hFile == INVALID_HANDLE_VALUE) {
            return FALSE;
        }
        LARGE_INTEGER liDistance;
        liDistance.QuadPart = nOffset;
        return SetFilePointerEx(m_hFile, liDistance, 0, dwMethod);
    }

    BOOL SeekToBeginning();
};

BOOL CExoFile::SeekToBeginning() {
    return Seek(0, FILE_BEGIN);
}
