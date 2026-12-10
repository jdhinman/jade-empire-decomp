// Function: je_render_0063ea50
// Address:  0x0063ea50 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:52:09.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063ea50
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / GPU Texture Resource Allocation & Upload (Aurora_Renderer_D3D9.cpp).
 * Role: CAuroraTextureObject::LoadTextureData(int nArg1, int nArg2) lazily allocates a renderer texture handle, binds it, uploads texture data with the object's stored format/flags, and either commits the handle or rolls back the allocation on failure.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAuroraTextureObject*.
 *   - +0x04: int m_nFormat (texture format/flags passed to upload helper 0x5cb990).
 *   - +0x10: int m_nTextureId (committed texture handle on success).
 *   - +0x1a: bool m_bLoaded (lazy-init guard byte).
 * - nArg1, nArg2: texture dimensions/source descriptors forwarded to the upload routine.
 * 
 * Algorithm & Side Effects:
 * 1. Fast path: if m_bLoaded (+0x1a) is already true, immediately returns true without touching GPU state.
 * 2. Allocates one texture handle via GlGenTexturesStub(1, &nTexId) (0x63e920) and binds it via GlBindTextureStub(nTexId) (0x5cba50).
 * 3. Uploads texture data via GlUploadTextureStub(nTexId, nArg1, nArg2, m_nFormat) (0x5cb990).
 * 4. On success, stores m_nTextureId = nTexId and sets m_bLoaded = true; on failure, frees the handle via GlDeleteTexturesStub(1, &nTexId) (0x5d2af0).
 * 5. Returns bSuccess.
 * 
 * Edge Cases & Modding Notes:
 * - Rollback on upload failure prevents GPU texture handle leaks when a mod supplies a malformed or unsupported texture asset.
 * - Compiler codegen: binding local `int nFormat = m_nFormat` before the upload call and sharing a single `return bSuccess` after the `if/else` keeps AL intact on the success path while preserving BL across the rollback call, matching all 47 instructions verbatim.
 */

extern "C" void __cdecl GlGenTexturesStub(int nCount, int* pOutIds);
extern "C" void __cdecl GlBindTextureStub(int nTexId);
extern "C" bool __cdecl GlUploadTextureStub(int nTexId, int nArg1, int nArg2, int nFormat);
extern "C" void __cdecl GlDeleteTexturesStub(int nCount, int* pIds);

class CAuroraTextureObject {
public:
    int m_nHeader;
    int m_nFormat;
    unsigned char m_pad08[0x08];
    int m_nTextureId;
    unsigned char m_pad14[0x06];
    bool m_bLoaded;

    bool LoadTextureData(int nArg1, int nArg2);
};

bool CAuroraTextureObject::LoadTextureData(int nArg1, int nArg2) {
    if (m_bLoaded) {
        return true;
    }

    int nTexId;
    GlGenTexturesStub(1, &nTexId);
    GlBindTextureStub(nTexId);
    int nFormat = m_nFormat;
    bool bSuccess = GlUploadTextureStub(nTexId, nArg1, nArg2, nFormat);
    if (bSuccess) {
        m_nTextureId = nTexId;
        m_bLoaded = true;
    } else {
        GlDeleteTexturesStub(1, &nTexId);
    }
    return bSuccess;
}
