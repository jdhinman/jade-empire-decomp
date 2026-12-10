// Function: je_render_005dab40
// Address:  0x005dab40 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:53:22.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dab40
/*
 * Notes:
 * CAurWideTextField::ResizeBuffer grows or truncates the UTF-16 wide-character buffer owned by a renderer text field and resets editing state. Parameters: implicit this pointer in ecx (CAurWideTextField*) and 16-bit signed short nNewLength. The method compares nNewLength against the low 16 bits of m_nLength (offset 0x2c). When nNewLength > (short)m_nLength, it allocates a new buffer of (nNewLength + 1) * 2 bytes via CRT malloc, copies the existing string with wcscpy, frees the old m_pBuffer (offset 0x18), and installs the new pointer. Otherwise, it truncates the existing buffer in place by writing a NUL terminator at m_pBuffer[nNewLength]. On both paths it recomputes m_nLength using wcslen(m_pBuffer) and clears m_nCaretPos (offset 0x34) and m_nScrollOffset (offset 0x40) to zero. MSVC 7.1 /O2 merges stack cleanups for malloc, wcscpy, and free into a single add esp, 0x10.
 */

extern "C" void* malloc(unsigned int nBytes);
extern "C" void free(void* pBlock);
extern "C" unsigned short* wcscpy(unsigned short* pDst, const unsigned short* pSrc);
extern "C" unsigned int wcslen(const unsigned short* pStr);

struct CAurWideTextField {
    unsigned int m_pad00[6];
    unsigned short* m_pBuffer;
    unsigned int m_pad1C[4];
    int m_nLength;
    unsigned int m_pad30;
    int m_nCaretPos;
    unsigned int m_pad38[2];
    int m_nScrollOffset;

    void ResizeBuffer(short nNewLength);
};

void CAurWideTextField::ResizeBuffer(short nNewLength) {
    if (nNewLength > (short)m_nLength) {
        unsigned short* pNewBuf = (unsigned short*)malloc(nNewLength * 2 + 2);
        wcscpy(pNewBuf, m_pBuffer);
        free(m_pBuffer);
        m_pBuffer = pNewBuf;
    } else {
        m_pBuffer[nNewLength] = 0;
    }
    m_nLength = wcslen(m_pBuffer);
    m_nCaretPos = 0;
    m_nScrollOffset = 0;
}
