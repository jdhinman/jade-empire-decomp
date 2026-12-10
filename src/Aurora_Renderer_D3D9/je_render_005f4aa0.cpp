// Function: je_render_005f4aa0
// Address:  0x005f4aa0 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:55:12.954Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4aa0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 material/texture slot manager (`CAurMaterialSlot::SetTextureName` in `Aurora_Renderer_D3D9.cpp`). Releases any previously bound texture resource, loads a new texture when `szTextureName` is not `"NULL"` (case-insensitive), marks it active, and notifies the owning renderable whether a texture is now bound.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CAurMaterialSlot*` in `ecx` (preserved in `esi`).
 * - `szTextureName` (`const char*`, `[esp+0x4]`, preserved in `edi`): ResRef/texture name or `"NULL"` sentinel (`ret 0x4`).
 * - `+0x3c` (`m_pOwner`, `CAurTextureOwner*`): optional callback interface notified via vtable `+0x08` (`OnTexturePresenceChanged(int)`).
 * - `+0x50` (`m_pTexture`, `CAurTextureResource*`): currently bound texture handle with vtable `+0x14` (`SetLoadedState(int)`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pTexture != NULL`, invokes `ReleaseAurTexture(m_pTexture)` (`0x599690`) and clears `m_pTexture = NULL`.
 * 2. Compares `"NULL"` (`0x6e173c`) against `szTextureName` via `_stricmp` (`0x6b56cc`).
 * 3. If non-`"NULL"`, calls `AcquireAurTexture(szTextureName)` (`0x59cd00`), stores it in `m_pTexture`, invokes `m_pTexture->SetLoadedState(1)`, and tail-calls `m_pOwner->OnTexturePresenceChanged(1)` if `m_pOwner != NULL`.
 * 4. If `"NULL"`, tail-calls `m_pOwner->OnTexturePresenceChanged(0)` if `m_pOwner != NULL`.
 * 
 * Modding & Codegen Notes:
 * Modders clearing optional texture maps in MDL/material definitions can specify `"NULL"` (any case). Because both branches end with a 1-argument `thiscall` virtual call matching `SetTextureName`'s own `ret 0x4` stack frame, MSVC 7.1 optimizes both into sibling tail jumps (`mov [esp+4], 1/0; jmp [vtable+8]`).
 */

extern "C" int _stricmp(const char* s1, const char* s2);

class CAurTextureResource {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void SetLoadedState(int bLoaded);
};

class CAurTextureOwner {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void OnTexturePresenceChanged(int bHasTexture);
};

extern "C" void ReleaseAurTexture(CAurTextureResource* pTex);
extern "C" CAurTextureResource* AcquireAurTexture(const char* szTextureName);

class CAurMaterialSlot {
public:
    unsigned char m_pad00[0x3C];
    CAurTextureOwner* m_pOwner;
    unsigned char m_pad40[0x10];
    CAurTextureResource* m_pTexture;

    void SetTextureName(const char* szTextureName);
};

void CAurMaterialSlot::SetTextureName(const char* szTextureName) {
    if (m_pTexture != 0) {
        ReleaseAurTexture(m_pTexture);
        m_pTexture = 0;
    }
    if (_stricmp("NULL", szTextureName) != 0) {
        m_pTexture = AcquireAurTexture(szTextureName);
        m_pTexture->SetLoadedState(1);
        if (m_pOwner != 0) {
            m_pOwner->OnTexturePresenceChanged(1);
        }
    } else {
        if (m_pOwner != 0) {
            m_pOwner->OnTexturePresenceChanged(0);
        }
    }
}
