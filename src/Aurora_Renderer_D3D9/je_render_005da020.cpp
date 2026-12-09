// Function: je_render_005da020
// Address:  0x005da020 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:23:38.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da020
/*
 * Notes:
 * Shuts down and releases all Direct3D 9 render textures, the shader cache, and the global texture lookup map during renderer teardown. Called from the D3D9 renderer shutdown routine (0x005ff670).
 * 
 * Globals and layout:
 * - `g_aRenderTextures`: global `CSimpleArray<CRenderTexture*>` containing `m_pData` (`CRenderTexture**`), `m_nNum` (current element count), and `m_nAllocated` (allocated slot count).
 * - `g_TextureMap`: global `CTextureMap` cleared via `CTextureMap::Clear` (0x00647770).
 * 
 * Algorithm and side effects:
 * - Iterates backward from `g_aRenderTextures.m_nNum - 1` down to `0`, skipping null slots and invoking `delete pTex` (`CRenderTexture::~CRenderTexture` at 0x005d9e60 followed by `operator delete` at 0x006b2306) on every non-null texture entry.
 * - Calls `ShutdownShaderCache()` (0x005da9f0) and `g_TextureMap.Clear()` (0x00647770).
 * - Calls the inlined `g_aRenderTextures.SetSize(0)` helper, which resets `m_nAllocated` and `m_pData` to zero/null, frees the old backing array with `free` (0x006b423a) if non-null, and sets `m_nNum = 0`.
 * 
 * Compiler codegen notes:
 * - Because `nNewSize == 0` is constant-propagated into `CSimpleArray::SetSize(0)`, MSVC 7.1 eliminates the `malloc` branch and folds `nCopy = (nOldNum > 0) ? 0 : nOldNum` into the branchless mask idiom `xor ecx, ecx; cmp eax, ebp; setg cl; sub ecx, 1; and ecx, eax` (keeping the copy loop structurally present even though `nCopy <= 0` whenever `nOldNum >= 0`, so the loop never executes for valid counts).
 * - Zero is hoisted into `ebp` (`xor ebp, ebp`) and reused across all null checks, zero stores, and loop bounds; no stack frame beyond the three saved callee-saved registers (`ebp`, `esi`, `edi`) is needed.
 */

extern "C" void* malloc(unsigned int nBytes);
extern "C" void free(void* pMem);

struct CRenderTexture {
    ~CRenderTexture();
};

template <typename T>
struct CSimpleArray {
    T* m_pData;
    int m_nNum;
    int m_nAllocated;

    void SetSize(int nNewSize) {
        T* pOldData = m_pData;
        int nOldNum = m_nNum;
        m_nAllocated = nNewSize;
        if (nNewSize > 0) {
            m_pData = (T*)malloc(nNewSize * sizeof(T));
        } else {
            m_pData = 0;
        }
        int nCopy = (nOldNum > nNewSize) ? nNewSize : nOldNum;
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOldData[i];
        }
        if (pOldData) {
            free(pOldData);
        }
        m_nNum = nNewSize;
    }
};

struct CTextureMap {
    void Clear();
};

extern CSimpleArray<CRenderTexture*> g_aRenderTextures;
extern CTextureMap g_TextureMap;
extern void ShutdownShaderCache();

void ShutdownRenderTextures() {
    for (int i = g_aRenderTextures.m_nNum - 1; i >= 0; --i) {
        CRenderTexture* pTex = g_aRenderTextures.m_pData[i];
        if (pTex) {
            delete pTex;
        }
    }
    ShutdownShaderCache();
    g_TextureMap.Clear();
    g_aRenderTextures.SetSize(0);
}
