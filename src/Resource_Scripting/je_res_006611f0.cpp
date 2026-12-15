// Function: je_res_006611f0
// Address:  0x006611f0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:11:45.682Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006611f0
/*
 * Notes:
 * CExoResFile::Initialize (from BioWare's exoresfile.cpp, compiled into Resource_Scripting.cpp) resets the resource-file state fields of a CExoResFile instance prior to opening a packed archive or loose resource file. It uses __thiscall (this in ECX, zero stack parameters) and always returns 1 (TRUE).
 * 
 * Algorithm and struct offsets:
 * - Preserves this in ESI and zeroes EDI (`xor edi, edi`) so all subsequent zero checks and field stores reuse EDI without immediate-zero encodings.
 * - Checks whether m_pFileHandle at offset +0x20 is already non-null. If a file is currently loaded, invokes g_pExoBase->m_pExoDebug->Warning (g_pExoBase at 0x0076c588, m_pExoDebug at +0x8, call target 0x005a3290) with line number 3777 (0xec1), source path ".\\exoresfile.cpp" (0x00710dec), and message "CExoResFile::Initialize(): A file is already loaded." (0x00710e4c).
 * - Unconditionally zeroes eight member fields in order: +0x2c (dword, key/table pointer), +0x18 (dword, resource count), +0x10 (uint16_t, file type), +0x14 (dword, header size), +0x1c (dword, file size), +0x20 (dword, file handle), +0x28 (dword, resource table pointer), and +0x30 (dword, reference/flag word).
 * - Restores EDI/ESI and returns 1 in EAX.
 * 
 * Edge cases and invariants:
 * - Calling Initialize() on an already-open CExoResFile logs a diagnostic warning but does not close or free the existing handle or tables before overwriting the pointers with NULL; callers must close/unload the previous file first to avoid resource leaks.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Warning(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoResFile {
public:
    uint8_t m_pad00[0x10];
    uint16_t m_nFileType;
    uint8_t m_pad12[0x02];
    uint32_t m_nHeaderSize;
    uint32_t m_nNumResources;
    uint32_t m_nFileSize;
    void* m_pFileHandle;
    uint8_t m_pad24[0x04];
    void* m_pResourceTable;
    void* m_pKeyTable;
    uint32_t m_nRefCount;

    int Initialize();
};

int CExoResFile::Initialize() {
    if (m_pFileHandle != 0) {
        g_pExoBase->m_pExoDebug->Warning(
            3777,
            ".\\exoresfile.cpp",
            "CExoResFile::Initialize(): A file is already loaded.");
    }
    m_pKeyTable = 0;
    m_nNumResources = 0;
    m_nFileType = 0;
    m_nHeaderSize = 0;
    m_nFileSize = 0;
    m_pFileHandle = 0;
    m_pResourceTable = 0;
    m_nRefCount = 0;
    return 1;
}
