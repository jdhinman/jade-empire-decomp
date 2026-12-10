// Function: je_render_00628750
// Address:  0x00628750 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:24:32.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628750
/*
 * Notes:
 * CMeshLoader::FixupMeshBuffers (VA 0x00628750, 272 bytes) performs Direct3D 9 mesh buffer upload and shader binding during asset load (__thiscall, `ret 0xc`), converting legacy Xbox push-buffer geometry to 16-bit index buffers when raw index tokens are absent.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`): `CMeshLoader*` forwarded directly to `FixupVertexBuffers` (0x00627920).
 * - `pMesh` (`[esp+0x4]`, preserved in `ebx`): `CMeshData*`:
 *   - `+0x98`: `int32_t m_nIndexCount` (number of 16-bit indices; byte size is `m_nIndexCount * 2`)
 *   - `+0x9c`: `uint32_t m_nIndexDataOffset` (byte offset into the loaded raw index stream `nIndexBase`)
 *   - `+0xa0`: `int32_t m_nIndexToken` (D3D9 index buffer handle; `-1` when not present in raw form)
 *   - `+0xf4`: `void* m_pShader` (resolved shader pointer)
 *   - `+0xf8`: `int32_t m_nShaderToken` (shader table handle; `-1` if unbound)
 *   - `+0x118`: `uint32_t m_nPushBufferOffset` (byte offset into the Xbox push-buffer stream `nPushBase`)
 *   - `+0x11c`: `int32_t m_nPushBufferSize` (positive when push-buffer geometry is available)
 * - `nIndexBase`, `nPushBase` (`[esp+0x8]`, `[esp+0x0c]`): base addresses of loaded raw index and push-buffer streams.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `FixupVertexBuffers(pMesh, nIndexBase, nPushBase)` (0x00627920).
 * 2. If `m_nIndexCount > 0 && m_nIndexToken == -1`: when `m_nPushBufferSize > 0`, allocates an index buffer via `CreateIndexBuffer(1, m_nIndexCount * 2, 0x40, 0, &m_nIndexToken)` (0x005c7e70), locks with flag `0x2000` (`LockIndexBuffer` 0x005c7f70), converts via `ConvertPushBufferToIndices` (0x00627a20), and binds via `pMesh->SetIndexBufferToken` (0x005ab7f0); otherwise logs `"!!!!! Invalid index token and NO push buffer either!"` via `OutputDebugStringA`.
 * 3. Else if `m_nIndexToken != -1`, creates/locks the buffer with flags `0`, copies `m_nIndexCount * 2` bytes from `m_nIndexDataOffset + nIndexBase` via inline `memcpy`, unlocks (`0x005c8040`), and binds via `SetIndexBufferToken`.
 * 4. If `m_nShaderToken != -1`, resolves `m_pShader = g_pShaderManager->ResolveShader(0, m_nShaderToken)` (0x005d8cd0 on global 0x0079bb88).
 * 
 * Compiler Codegen Notes:
 * - Reading `pMesh->m_nIndexToken` through an inline `GetIndexToken()` getter (or local) before `LockIndexBuffer` plus hoisting `m_nIndexDataOffset` before `CreateIndexBuffer` aligns MSVC 7.1's `/O2 /G7` scratch-register phase and `lea ecx, [eax+eax*1]` across all 94 instructions.
 */

#include "je_common.h"
#include <windows.h>
#include <string.h>

struct CMeshData {
    uint8_t m_pad00[0x98];
    int32_t m_nIndexCount;
    uint32_t m_nIndexDataOffset;
    int32_t m_nIndexToken;
    uint8_t m_padA4[0x50];
    void* m_pShader;
    int32_t m_nShaderToken;
    uint8_t m_padFC[0x1c];
    uint32_t m_nPushBufferOffset;
    int32_t m_nPushBufferSize;

    int32_t GetIndexToken() const { return m_nIndexToken; }
    void SetIndexBufferToken(int32_t nToken);
};

struct CShaderManager {
    void* ResolveShader(int32_t nMode, int32_t nToken);
};

extern CShaderManager* g_pShaderManager;

extern "C" {
    int32_t CreateIndexBuffer(int32_t nType, int32_t nSizeBytes, int32_t nFlags, int32_t nUnused, int32_t* pOutToken);
    void* LockIndexBuffer(int32_t nToken, int32_t nOffset, int32_t nSize, int32_t nLockFlags);
    int32_t ConvertPushBufferToIndices(void* pDest, void* pSrcPushBuffer, int32_t nIndexCount);
    int32_t UnlockIndexBuffer(int32_t nToken);
}

struct CMeshLoader {
    void FixupVertexBuffers(CMeshData* pMesh, uint32_t nIndexBase, uint32_t nPushBase);
    void FixupMeshBuffers(CMeshData* pMesh, uint32_t nIndexBase, uint32_t nPushBase);
};

void CMeshLoader::FixupMeshBuffers(CMeshData* pMesh, uint32_t nIndexBase, uint32_t nPushBase) {
    FixupVertexBuffers(pMesh, nIndexBase, nPushBase);

    if (pMesh->m_nIndexCount > 0 && pMesh->m_nIndexToken == -1) {
        if (pMesh->m_nPushBufferSize > 0) {
            CreateIndexBuffer(1, pMesh->m_nIndexCount * 2, 0x40, 0, &pMesh->m_nIndexToken);
            void* pLocked = LockIndexBuffer(pMesh->GetIndexToken(), 0, 0, 0x2000);
            ConvertPushBufferToIndices(pLocked, (void*)(pMesh->m_nPushBufferOffset + nPushBase), pMesh->m_nIndexCount);
            pMesh->SetIndexBufferToken(pMesh->m_nIndexToken);
        } else {
            OutputDebugStringA("!!!!! Invalid index token and NO push buffer either!");
        }
    } else if (pMesh->m_nIndexToken != -1) {
        uint32_t nDataOff = pMesh->m_nIndexDataOffset;
        CreateIndexBuffer(1, pMesh->m_nIndexCount * 2, 0x40, 0, &pMesh->m_nIndexToken);
        void* pLocked = LockIndexBuffer(pMesh->GetIndexToken(), 0, 0, 0);
        memcpy(pLocked, (const void*)(nDataOff + nIndexBase), pMesh->m_nIndexCount * 2);
        UnlockIndexBuffer(pMesh->m_nIndexToken);
        pMesh->SetIndexBufferToken(pMesh->m_nIndexToken);
    }

    if (pMesh->m_nShaderToken != -1) {
        pMesh->m_pShader = g_pShaderManager->ResolveShader(0, pMesh->m_nShaderToken);
    }
}
