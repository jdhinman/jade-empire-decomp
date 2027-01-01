// Function: je_render_006468b0
// Address:  0x006468b0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:26.016Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006468b0
/*
 * Notes:
 * Factory helper in Aurora_Renderer_D3D9.cpp that creates a 0x5C-byte texture-atlas object used by the D3D9 renderer. ABI is __cdecl with six 4-byte arguments and a plain ret; the matched caller je_render_00647840 invokes it as Create(0x400, 0x400, 2, g_pD3DDevice, 0x20, 0x20) when lazily building a 1024x1024 atlas of 32x32 cells. The routine allocates 0x5C bytes through global operator new (je_crt_006b45b7). Under /EHsc the allocation is wrapped in an fs:0 SEH frame with unwind state 0 so a throwing constructor would free the block. If new returns null the function returns null without calling the constructor. On success it forwards all six arguments into the thiscall constructor je_render_006467a0, which is the matched CAuroraTextureAtlas constructor that creates a managed D3D9 texture, locks and clears it, and initializes the cell hash map. The constructed pointer is returned in EAX. Modders changing atlas dimensions or cell size should keep this factory as the single allocation site; callers treat a null return as allocation failure and must not dereference the atlas until the constructor has finished. The 0x5C size is part of the ABI with the constructor and must stay in sync with CAuroraTextureAtlas layout, including the hash_map at +0x2C and the initialized flag at +0x54.
 */

void* __cdecl operator new(unsigned int);
class CAtlas6468b0 {
public:
    CAtlas6468b0(int w, int h, int fmt, void* dev, int a5, int a6);
    unsigned char m_data[0x5c];
};
CAtlas6468b0* __cdecl CreateAtlas6468b0(int w, int h, int fmt, void* dev, int a5, int a6) {
    return new CAtlas6468b0(w, h, fmt, dev, a5, a6);
}
