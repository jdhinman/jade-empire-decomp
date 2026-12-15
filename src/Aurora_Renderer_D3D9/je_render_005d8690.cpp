// Function: je_render_005d8690
// Address:  0x005d8690 (369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:29:59.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8690
/*
 * Notes:
 * CAurMaterialManager::LoadBinaryMaterial(const char* szName) loads a compiled binary material (`.mab`) in the Aurora D3D9 renderer, falling back to text material loading if no binary asset exists.
 * 
 * Parameters & Layout:
 * - `this` (ECX): CAurMaterialManager instance.
 * - `szName` ([esp+0x130]): Base material resource name without extension.
 * - `CAurMaterial`: 0x124-byte (292-byte, 0x49 dwords) material descriptor initialized by its constructor and finalized via `PostLoad()`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `OpenMaterialFile(szName, ".mab", 0, 1)`; if null, falls back immediately to `LoadTextMaterial(szName)`.
 * 2. Reads a 4-byte header chunk containing the serialized struct size and releases the chunk. If the chunk read fails, closes the file and returns null.
 * 3. Validates `nSize == 0x124`; on mismatch, formats `"Bad binary material %s.mab.  Size is %d, but engine expects %d."` into a 256-byte stack buffer, closes the file, and returns null.
 * 4. Reads the 0x124-byte payload chunk; on failure, closes the file and returns null.
 * 5. Copies the raw payload into a temporary heap buffer (`new unsigned char[0x124]`), constructs a fresh `CAurMaterial` via `new CAurMaterial()`, copies the 0x124 bytes over the constructed object, deletes the temporary buffer, releases the file chunk, closes the file, calls `pMaterial->PostLoad()`, and returns `pMaterial`.
 * 
 * Codegen Notes:
 * The 256-byte `szError` buffer triggers MSVC 7.1 `/GS` stack cookie protection and a 0x110-byte local frame, while `new CAurMaterial()` sets up SEH state 0 around the constructor call and emits two `rep movsd` (`ecx = 0x49`) block copies.
 */

#include <string.h>

extern "C" {
    void* OpenMaterialFile(const char* szName, const char* szExt, int nFlags, int bBinary);
    void* ReadFileChunk(unsigned int nBytes, void* pFile);
    void ReleaseFileChunk(void* pFile, void* pData);
    void CloseMaterialFile(void* pFile, int bKeepOpen);
    void FormatLogMessage(char* szOut, int nMaxLen, const char* szFmt, ...);
}

class CAurMaterial {
public:
    CAurMaterial();
    void PostLoad();

    unsigned char m_data[0x124];
};

class CAurMaterialManager {
public:
    CAurMaterial* LoadTextMaterial(const char* szName);
    CAurMaterial* LoadBinaryMaterial(const char* szName);
};

CAurMaterial* CAurMaterialManager::LoadBinaryMaterial(const char* szName) {
    void* pFile = OpenMaterialFile(szName, ".mab", 0, 1);
    if (!pFile) {
        return LoadTextMaterial(szName);
    }

    int* pSize = (int*)ReadFileChunk(4, pFile);
    if (!pSize) {
        CloseMaterialFile(pFile, 0);
        return 0;
    }

    int nSize = *pSize;
    ReleaseFileChunk(pFile, pSize);

    if (nSize != sizeof(CAurMaterial)) {
        char szError[256];
        FormatLogMessage(szError, 256, "Bad binary material %s.mab.  Size is %d, but engine expects %d.", szName, nSize, sizeof(CAurMaterial));
        CloseMaterialFile(pFile, 0);
        return 0;
    }

    void* pRawData = ReadFileChunk(sizeof(CAurMaterial), pFile);
    if (!pRawData) {
        CloseMaterialFile(pFile, 0);
        return 0;
    }

    unsigned char* pCopy = new unsigned char[sizeof(CAurMaterial)];
    memcpy(pCopy, pRawData, sizeof(CAurMaterial));

    CAurMaterial* pMaterial = new CAurMaterial();
    memcpy(pMaterial, pCopy, sizeof(CAurMaterial));

    delete[] pCopy;
    ReleaseFileChunk(pFile, pRawData);
    CloseMaterialFile(pFile, 0);

    pMaterial->PostLoad();
    return pMaterial;
}
