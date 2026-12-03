// Function: je_render_005d6b10
// Address:  0x005d6b10 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:39:58.091Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6b10
/*
 * Notes:
 * LoadTGADimensions (0x005d6b10, 215 bytes) is a __cdecl renderer helper that loads a TGA texture resource by name and returns its pixel/data handle alongside its dimensions. It heap-allocates a 0x20-byte CResTGA object via new CResTGA(szName, 0), constructing the 16-byte CResRef value argument directly in the outgoing stack slot under an EH frame. If allocation fails it returns 0; if ReadHeader() returns 0 it deletes the polymorphic CResTGA via its virtual scalar deleting destructor and returns 0. On success it queries local nWidth, nHeight, and uint8_t nBpp through GetDimensions(&nWidth, &nHeight, &nBpp), writes width and height to the caller out-pointers, converts bits-per-pixel to bytes-per-pixel via logical right shift by 3 (nBpp >> 3), and tail-returns pTga->Finish(). Modders supplying custom TGA textures must ensure valid 24-bit or 32-bit headers since bits-per-pixel is divided by 8.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CResRef {
    char m_szResRef[16];
    CResRef(const char* szName);
};

struct CResTGA {
    int32_t m_nData[7];

    CResTGA(CResRef resRef, int32_t nFlag);
    virtual ~CResTGA();

    int32_t ReadHeader();
    void GetDimensions(int32_t* pWidth, int32_t* pHeight, uint8_t* pBpp);
    int32_t Finish();
};

int32_t LoadTGADimensions(const char* szName, int32_t* pWidth, int32_t* pHeight, uint32_t* pBytesPerPixel) {
    CResTGA* pTga = new CResTGA(szName, 0);
    if (pTga == 0) {
        return 0;
    }
    if (!pTga->ReadHeader()) {
        delete pTga;
        return 0;
    }
    int32_t nWidth;
    int32_t nHeight;
    uint8_t nBpp;
    pTga->GetDimensions(&nWidth, &nHeight, &nBpp);
    *pWidth = nWidth;
    *pHeight = nHeight;
    *pBytesPerPixel = nBpp >> 3;
    return pTga->Finish();
}
