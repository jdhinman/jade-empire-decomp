// Function: je_render_0061a320
// Address:  0x0061a320 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:59.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a320
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0061A320, 90 bytes, 0 stack args) on a D3D9 renderer texture/surface wrapper object. It reads the source image/surface interface pointer at offset +0x04 (m_pImage, preserving ECX across three virtual calls via ESI and spilling a CSE temporary into [esp+0xC]). It queries three dimension/stride metrics in order via vtable slots +0x70 (slot 28), +0x6C (slot 27), and +0x68 (slot 26), multiplying them with imul into EBX to obtain the total buffer byte size. It allocates a backing buffer with operator new[] (je_crt_006b27aa, __cdecl, add esp, 4) and stores the returned pointer at offset +0x34 (m_pData). Finally, it reloads m_pImage from [edi+0x04], retrieves the source pixel pointer via vtable slot +0x54 (slot 21), and performs an /Oi intrinsic dword+byte memcpy (rep movsd / rep movsb) into m_pData. Edge cases: no null-check on m_pImage, allocation failure, or existing m_pData pointer (overwrites +0x34 directly without freeing), and 32-bit integer multiplication overflow is unchecked.
 */

#include "je_common.h"
#include <string.h>

struct IImageData {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void* GetData();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int GetBytesPerPixel();
    virtual int GetHeight();
    virtual int GetWidth();
};

struct CTextureBackup {
    virtual void v0();
    IImageData* m_pImage;
    uint32_t m_pad[11];
    void* m_pData;

    void sub_0061a320();
};

void CTextureBackup::sub_0061a320() {
    uint32_t size = m_pImage->GetWidth() * m_pImage->GetHeight() * m_pImage->GetBytesPerPixel();
    m_pData = new uint8_t[size];
    memcpy(m_pData, m_pImage->GetData(), size);
}
