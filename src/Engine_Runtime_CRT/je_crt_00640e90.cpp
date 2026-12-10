// Function: je_crt_00640e90
// Address:  0x00640e90 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:58:10.358Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640e90
/*
 * Notes:
 * CTgaImageReader::ReadHeaderDimensions reads an 18-byte TGA image header from the underlying resource stream (m_pStream at +0x8) and extracts image width, height, and pixel byte stride. Parameters: implicit this pointer in ecx, plus three output integer pointers pOutWidth, pOutHeight, and pOutBytesPerPixel (__thiscall, ret 0xc). Protected by a /GS stack security cookie around the 18-byte local header buffer aHeader, it checks that m_pStream is non-null and calls m_pStream->ReadBytes(18, aHeader); if either fails it returns 0. Otherwise it unpacks the little-endian 16-bit width at header offset +0xc and height at +0xe into *pOutWidth and *pOutHeight, divides the bits-per-pixel byte at +0x10 by 8 via right shift by 3 into *pOutBytesPerPixel, and returns 1.
 */

struct CResDataStream {
    int ReadBytes(int nNumBytes, void* pDst);
};

struct CTgaImageReader {
    unsigned int m_pad00[2];
    CResDataStream* m_pStream;

    int ReadHeaderDimensions(int* pOutWidth, int* pOutHeight, int* pOutBytesPerPixel);
};

int CTgaImageReader::ReadHeaderDimensions(int* pOutWidth, int* pOutHeight, int* pOutBytesPerPixel) {
    unsigned char aHeader[18];
    if (m_pStream == 0) {
        return 0;
    }
    if (m_pStream->ReadBytes(18, aHeader) == 0) {
        return 0;
    }
    *pOutWidth = *(unsigned short*)(aHeader + 12);
    *pOutHeight = *(unsigned short*)(aHeader + 14);
    *pOutBytesPerPixel = aHeader[16] >> 3;
    return 1;
}
