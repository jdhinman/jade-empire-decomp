// Function: je_render_00598e00
// Address:  0x00598e00 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:03:57.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598e00
/*
 * Notes:
 * Role & Subsystem:
 * LoadTextureImageData is a texture asset loader dispatch routine in the Aurora Engine D3D9 renderer (Aurora_Renderer_D3D9). It attempts to load an image via the registered DDS loader function pointer first, falling back to the TGA loader function pointer if DDS loading returns null, and maps the resulting pixel depth and compression flags to an internal renderer pixel format enum.
 * 
 * Parameters & Key Struct Layout:
 * - szFilename (const char*): Resource/texture name passed to the format loaders.
 * - pWidth, pHeight, pBpp (int*): Output texture dimensions and bytes-per-pixel.
 * - pCompression, pDataSize (int*): Zero-initialized before calling g_pfnLoadDDSData; pCompression receives the DDS compression flag and pDataSize receives total byte size (computed as width * height * bpp on the TGA path).
 * - pArg7, pArg8, pArg10, pArg11 (int*): Additional metadata pointers forwarded to g_pfnLoadDDSData.
 * - pFormat (int*): Receives internal renderer format code (compressed: 3->7, 4->8; uncompressed/TGA: 1->3, 3->1, 4->0).
 * - pIsDDS (unsigned char*): Set to 1 on the DDS load path.
 * - pMipCount (short*): Receives sign-extended mipmap count from DDS loading.
 * - Return value (void*): Pointer to allocated raw pixel/surface buffer returned by g_pfnLoadDDSData or g_pfnLoadTGAData, or null on failure.
 * 
 * Algorithm & Side Effects:
 * 1. Clears *pCompression = 0 and *pDataSize = 0.
 * 2. Invokes g_pfnLoadDDSData with stack-local signed char outputs cBpp and cMipCount. On non-null return, sign-extends cBpp into *pBpp and cMipCount into *pMipCount, sets *pIsDDS = 1, selects *pFormat via switch(*pBpp) depending on *pCompression, and returns pData.
 * 3. Otherwise invokes g_pfnLoadTGAData; on non-null return, maps *pBpp to *pFormat, computes *pDataSize = (*pWidth) * (*pHeight) * (*pBpp), and returns pData.
 * 
 * Compiler Codegen Details:
 * Returning void* pData preserves the return pointer in eax across every switch branch, forcing MSVC 7.1 (/O2 /G7) to use ecx/edx/edi for the switch dispatch, pack cBpp onto the dead pCompression argument slot, allocate a single push ecx slot for cMipCount, and tail-duplicate the TGA *pDataSize calculation across all 149 instructions.
 */

typedef void* (__cdecl *PfnLoadDDSData)(
    const char* szFilename,
    int* pWidth,
    int* pHeight,
    char* pBpp,
    int* pCompression,
    int* pDataSize,
    int* pArg7,
    int* pArg8,
    int* pArg10,
    int* pArg11,
    char* pMipCount
);

typedef void* (__cdecl *PfnLoadTGAData)(
    const char* szFilename,
    int* pWidth,
    int* pHeight,
    int* pBpp
);

extern PfnLoadDDSData g_pfnLoadDDSData;
extern PfnLoadTGAData g_pfnLoadTGAData;

void* __cdecl LoadTextureImageData(
    const char* szFilename,
    int* pWidth,
    int* pHeight,
    int* pBpp,
    int* pCompression,
    int* pDataSize,
    int* pArg7,
    int* pArg8,
    int* pFormat,
    int* pArg10,
    int* pArg11,
    unsigned char* pIsDDS,
    short* pMipCount
) {
    char cBpp;
    char cMipCount;
    *pCompression = 0;
    *pDataSize = 0;
    void* pData = g_pfnLoadDDSData(szFilename, pWidth, pHeight, &cBpp, pCompression, pDataSize, pArg7, pArg8, pArg10, pArg11, &cMipCount);
    if (pData != 0) {
        *pBpp = cBpp;
        *pMipCount = cMipCount;
        *pIsDDS = 1;
        if (*pCompression != 0) {
            switch (*pBpp) {
            case 3:
                *pFormat = 7;
                break;
            case 4:
                *pFormat = 8;
                break;
            }
        } else {
            switch (*pBpp) {
            case 1:
                *pFormat = 3;
                break;
            case 3:
                *pFormat = 1;
                break;
            case 4:
                *pFormat = 0;
                break;
            }
        }
        return pData;
    }

    pData = g_pfnLoadTGAData(szFilename, pWidth, pHeight, pBpp);
    if (pData != 0) {
        switch (*pBpp) {
        case 1:
            *pFormat = 3;
            break;
        case 3:
            *pFormat = 1;
            break;
        case 4:
            *pFormat = 0;
            break;
        }
        *pDataSize = (*pWidth) * (*pHeight) * (*pBpp);
    }
    return pData;
}
