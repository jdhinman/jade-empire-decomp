// Function: je_render_00613ae0
// Address:  0x00613ae0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:27:13.366Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613ae0
/*
 * Notes:
 * ReadStreamChunk is a static internal helper in the Aurora renderer's text/memory stream parser (called via tail-jump from the public dispatcher at 0x00613bb0 when the active stream's FILE* at +0x0 is NULL) that copies up to nMaxBytes characters from the top entry of g_cTextStreamStack into the stream's NUL-terminated scratch line buffer. Parameters: signed int nMaxBytes (__cdecl). It fetches pStream = g_cTextStreamStack.m_pElement[g_cTextStreamStack.m_nNum - 1] (globals at 0x79e864 and 0x79e868) and lazily allocates pStream->m_pLineBuffer (+0x8) via malloc(pStream->m_nBufferCapacity) (+0x14) if NULL, writing a leading NUL byte. A do-while loop copies bytes from m_pReadPtr (+0xc) into m_pLineBuffer[nCount] while nCount < m_nBytesRemaining (+0x10) and nCount < nMaxBytes. Afterward it subtracts nCount from m_nBytesRemaining and updates m_pReadPtr; if m_nBytesRemaining becomes negative, it returns NULL. Otherwise it appends a NUL terminator at m_pLineBuffer[nCount] and returns m_pLineBuffer. Codegen note: defining ReadStreamChunk as static __declspec(noinline) with its same-TU tail-calling dispatcher triggers MSVC 7.1 /O2 /G7 to assign nMaxBytes to callee-saved ebp in the prologue instead of hoisting a post-malloc eax reload.
 */

struct CTextStreamState {
    void* m_pFile;
    int m_nFlags;
    char* m_pLineBuffer;
    char* m_pReadPtr;
    int m_nBytesRemaining;
    int m_nBufferCapacity;
};

struct CTextStreamStack {
    CTextStreamState** m_pElement;
    int m_nNum;
};

extern CTextStreamStack g_cTextStreamStack;
extern "C" void* __cdecl malloc(unsigned int);

static __declspec(noinline) char* __cdecl ReadStreamChunk(int nMaxBytes) {
    CTextStreamState* pStream = g_cTextStreamStack.m_pElement[g_cTextStreamStack.m_nNum - 1];
    char* pRead = pStream->m_pReadPtr;
    int nCount = 0;
    if (pStream->m_pLineBuffer == 0) {
        pStream->m_pLineBuffer = (char*)malloc(pStream->m_nBufferCapacity);
        pStream->m_pLineBuffer[0] = 0;
    }
    do {
        pStream->m_pLineBuffer[nCount++] = *pRead++;
    } while (nCount < pStream->m_nBytesRemaining && nCount < nMaxBytes);
    pStream->m_nBytesRemaining -= nCount;
    pStream->m_pReadPtr = pRead;
    if (pStream->m_nBytesRemaining < 0) {
        return 0;
    }
    pStream->m_pLineBuffer[nCount] = 0;
    return pStream->m_pLineBuffer;
}

char* __cdecl DispatchReadStreamChunk(int nMaxBytes) {
    if (g_cTextStreamStack.m_nNum == 0) {
        return 0;
    }
    CTextStreamState* pTop = g_cTextStreamStack.m_pElement[g_cTextStreamStack.m_nNum - 1];
    if (pTop->m_pFile != 0) {
        return 0;
    }
    return ReadStreamChunk(nMaxBytes);
}
