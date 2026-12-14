// Function: je_render_00626080
// Address:  0x00626080 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:04:53.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626080
/*
 * Notes:
 * CRenderString::c_str returns the live character data of an MSVC 2003 small-string object stored at offset 0x10. The 16-byte buffer and the heap pointer share that address. m_nSize is at +0x20 and m_nCapacity at +0x24. When capacity is below 16 the characters are inline and the function returns the address of the buffer. When capacity is 16 or more, the dword at +0x10 is a pointer to the heap buffer and that pointer is returned. The test is unsigned, so a huge capacity still takes the heap path. Callers in the renderer use this as the C string for a path, shader name, or similar asset key. Do not write into the returned pointer when capacity is below 16 without going through the string, because the buffer is inside the object. A capacity of exactly 16 means the heap pointer is live, matching the Dinkumware _BUF_SIZE of 16.
 */

struct CRenderString {
    char m_pad0[0x10];
    union {
        char m_szBuf[16];
        char* m_pPtr;
    };
    unsigned int m_nSize;
    unsigned int m_nCapacity;

    const char* c_str();
};

const char* CRenderString::c_str()
{
    if (m_nCapacity >= 16)
        return m_pPtr;
    return m_szBuf;
}
