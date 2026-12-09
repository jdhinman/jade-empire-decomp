// Function: je_render_0059ac80
// Address:  0x0059ac80 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:40:18.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ac80
/*
 * Notes:
 * Renders the debug "save texture to file" path of the Aurora D3D9 renderer. The function takes one __cdecl stack argument, the scene object; it is not __thiscall, because the pointer arrives at [esp+4] and the callee leaves it on the stack. After a null check it calls virtual slot 1 (GetDevice) on the object; the compiler does not cache that call, so the source invokes the accessor twice. The device's field at 0x4C is a slot index into the global device texture table at 0x76FABC, an array of DWORD texture handles, and the resolved handle stays in EDI across the following GetName call. GetName is virtual slot 0x58 and returns const char*. With a live handle the name is formatted into a 256-byte stack buffer as "TexSave\<name>.dds" and passed to D3DXSaveTextureToFileA with format 4 (DDS) and a null palette; otherwise the name is written to the D3D error log (sub_596CE0) with the "No device texture" message. The 256-byte char array is what makes VC7.1 emit the /GS cookie: mov eax, ds:0x769DF4 into [esp+0x104] and __security_check_cookie before both returns. Handy for mods that want to dump live textures: hook the object's GetName to steer the file name, or walk the global texture table to enumerate bound textures.
 */

#include "je_common.h"

// Aurora_Renderer_D3D9.cpp - sub_0059ac80 (0x0059ac80, 161 bytes).
// Debug texture dump: resolves the device texture behind a scene object and
// writes it to "TexSave\<object name>.dds". A null texture goes to the D3D log.

#define V(n) virtual void v##n();

class CDevice;

class ITexture
{
public:
    V(0)
    virtual CDevice* GetDevice();
    V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
    virtual const char* GetName();
};

class CDevice
{
public:
    char m_pad[0x4C];
    int m_nTextureSlot;
};

// Device texture table indexed by the slot the object reports.
extern int* g_textureTable;

extern "C" int __cdecl sprintf(char* buffer, const char* format, ...);
extern "C" int __stdcall D3DXSaveTextureToFileA(const char* file, int format, int texture, int palette);
void __cdecl LogD3D(const char* format, ...);

void __cdecl SaveTextureToFile(ITexture* texture)
{
    char buffer[256];

    if (texture == 0)
        return;
    if (texture->GetDevice() == 0)
        return;

    int deviceTexture = g_textureTable[texture->GetDevice()->m_nTextureSlot];
    const char* name = texture->GetName();

    if (deviceTexture != 0)
    {
        sprintf(buffer, "TexSave\\%s.dds", name);
        D3DXSaveTextureToFileA(buffer, 4, deviceTexture, 0);
    }
    else
    {
        LogD3D("SaveTextureToFile(): No device texture for %s!\n", name);
    }
}
