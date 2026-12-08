// Function: je_crt_00514620
// Address:  0x00514620 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:51:35.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00514620
/*
 * Notes:
 * sub_00514620 is the conditional dispose routine of an engine object that can live either in a pooled debug block or in ordinary storage. Its single stack argument is a flags byte; mask 2 means the object sits behind a PoolHeader (the word at this-4 carries the pool size, and the header address, not the object address, is what the allocator tracks), mask 1 means the storage must actually be released. In the pooled path the function reports the block to the diagnostic realloc shim with four arguments (the object pointer, the suggested payload size 0x1f0, the stored pool size, and a source-file name global pushed as an address), then frees the header through the pool free only when the free bit is set, and finally returns the header address so the caller can hand it back to the pool manager. In the ordinary path it runs the object's destructor body through a direct thiscall on this and frees the block only when the free bit is set, returning the object address unchanged. The two separate epilogues follow directly from that split: the pooled path must carry the header address in edi across both calls, so it saves and restores edi and returns that register, while the ordinary path never touches edi, pops only esi and ebx and returns esi. Calling conventions are visible in the bytes and matter for any caller-side work: the realloc shim is __stdcall and cleans its four stack arguments, whereas both frees are __cdecl and are each followed by add esp,4. The realloc shim is not the CRT realloc but a debug allocation tracker that also records the source file, which is why the size is a suggestion and the original pool size is passed along.
 */

#include "je_common.h"

extern char g_file514[];

extern "C" void __stdcall dbg_realloc(void* p, int size, int hdr, void* file);
extern "C" void pool_free(void* hdr);
extern "C" void block_free(void* p);

struct PoolHeader {
    int m_nPoolSize;
};

struct Blk {
    void obj_method();

    void* sub_00514620(unsigned char flags);
};

void* Blk::sub_00514620(unsigned char flags)
{
    if (flags & 2)
    {
        PoolHeader* pHeader = (PoolHeader*)this - 1;
        dbg_realloc(this, 0x1f0, pHeader->m_nPoolSize, (void*)g_file514);
        if (flags & 1)
            pool_free(pHeader);
        return pHeader;
    }
    obj_method();
    if (flags & 1)
        block_free(this);
    return this;
}
