// Function: je_res_00664fb0
// Address:  0x00664fb0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:07:30.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664fb0
/*
 * Notes:
 * SyncFileStreamPosition (VA 0x00664fb0, 43 bytes) is a __stdcall file-stream synchronization helper in the resource and scripting I/O layer (`Resource_Scripting.cpp`). It validates that a buffered file stream is in mode 2, resets its pending buffer offset, and records the current CRT `FILE*` position via `ftell`.
 * 
 * Parameters and Layout:
 * - `pStream` (`[esp+0x4]` on entry, callee-cleaned via `ret 0x4`): Pointer to a `CResFileStream` state block.
 * - `pStream + 0x00`: Underlying CRT `FILE*` handle (`m_pFile`).
 * - `pStream + 0x3c`: Buffered read/write offset (`m_nBufferOffset`), cleared to 0 on sync.
 * - `pStream + 0x40`: Synchronized file byte offset (`m_nFilePosition`), populated with the return value of `ftell(m_pFile)` (VA 0x006b30b7).
 * - `pStream + 0x48`: Stream mode/state tag (`m_nStreamMode`), which must equal 2.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nStatus = -2` (`0xfffffffe`).
 * 2. Checks `pStream->m_nStreamMode == 2`. If not equal, skips the update and returns `-2`.
 * 3. Otherwise clears `pStream->m_nBufferOffset = 0`, calls `ftell(pStream->m_pFile)`, stores the resulting offset in `pStream->m_nFilePosition`, and returns `0`.
 * 
 * Compiler Codegen:
 * - Using a single-exit `int nStatus = -2;` variable causes MSVC 7.1 `/O2` to hoist `mov eax, 0xfffffffe` ahead of `jne` and share the single `pop esi; ret 0x4` epilogue, whereas an early `return -2;` emits a duplicated epilogue.
 */

struct CStreamFileHandle;
extern "C" long __cdecl ftell(CStreamFileHandle* pFile);

struct CResFileStream {
    CStreamFileHandle* m_pFile;
    unsigned char m_pad04[0x38];
    unsigned int m_nBufferOffset;
    long m_nFilePosition;
    unsigned int m_nReserved;
    unsigned int m_nStreamMode;
};

int __stdcall SyncFileStreamPosition(CResFileStream* pStream) {
    int nStatus = -2;
    if (pStream->m_nStreamMode == 2) {
        pStream->m_nBufferOffset = 0;
        pStream->m_nFilePosition = ftell(pStream->m_pFile);
        nStatus = 0;
    }
    return nStatus;
}
