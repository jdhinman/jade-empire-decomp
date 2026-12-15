// Function: je_render_005c0110
// Address:  0x005c0110 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:29:09.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0110
/*
 * Notes:
 * Role and Subsystem:
 * LoadAuroraModel (Aurora_Renderer_D3D9.cpp) loads an Aurora 3D model resource by name while preserving and restoring the global parser state (`g_ParserState`), deduplicating against already-loaded models in `g_aLoadedModels` by case-insensitive name comparison, and registering newly loaded models.
 * 
 * Parameters and Key Struct Offsets:
 * - `pName` (`const char*`), `nArg1` (`int32_t`), `nArg2` (`int32_t`), `__cdecl` returning `CAuroraModel*`.
 * - `CAuroraParserState` (288 bytes = `0x120`): contains a `0x114`-byte buffer/header (`m_szBuffer`, triggering `/GS`) followed by a 12-byte `CExoArrayListRaw m_aEntries` at `+0x114` (`m_pElements`, `m_nCount`, `m_nAllocated`).
 * - `CAuroraModel`: stores its null-terminated model name at `+0x08` (`m_szName`).
 * - `g_aLoadedModels`: global array of `CAuroraModel*` (`m_pElements`, `m_nCount`, `m_nAllocated`).
 * 
 * Algorithm and Side Effects:
 * 1. Returns `0` immediately if `pName == 0`.
 * 2. Snapshots `g_ParserState` into a stack-allocated `CAuroraParserState savedState` and calls `g_ParserState.Reset()`.
 * 3. Queries `GetResourceManager()->RequestModel(pName, nArg1, nArg2)`. If non-null, extracts `pResult = pRes->GetModel()`.
 * 4. Scans `g_aLoadedModels` for a distinct model (`pExisting != pResult`) with `_stricmp(pExisting->m_szName, pResult->m_szName) == 0`. On match, releases and frees the newly loaded duplicate (`pResult->Release(); FreeAuroraModel(pResult);`) and substitutes `pExisting`; otherwise calls `RegisterAuroraModel(pResult)`.
 * 5. Restores `g_ParserState = savedState` and destroys `savedState`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /GS /EHsc` allocates `sub esp, 0x124` (`0x120` for `savedState` + 4-byte `/GS` security cookie) with a 2-state SEH unwind map covering `~CAuroraParserState()` (state 0) and `m_aEntries` (state 1). Splitting `GetResourceManager()` into a local `pResMgr` and inlining `~CAuroraParserState()` with a C++-linkage deallocator reproduces all 88/88 instructions including the shared `add esp, 4` tail.
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);
extern void __cdecl FreeArrayBuffer(void* p);

class CAuroraModel {
public:
    unsigned char m_pad00[0x8];
    char m_szName[0x40];

    void Release();
};

class CModelArray {
public:
    CAuroraModel** m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;
};

extern CModelArray g_aLoadedModels;

class CExoArrayListRaw {
public:
    void* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    ~CExoArrayListRaw() {
        if (m_pElements) {
            FreeArrayBuffer(m_pElements);
        }
    }
};

class CAuroraParserState {
public:
    char m_szBuffer[0x114];
    CExoArrayListRaw m_aEntries;

    CAuroraParserState(const CAuroraParserState& rhs);
    __forceinline ~CAuroraParserState() {
        Reset();
    }
    CAuroraParserState& operator=(const CAuroraParserState& rhs);
    void Reset();
};

extern CAuroraParserState g_ParserState;

class CResourceHandle {
public:
    CAuroraModel* GetModel();
};

class CResourceManager {
public:
    CResourceHandle* RequestModel(const char* pName, int32_t nArg1, int32_t nArg2);
};

extern CResourceManager* __cdecl GetResourceManager();
extern void __cdecl RegisterAuroraModel(CAuroraModel* pModel);
extern void __cdecl FreeAuroraModel(CAuroraModel* pModel);

CAuroraModel* __cdecl LoadAuroraModel(const char* pName, int32_t nArg1, int32_t nArg2) {
    if (!pName) {
        return 0;
    }

    CAuroraModel* pResult = 0;
    CAuroraParserState savedState(g_ParserState);
    g_ParserState.Reset();

    CResourceManager* pResMgr = GetResourceManager();
    CResourceHandle* pRes = pResMgr->RequestModel(pName, nArg1, nArg2);
    if (pRes) {
        pResult = pRes->GetModel();
        if (pResult) {
            int32_t bDuplicate = 0;
            for (int32_t i = 0; i < g_aLoadedModels.m_nCount; ++i) {
                CAuroraModel* pExisting = g_aLoadedModels.m_pElements[i];
                if (pExisting != pResult && _stricmp(pExisting->m_szName, pResult->m_szName) == 0) {
                    pResult->Release();
                    FreeAuroraModel(pResult);
                    pResult = g_aLoadedModels.m_pElements[i];
                    bDuplicate = 1;
                    break;
                }
            }
            if (!bDuplicate) {
                RegisterAuroraModel(pResult);
            }
        }
    }

    g_ParserState = savedState;
    return pResult;
}
