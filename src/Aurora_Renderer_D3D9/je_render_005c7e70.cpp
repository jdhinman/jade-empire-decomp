// Function: je_render_005c7e70
// Address:  0x005c7e70 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:36:20.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7e70
/*
 * Notes:
 * CreateRenderBuffer (0x005c7e70, 241 bytes) is a __cdecl Direct3D 9 buffer creation wrapper that lazily caches static CD3DDev* s_pDev = GetD3DDevice() (0x0063dbd0) under an MSVC guard-bit EH frame. When nType == 0 (vertex buffer), it translates engine vertex-component flags into a D3D9 FVF mask (0x1 -> D3DFVF_DIFFUSE 0x40, 0x2 -> D3DFVF_NORMAL 0x10, 0x8 -> D3DFVF_SPECULAR 0x80, 0x10 -> D3DFVF_XYZ 0x2, 0x1000 -> D3DFVF_TEX1 0x100, 0x2000 -> D3DFVF_TEX2 0x200, 0x4000 -> D3DFVF_TEX3 0x300) and invokes s_pDev->CreateVB(nSize, nUsage, nFVF, pOutHandle, g_nD3DPool) (0x0063dc40). When nType != 0 (index buffer), it invokes s_pDev->CreateIB(nSize, nUsage, 0x65, pOutHandle, g_nD3DPool) (0x0063dea0) with D3DFMT_INDEX16 (0x65). Both paths return *pOutHandle. Modders adding new vertex attributes or 32-bit index buffers can extend the FVF bitmask table or format argument here.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CD3DDev {
    void CreateVB(int32_t nSize, int32_t nUsage, uint32_t nFVF, int32_t* pOutHandle, int32_t nPool);
    void CreateIB(int32_t nSize, int32_t nUsage, int32_t nFmt, int32_t* pOutHandle, int32_t nPool);
};

CD3DDev* GetD3DDevice();
extern int32_t g_nD3DPool;

int32_t CreateRenderBuffer(int32_t nType, int32_t nSize, int32_t nUsage, uint32_t nFlags, int32_t* pOutHandle) {
    static CD3DDev* s_pDev = GetD3DDevice();
    if (nType == 0) {
        uint32_t nFVF = 0;
        if (nFlags & 0x1) {
            nFVF = 0x40;
        }
        if (nFlags & 0x2) {
            nFVF |= 0x10;
        }
        if (nFlags & 0x8) {
            nFVF |= 0x80;
        }
        if (nFlags & 0x10) {
            nFVF |= 0x2;
        }
        if (nFlags & 0x1000) {
            nFVF |= 0x100;
        }
        if (nFlags & 0x2000) {
            nFVF |= 0x200;
        }
        if (nFlags & 0x4000) {
            nFVF |= 0x300;
        }
        s_pDev->CreateVB(nSize, nUsage, nFVF, pOutHandle, g_nD3DPool);
        return *pOutHandle;
    }
    s_pDev->CreateIB(nSize, nUsage, 0x65, pOutHandle, g_nD3DPool);
    return *pOutHandle;
}
