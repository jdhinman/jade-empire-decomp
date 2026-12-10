// Function: je_crt_00641450
// Address:  0x00641450 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:38:25.628Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641450
/*
 * Notes:
 * CTextureReader::ReadHeader parses a 128-byte (0x80) BioWare TPC/texture file header from the reader's underlying CExoFile stream and unpacks dimensions, pixel encoding, mip metadata, and compressed vs. uncompressed payload sizes into caller-supplied output pointers.
 * 
 * Parameters & Layout:
 * - this (ECX): CTextureReader* containing CExoFile* m_pFile at offset +0x8.
 * - Output parameters (callee-cleaned ret 0x20): pWidth (uint32_t*), pHeight (uint32_t*), pFormat (uint8_t*), pCompressedSize (uint32_t*), pUncompressedSize (uint32_t*), pAlphaMean (float*), pMipBias (float*), and pMipMapCount (uint8_t*).
 * - Local CTextureFileHeader (0x80 bytes on stack, protected by /GS security cookie): m_nDataSize (+0x00, uint32_t), m_fAlphaMean (+0x04, float), m_nWidth (+0x08, uint16_t), m_nHeight (+0x0A, uint16_t), m_nEncoding (+0x0C, uint8_t), m_nMipMapCount (+0x0D, uint8_t), m_bIsCompressed (+0x0F, uint8_t), m_fMipBias (+0x10, float), plus 0x6C reserved bytes.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_pFile is null or m_pFile->Read(0x80, &header) fails.
 * 2. Zero-extends m_nWidth/m_nHeight into *pWidth/*pHeight and copies m_fAlphaMean, m_fMipBias, and m_nMipMapCount.
 * 3. Maps encoding bitflags (0x01 -> 1, 0x02 -> 3, 0x04 -> 4) into *pFormat via an if/else-if chain.
 * 4. Assigns m_nDataSize to *pUncompressedSize (zeroing *pCompressedSize) when m_bIsCompressed is 0, or to *pCompressedSize (zeroing *pUncompressedSize) otherwise, and returns 1.
 * 
 * Codegen Details:
 * Splitting the null-file and failed-read guards into separate if statements keeps the shared early return-0 epilogue inline right after Read(), while the 0x6C byte array inside CTextureFileHeader triggers the exact /GS stack cookie frame (sub esp, 0x84).
 */

struct CTextureFileHeader {
    uint32_t m_nDataSize;
    float m_fAlphaMean;
    uint16_t m_nWidth;
    uint16_t m_nHeight;
    uint8_t m_nEncoding;
    uint8_t m_nMipMapCount;
    uint8_t m_nReserved0E;
    uint8_t m_bIsCompressed;
    float m_fMipBias;
    uint8_t m_aReserved[0x6C];
};

class CExoFile {
public:
    int32_t Read(int32_t nBytes, void* pBuffer);
};

class CTextureReader {
public:
    uint32_t m_pad00[2];
    CExoFile* m_pFile;

    int32_t ReadHeader(
        uint32_t* pWidth,
        uint32_t* pHeight,
        uint8_t* pFormat,
        uint32_t* pCompressedSize,
        uint32_t* pUncompressedSize,
        float* pAlphaMean,
        float* pMipBias,
        uint8_t* pMipMapCount
    );
};

int32_t CTextureReader::ReadHeader(
    uint32_t* pWidth,
    uint32_t* pHeight,
    uint8_t* pFormat,
    uint32_t* pCompressedSize,
    uint32_t* pUncompressedSize,
    float* pAlphaMean,
    float* pMipBias,
    uint8_t* pMipMapCount
) {
    CTextureFileHeader header;
    if (!m_pFile) {
        return 0;
    }
    if (!m_pFile->Read(0x80, &header)) {
        return 0;
    }

    *pWidth = header.m_nWidth;
    *pHeight = header.m_nHeight;
    *pAlphaMean = header.m_fAlphaMean;
    *pMipBias = header.m_fMipBias;
    *pMipMapCount = header.m_nMipMapCount;

    if (header.m_nEncoding & 1) {
        *pFormat = 1;
    } else if (header.m_nEncoding & 2) {
        *pFormat = 3;
    } else if (header.m_nEncoding & 4) {
        *pFormat = 4;
    }

    if (!header.m_bIsCompressed) {
        *pUncompressedSize = header.m_nDataSize;
        *pCompressedSize = 0;
    } else {
        *pUncompressedSize = 0;
        *pCompressedSize = header.m_nDataSize;
    }

    return 1;
}
