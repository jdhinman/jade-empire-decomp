// Function: je_render_0063d150
// Address:  0x0063d150 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:54:35.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d150
/*
 * Notes:
 * Subsystem: Direct3D 9 Rendering / Shader Cache (`CDx9ShaderCache::ReleaseAllShaders`).
 * 
 * Role:
 * Releases all cached Direct3D 9 vertex and pixel shader COM interfaces along with their associated metadata/bytecode buffers during renderer shutdown or device-lost reset, nulling every pointer slot after cleanup.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `ESI`, `CDx9ShaderCache*`):
 *   - `+0x00`: `unsigned int m_nVertexShaderCount` — number of vertex shader slots.
 *   - `+0x10`: `IUnknownResource** m_ppVertexShaders` — array of COM vertex shader pointers (vtable `+0x08` = `Release`).
 *   - `+0x1c`: `void** m_ppVertexMetadata` — array of vertex shader metadata blocks freed via `0x6b4f79`.
 *   - `+0x20`: `unsigned int m_nPixelShaderCount` — number of pixel shader slots.
 *   - `+0x30`: `IUnknownResource** m_ppPixelShaders` — array of COM pixel shader pointers (vtable `+0x08` = `Release`).
 *   - `+0x44`: `void** m_ppPixelMetadata` — array of pixel shader metadata blocks freed via `operator delete[]` (`0x6b2306`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i = 0 .. m_nVertexShaderCount - 1`: releases and nulls each non-null `m_ppVertexShaders[i]`, then frees and nulls each non-null `m_ppVertexMetadata[i]`.
 * 2. Loops `i = 0 .. m_nPixelShaderCount - 1`: releases and nulls each non-null `m_ppPixelShaders[i]`, then deletes and nulls each non-null `m_ppPixelMetadata[i]`.
 * 
 * Edge Cases & Codegen:
 * - Safely skips null entries and zero-length arrays without dereferencing pointer tables.
 * - MSVC 7.1 `/O2` emits two aligned `unsigned int` loops (`jbe` / `jb`) using `__stdcall` COM `Release()` calls and reloading the array base pointers after each call to respect aliasing.
 */

struct IUnknownResource {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

extern "C" void __cdecl ReleaseShaderMetadata(void* pBlock);

class CDx9ShaderCache {
public:
    unsigned int m_nVertexShaderCount;
    unsigned char m_pad04[0x0c];
    IUnknownResource** m_ppVertexShaders;
    unsigned char m_pad14[0x08];
    void** m_ppVertexMetadata;
    unsigned int m_nPixelShaderCount;
    unsigned char m_pad24[0x0c];
    IUnknownResource** m_ppPixelShaders;
    unsigned char m_pad34[0x10];
    void** m_ppPixelMetadata;

    void ReleaseAllShaders();
};

void CDx9ShaderCache::ReleaseAllShaders() {
    for (unsigned int i = 0; i < this->m_nVertexShaderCount; ++i) {
        if (this->m_ppVertexShaders[i] != 0) {
            this->m_ppVertexShaders[i]->Release();
            this->m_ppVertexShaders[i] = 0;
        }
        if (this->m_ppVertexMetadata[i] != 0) {
            ReleaseShaderMetadata(this->m_ppVertexMetadata[i]);
            this->m_ppVertexMetadata[i] = 0;
        }
    }

    for (unsigned int i = 0; i < this->m_nPixelShaderCount; ++i) {
        if (this->m_ppPixelShaders[i] != 0) {
            this->m_ppPixelShaders[i]->Release();
            this->m_ppPixelShaders[i] = 0;
        }
        if (this->m_ppPixelMetadata[i] != 0) {
            delete[] this->m_ppPixelMetadata[i];
            this->m_ppPixelMetadata[i] = 0;
        }
    }
}
