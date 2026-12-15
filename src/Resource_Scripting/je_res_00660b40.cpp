// Function: je_res_00660b40
// Address:  0x00660b40 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:57:20.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660b40
/*
 * Notes:
 * CExoResFile::UnloadHeader() releases the in-memory BIFF resource header tables owned by a CExoResFile instance (derived from CExoPackedFile in the Aurora resource manager, source file exoresfile.cpp) and closes the backing file handle.
 * 
 * Parameters and object layout (this in ECX, __thiscall, no stack arguments):
 * - [this + 0x00]: vtable pointer; virtual slot at +0x0c (index 3) is CloseFile().
 * - [this + 0x24]: m_bHeaderLoaded (int/BOOL), non-zero while the BIFF header and resource tables are loaded.
 * - [this + 0x34]: m_pVariableResourceList (heap-allocated resource table buffer).
 * - [this + 0x38]: m_pFixedResourceList (heap-allocated 8-byte-per-entry resource lookup table indexed by GetResourceSize via (resId & 0x3fff) * 8 + 4).
 * 
 * Algorithm and side effects:
 * 1. If m_bHeaderLoaded ([this + 0x24]) is zero, no work is performed and the method returns 1 immediately.
 * 2. Otherwise, it checks m_pFixedResourceList ([this + 0x38]); if non-null, it frees the buffer via operator delete[] and zeroes the pointer.
 * 3. Next, it checks m_pVariableResourceList ([this + 0x34]); if non-null, it frees the buffer via operator delete[] and zeroes the pointer.
 * 4. Finally, it clears m_bHeaderLoaded to 0 and dispatches the virtual CloseFile() call through [vtable + 0x0c], then returns 1.
 * 
 * Edge cases and codegen notes:
 * - Safe to call repeatedly (idempotent when m_bHeaderLoaded is already 0) and tolerant of either resource list pointer being NULL independently.
 * - Always returns 1 (TRUE) regardless of whether the header was previously loaded or what CloseFile() returns.
 * - Under MSVC 7.1 (/O2 /Oy), only ESI is preserved to hold this across the two CRT delete calls and the virtual call; the store of 0 to [esi + 0x24] is scheduled between loading the vtable pointer and the indirect call to [eax + 0x0c].
 */

#include "je_common.h"

struct BiffVariableResourceEntry {
    uint32_t m_nId;
    uint32_t m_nOffset;
    uint32_t m_nFileSize;
    uint32_t m_nResourceType;
};

struct BiffFixedResourceEntry {
    uint32_t m_nId;
    uint32_t m_nOffset;
};

class CExoPackedFile {
public:
    virtual ~CExoPackedFile();
    virtual void AddRefCount();
    virtual void AddAsyncRefCount();
    virtual int CloseFile();

    uint8_t m_pad04[0x20];
    int m_bHeaderLoaded;
    uint8_t m_pad28[0x0c];
};

class CExoResFile : public CExoPackedFile {
public:
    BiffVariableResourceEntry* m_pVariableResourceList;
    BiffFixedResourceEntry* m_pFixedResourceList;

    int UnloadHeader();
};

int CExoResFile::UnloadHeader() {
    if (m_bHeaderLoaded) {
        if (m_pFixedResourceList) {
            delete[] m_pFixedResourceList;
            m_pFixedResourceList = 0;
        }
        if (m_pVariableResourceList) {
            delete[] m_pVariableResourceList;
            m_pVariableResourceList = 0;
        }
        m_bHeaderLoaded = 0;
        CloseFile();
    }
    return 1;
}
