// Function: je_res_0064fad0
// Address:  0x0064fad0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:39:35.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fad0
/*
 * Notes:
 * Services a loaded binary texture (`TXB`) resource in `CResTXB` (`.\restxb.cpp`), validating the 128-byte binary header, initializing pixel and trailer pointers, and recording uncompressed versus compressed payload sizes.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CResTXB` (derives from `CRes`).
 *   - `+0x10`: `void* m_pRawData` (raw resource buffer).
 *   - `+0x18`: `unsigned int m_nRawSize` (total byte length of the raw buffer).
 *   - `+0x28`: `int m_bIsCompressed` (set to `1` if the header indicates compressed pixel data).
 *   - `+0x2c`: `int m_bServiced` (set to `1` once serviced).
 *   - `+0x30`: `unsigned int m_nUncompressedSize`.
 *   - `+0x34`: `unsigned int m_nCompressedSize`.
 *   - `+0x38`: `unsigned int m_nTrailerSize` (`m_nRawSize - m_pHeader->m_nDataSize - 0x80`).
 *   - `+0x3c`: `unsigned char* m_pPixelData` (`(unsigned char*)m_pRawData + 0x80`).
 *   - `+0x40`: `STxbHeader* m_pHeader` (`m_nDataSize` at `+0x00`, `m_bCompressed` byte at `+0x0f`).
 *   - `+0x44`: `unsigned char* m_pTrailerData` (`m_pPixelData + m_pHeader->m_nDataSize`).
 * 
 * Algorithm and edge cases:
 * - Returns `0` if `m_pRawData` is null; returns `1` immediately if already serviced (`m_bServiced != 0`).
 * - Returns `0` if `m_pHeader` or `m_pPixelData` was already populated.
 * - Sets `m_pHeader = (STxbHeader*)m_pRawData` and logs an error via `g_pResApp->m_pLogger->LogError(281, ".\\restxb.cpp", "Bad binary texture format!")` (0x005a3290) if `m_pHeader->m_nDataSize <= 0`.
 * - Points `m_pPixelData` past the `0x80`-byte header, populates either `m_nUncompressedSize` or `m_nCompressedSize` (and `m_bIsCompressed = 1`) based on `m_pHeader->m_bCompressed`, computes `m_pTrailerData` and `m_nTrailerSize`, marks `m_bServiced = 1`, and returns `1`.
 * 
 * Compiler codegen notes:
 * - Splitting `m_pHeader` and `m_pPixelData` into separate early `return 0;` checks places the `xor eax, eax; pop esi; ret` epilogue inline before the main body rather than hoisting it to the function tail.
 */

struct CResLogger {
    void LogError(int nLine, const char* sFile, const char* sMessage);
};

struct CResApp {
    unsigned char m_pad00[0x8];
    CResLogger* m_pLogger;
};

extern CResApp* g_pResApp;

struct STxbHeader {
    unsigned int m_nDataSize;
    unsigned char m_pad04[0xb];
    unsigned char m_bCompressed;
};

class CResTXB {
public:
    unsigned char m_pad00[0x10];
    void* m_pRawData;
    unsigned char m_pad14[0x4];
    unsigned int m_nRawSize;
    unsigned char m_pad1c[0xc];
    int m_bIsCompressed;
    int m_bServiced;
    unsigned int m_nUncompressedSize;
    unsigned int m_nCompressedSize;
    unsigned int m_nTrailerSize;
    unsigned char* m_pPixelData;
    STxbHeader* m_pHeader;
    unsigned char* m_pTrailerData;

    int OnResourceServiced();
};

int CResTXB::OnResourceServiced() {
    if (!m_pRawData) {
        return 0;
    }
    if (m_bServiced) {
        return 1;
    }
    if (m_pHeader) {
        return 0;
    }
    if (m_pPixelData) {
        return 0;
    }

    m_pHeader = (STxbHeader*)m_pRawData;
    if (m_pHeader->m_nDataSize <= 0) {
        g_pResApp->m_pLogger->LogError(281, ".\\restxb.cpp", "Bad binary texture format!");
    }

    m_pPixelData = (unsigned char*)m_pRawData + 0x80;
    if (!m_pHeader->m_bCompressed) {
        m_nUncompressedSize = m_pHeader->m_nDataSize;
        m_nCompressedSize = 0;
    } else {
        m_bIsCompressed = 1;
        m_nUncompressedSize = 0;
        m_nCompressedSize = m_pHeader->m_nDataSize;
    }

    m_pTrailerData = m_pPixelData + m_pHeader->m_nDataSize;
    m_nTrailerSize = m_nRawSize - m_pHeader->m_nDataSize - 0x80;
    m_bServiced = 1;
    return 1;
}
