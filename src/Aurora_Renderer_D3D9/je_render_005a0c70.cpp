// Function: je_render_005a0c70
// Address:  0x005a0c70 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:14.150Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0c70
/*
 * Notes:
 * SetNodeTexturePrefix (0x005a0c70, 164 B) replaces the prefix of a render node's mesh texture name in a 32-byte stack buffer, releases the existing texture, and loads the new texture by name.
 * 
 * Subsystem & Role:
 * Part of the Aurora D3D9 model/texture override subsystem. Retrieves the node's `CMeshInstance` via virtual slot `+0x54`, copies the base texture name from `m_pData + 0x78` when `m_pData->m_nFlags` has bits `0x21` set, overwrites the leading characters with `szPrefix`, releases any bound texture at `m_pMesh + 0x78`, and binds the replacement texture.
 * 
 * Parameters & Key Offsets:
 * - `pNode` (`[esp+0x28]`): `CRenderNode*` whose `GetMeshInstance()` (vtable `+0x54`) is queried.
 * - `szPrefix` (`[esp+0x44]` inside body): null-terminated prefix string copied over the front of `szBuf` without its trailing null.
 * - `CMeshInstance + 0x04` (`m_pData`), `CMeshInstance + 0x78` (`m_pTexture`).
 * - `CMeshNodeData + 0x00` (`m_nFlags`, tested against mask `0x21`), `+ 0x78` (`m_szTextureName`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `pNode->GetMeshInstance()`; returns immediately if null.
 * 2. Copies 32 bytes of `m_szTextureName` into stack buffer `szBuf[32]` via `CopyTextureName` (0x005d5000), then overwrites the first `strlen(szPrefix)` bytes using `memcpy`.
 * 3. Releases `m_pTexture` (0x00599690) if non-null, clears the pointer, and loads the new texture via `LoadTextureByName(szBuf)` (0x0059cd00).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /GS /Oi` protects `char szBuf[32]` with a `/GS` security cookie (`sub esp, 0x24`), compiles the `(flags & 0x21) == 0x21` pointer guard branchlessly via `and/sub/neg/sbb/not/and`, and inlines `strlen` + `memcpy` (`rep movsd`/`rep movsb`).
 */

#include <string.h>

extern "C" void CopyTextureName(char* pDst, const char* pSrc, int nMaxLen);
extern "C" void ReleaseTexture(void* pTex);
extern "C" void* LoadTextureByName(const char* szName);

struct CMeshNodeData {
    unsigned char m_nFlags;
    unsigned char m_pad01[0x77];
    char m_szTextureName[32];
};

struct CMeshInstance {
    unsigned char m_pad00[0x04];
    CMeshNodeData* m_pData;
    unsigned char m_pad08[0x70];
    void* m_pTexture;
};

class CRenderNode {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20();
    virtual CMeshInstance* GetMeshInstance();
};

void SetNodeTexturePrefix(CRenderNode* pNode, const char* szPrefix) {
    CMeshInstance* pMesh = pNode->GetMeshInstance();
    if (pMesh != 0) {
        char szBuf[32];
        CMeshNodeData* pData = ((pMesh->m_pData->m_nFlags & 0x21) == 0x21) ? pMesh->m_pData : 0;
        CopyTextureName(szBuf, pData->m_szTextureName, 0x20);
        memcpy(szBuf, szPrefix, strlen(szPrefix));
        if (pMesh->m_pTexture != 0) {
            ReleaseTexture(pMesh->m_pTexture);
            pMesh->m_pTexture = 0;
        }
        pMesh->m_pTexture = LoadTextureByName(szBuf);
    }
}
