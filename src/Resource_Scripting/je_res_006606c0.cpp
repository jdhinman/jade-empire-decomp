// Function: je_res_006606c0
// Address:  0x006606c0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:56:14.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006606c0
/*
 * Notes:
 * Unloads the parsed archive header tables of a BioWare Aurora/Odyssey packed resource file (`CExoResFile::UnloadHeader`, VA `0x006606c0`, 76 bytes, originally in `exoresfile.cpp`).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CExoResFile*` in `ECX`, no stack arguments).
 * - Offset `0x00`: vtable pointer (`vtable[3]` at `+0x0c` is `virtual int CloseFile()`, implemented at `0x660660`).
 * - Offset `0x24`: `int m_bHeaderLoaded` — boolean state flag tracking whether the archive's header tables are resident in memory.
 * - Offset `0x28`: `void* m_pKeyList` — heap-allocated key/entry buffer freed via `operator delete[]` (`0x6b2306`).
 * - Offset `0x2c`: `void* m_pResourceList` — heap-allocated resource table buffer freed via `operator delete[]` (`0x6b2306`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bHeaderLoaded` (`this+0x24`). If zero, skips all teardown and returns `1`.
 * 2. If `m_pResourceList` (`this+0x2c`) is non-null, releases it with `delete[]` and sets `m_pResourceList = NULL`.
 * 3. If `m_pKeyList` (`this+0x28`) is non-null, releases it with `delete[]` and sets `m_pKeyList = NULL`.
 * 4. Clears `m_bHeaderLoaded = 0` and dispatches the virtual `CloseFile()` (`vtable+0x0c`) to close the underlying file handle.
 * 5. Always returns `1` (`TRUE`).
 * 
 * Edge Cases & Codegen:
 * - Safe and idempotent when called on an already-unloaded `CExoResFile`, and tolerates partially loaded headers where either `m_pResourceList` or `m_pKeyList` is `NULL`.
 * - MSVC 7.1 `/O2` loads the vtable pointer and `this` into `EAX`/`ECX` before storing `0` to `m_bHeaderLoaded`, immediately preceding `call DWORD PTR [eax+0xc]`.
 */

#include "je_common.h"

class CExoResFile {
public:
    virtual ~CExoResFile();
    virtual void AddRefCount();
    virtual int CloseAsyncFile();
    virtual int CloseFile();

    unsigned char m_pad04[0x20];
    int m_bHeaderLoaded;
    void* m_pKeyList;
    void* m_pResourceList;

    int UnloadHeader();
};

int CExoResFile::UnloadHeader() {
    if (m_bHeaderLoaded) {
        if (m_pResourceList) {
            delete[] (unsigned char*)m_pResourceList;
            m_pResourceList = 0;
        }
        if (m_pKeyList) {
            delete[] (unsigned char*)m_pKeyList;
            m_pKeyList = 0;
        }
        m_bHeaderLoaded = 0;
        CloseFile();
    }
    return 1;
}
