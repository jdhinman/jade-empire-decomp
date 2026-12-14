// Function: je_render_00628f60
// Address:  0x00628f60 (507 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:05:23.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628f60
/*
 * Notes:
 * Loads an Aurora `.mdl`/`.mdx` model resource by name, validating binary header version/platform tags and dispatching either to the binary model loader or the ASCII fallback parser (CAuroraModelManager::LoadModel, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX and `const char* szModelName` at [esp+0x4] (`ret 0x4`), returning the root model object pointer (or NULL on failure).
 * 
 * Algorithm & Side Effects:
 * 1. Increments global g_nModelLoadCount (0x0079e14c) and requests `.mdl` and `.mdx` resources via RequestResource (0x00613cd0), retrying `.mdx` once if NULL; returns NULL if `.mdl` is missing.
 * 2. Demands the 4-byte `.mdl` header via DemandResourceBytes (0x00613900).
 * 3. Binary model path (`pHeader[0] == 0`): decodes `nAuroraVer = pHeader[2] & ~0x80` and `nPlatform = (pHeader[2] & 0x80) != 0`. Formats diagnostic warnings into a 512-byte stack buffer if `nAuroraVer != 7` or `nPlatform != 1` (expected `"xbox"`). Releases the header bytes, invokes LoadBinaryModel (0x00628d30), extracts the root object via GetRootObject (0x005a2720), formats `"%s-a"` into a 32-byte stack buffer, releases both resources (0x00613da0), and returns the root object.
 * 4. ASCII model path (`pHeader[0] != 0`): discards `.mdx`/`.mdl` resources (0x00613e20), calls g_pAsciiModelLoader->BeginParse() (0x005d8880), formats `.mat`/`.mdl` filenames into a 128-byte buffer, reads g_pLastParsedModel (0x0076edb8), calls EndParse() (0x005d8a00), and returns the fallback model.
 * 
 * Codegen Notes:
 * - Using `nVerByte & ~0x80` and `(nVerByte & 0x80) != 0` reproduces MSVC 7.1's `movzx ecx, al; and cl, 0x7f; shr al, 7` sequence and exact scratch-register phase across all 160/160 instructions with `/GS` cookie protection (`sub esp, 0x2ac`).
 */

#include "je_common.h"

extern int g_nModelLoadCount;
extern void* g_pLastParsedModel;

class CAsciiModelLoader {
public:
    void BeginParse();
    void EndParse();
};
extern CAsciiModelLoader* g_pAsciiModelLoader;

class CAuroraBinaryModel {
public:
    void* GetRootObject();
};

extern void* __cdecl RequestResource(const char* szName, const char* szExt, int nParam2, int nParam3);
extern void* __cdecl DemandResourceBytes(int nSize, void* pRes);
extern void __cdecl ReleaseResourceBytes(void* pRes, void* pData);
extern void __cdecl ReleaseResource(void* pRes);
extern void __cdecl DiscardResource(void* pRes, int nFlag);
extern const char* __cdecl GetAuroraVersionName(int nVersion);
extern void __cdecl SafeSnprintf(char* szBuf, int nBufSize, const char* szFmt, ...);

class CAuroraModelManager {
public:
    CAuroraBinaryModel* LoadBinaryModel(void* pMdlRes, void* pMdxRes, int nParam2, const char* szModelName);
    void* LoadModel(const char* szModelName);
};

void* CAuroraModelManager::LoadModel(const char* szModelName) {
    char szAnimName[32];
    char szFileName[128];
    char szErrorBuf[512];

    g_nModelLoadCount++;
    void* pMdlRes = RequestResource(szModelName, ".mdl", 0, 1);
    void* pMdxRes = RequestResource(szModelName, ".mdx", 0, 1);
    if (pMdxRes == 0) {
        RequestResource(szModelName, ".mdx", 0, 1);
    }
    if (pMdlRes == 0) {
        return 0;
    }

    unsigned char* pHeader = (unsigned char*)DemandResourceBytes(4, pMdlRes);
    if (pHeader == 0) {
        return 0;
    }

    if (pHeader[0] == 0) {
        unsigned char nVerByte = pHeader[2];
        int nAuroraVer = nVerByte & ~0x80;
        unsigned char nPlatform = (nVerByte & 0x80) != 0;

        if (nAuroraVer != 7) {
            SafeSnprintf(
                szErrorBuf,
                512,
                "Bad aurora version in binary model.  Engine expects %s, model %s is %s",
                GetAuroraVersionName(7),
                szModelName,
                GetAuroraVersionName(nAuroraVer));
        }

        if (nPlatform != 1) {
            SafeSnprintf(
                szErrorBuf,
                512,
                "Bad platform version in binary model.  Engine expects %s, model %s is %s",
                "xbox",
                szModelName,
                nPlatform ? "xbox" : "pc");
        }

        ReleaseResourceBytes(pMdlRes, pHeader);
        CAuroraBinaryModel* pModel = LoadBinaryModel(pMdlRes, pMdxRes, 0, szModelName);
        if (pModel == 0) {
            return 0;
        }
        void* pRoot = pModel->GetRootObject();
        SafeSnprintf(szAnimName, 32, "%s-a", szModelName);
        ReleaseResource(pMdxRes);
        ReleaseResource(pMdlRes);
        return pRoot;
    }

    if (pMdxRes != 0) {
        DiscardResource(pMdxRes, 0);
    }
    ReleaseResourceBytes(pMdlRes, pHeader);
    DiscardResource(pMdlRes, 0);
    g_pAsciiModelLoader->BeginParse();
    SafeSnprintf(szFileName, 128, "%s%s", szModelName, ".mat");
    SafeSnprintf(szFileName, 128, "%s%s", szModelName, ".mdl");
    void* pFallback = g_pLastParsedModel;
    g_pAsciiModelLoader->EndParse();
    return pFallback;
}
