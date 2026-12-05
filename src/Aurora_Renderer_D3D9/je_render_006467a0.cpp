// Function: je_render_006467a0
// Address:  0x006467a0 (269 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T23:51:08.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006467a0
/*
 * Notes:
 * CAuroraTextureAtlas::CAuroraTextureAtlas (`0x006467a0`, 269 bytes, `__thiscall`, 6 stack arguments, `ret 0x18`) constructs a D3D9 managed texture atlas used by the Aurora renderer to pack fixed-size sub-textures/glyphs into a single `D3DFMT_A8R8G8B8` (`0x15`) `D3DPOOL_MANAGED` (`1`) surface.
 * 
 * Key data structures and member layout recovered (verified with Ghidra on `0x00646090` and `0x006466b0`):
 * - `+0x00/+0x04`: `m_uWidth`, `m_uHeight` (atlas texture dimensions in pixels).
 * - `+0x08`: `m_uAtlasId`; `+0x0c`: `IDirect3DDevice9* m_pDevice`; `+0x10`: `IDirect3DTexture9* m_pTexture`.
 * - `+0x14/+0x18`: `m_uCellW`, `m_uCellH`; `+0x1c`: `m_uAllocatedCells` (0); `+0x20/+0x24`: `CAuroraAtlasFreeList`.
 * - `+0x28`: `m_uTotalCells = (uHeight / uCellH) * (uWidth / uCellW)`; `+0x58`: `m_uCols = uWidth / uCellW`.
 * - `+0x2c` (size `0x28`): `CAuroraAtlasCellMap` inheriting from MSVC 7.1 `stdext::hash_map<uint32_t, uint32_t>` (default-constructed via `_Hash` at `0x00646090` with 8+1 initial buckets and finalized via `Init()` at `0x006466b0`); `+0x54`: `m_bInitialized = 1`.
 * 
 * On creation, calls `IDirect3DDevice9::CreateTexture(uWidth, uHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &m_pTexture, 0)`, locks level 0, zeroes `Pitch * uHeight` bytes via `memset`, unlocks level 0, initializes the cell hash map, and sets `m_bInitialized = 1`. Modding relevance: Useful when resizing HUD/font/shadow atlases for high-resolution UI mods.
 */

#include <hash_map>
#include <string.h>

typedef int int32_t;
typedef unsigned int uint32_t;

struct D3DLOCKED_RECT {
    int32_t Pitch;
    void* pBits;
};

struct IDirect3DTexture9 {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual int32_t __stdcall LockRect(uint32_t Level, D3DLOCKED_RECT* pLockedRect, const void* pRect, uint32_t Flags);
    virtual int32_t __stdcall UnlockRect(uint32_t Level);
};

struct IDirect3DDevice9 {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual int32_t __stdcall CreateTexture(uint32_t Width, uint32_t Height, uint32_t Levels, uint32_t Usage,
                                            uint32_t Format, uint32_t Pool, IDirect3DTexture9** ppTexture, void** pSharedHandle);
};

struct CAuroraAtlasFreeList {
    int32_t m_a;
    int32_t m_b;

    CAuroraAtlasFreeList() {
        m_b = 0;
        m_a = 0;
    }
    ~CAuroraAtlasFreeList();
};

struct CAuroraAtlasCellMap : public stdext::hash_map<uint32_t, uint32_t> {
    void Init();
};

struct CAuroraTextureAtlas {
    uint32_t m_uWidth;
    uint32_t m_uHeight;
    uint32_t m_uAtlasId;
    IDirect3DDevice9* m_pDevice;
    IDirect3DTexture9* m_pTexture;
    uint32_t m_uCellW;
    uint32_t m_uCellH;
    uint32_t m_uAllocatedCells;
    CAuroraAtlasFreeList m_freeList;
    uint32_t m_uTotalCells;
    CAuroraAtlasCellMap m_cellMap;
    int32_t m_bInitialized;
    uint32_t m_uCols;

    CAuroraTextureAtlas(uint32_t uWidth, uint32_t uHeight, uint32_t uArg2, IDirect3DDevice9* pDevice, uint32_t uCellW, uint32_t uCellH);
};

CAuroraTextureAtlas::CAuroraTextureAtlas(uint32_t uWidth, uint32_t uHeight, uint32_t uArg2, IDirect3DDevice9* pDevice, uint32_t uCellW, uint32_t uCellH)
{
    m_uWidth = uWidth;
    m_uHeight = uHeight;
    m_uAtlasId = uArg2;
    m_pDevice = pDevice;
    m_uCellW = uCellW;
    m_uCellH = uCellH;
    m_uAllocatedCells = 0;
    uCellW = uWidth / uCellW;
    m_uCols = uCellW;
    m_uTotalCells = (uHeight / uCellH) * uCellW;
    if (pDevice->CreateTexture(uWidth, uHeight, 1, 0, 0x15, 1, &m_pTexture, 0) >= 0 && m_pTexture != 0) {
        D3DLOCKED_RECT lockedRect;
        m_pTexture->LockRect(0, &lockedRect, 0, 0);
        memset(lockedRect.pBits, 0, lockedRect.Pitch * uHeight);
        m_pTexture->UnlockRect(0);
    }
    m_cellMap.Init();
    m_bInitialized = 1;
}
