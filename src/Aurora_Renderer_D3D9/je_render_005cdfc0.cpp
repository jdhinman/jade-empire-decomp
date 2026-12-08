// Function: je_render_005cdfc0
// Address:  0x005cdfc0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:21:55.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cdfc0
/*
 * Notes:
 * The function is a __cdecl renderer helper taking two opaque pointer arguments. Globals nWidth and nHeight supply dimensions, and global flag dword_76F8F8 controls width. Width starts at nWidth and is doubled with `width += width` when the flag is nonzero. The renderer helper is called as sub_5CBEF0(0, a2, a1, width, nHeight), preserving argument order. Global renderer pointer dword_76F4F8 receives GetBackBuffer(0, 0, 0, &surface), vtable offset 0x48, followed by SetRenderTarget(0, surface), vtable offset 0x94. Both return values are ignored. The temporary back-buffer surface returned by GetBackBuffer is released through IUnknown::Release, vtable offset 0x8; no Release return value is used. Render-target index 0 is restored to swap-chain back-buffer 0 with back-buffer type 0. The output pointer is written by GetBackBuffer and need not be initialized. No other branches, fields, rendering semantics, or calling-convention details are inferred.
 */

struct Surface {
    virtual void __stdcall V00();
    virtual void __stdcall V01();
    virtual int __stdcall Release();
};

struct Device {
    virtual void __stdcall V00();
    virtual void __stdcall V01();
    virtual void __stdcall V02();
    virtual void __stdcall V03();
    virtual void __stdcall V04();
    virtual void __stdcall V05();
    virtual void __stdcall V06();
    virtual void __stdcall V07();
    virtual void __stdcall V08();
    virtual void __stdcall V09();
    virtual void __stdcall V10();
    virtual void __stdcall V11();
    virtual void __stdcall V12();
    virtual void __stdcall V13();
    virtual void __stdcall V14();
    virtual void __stdcall V15();
    virtual void __stdcall V16();
    virtual void __stdcall V17();
    virtual int __stdcall GetBackBuffer(unsigned int iSwapChain, unsigned int iBackBuffer, unsigned int type, Surface** ppBackBuffer);
    virtual void __stdcall V19();
    virtual void __stdcall V20();
    virtual void __stdcall V21();
    virtual void __stdcall V22();
    virtual void __stdcall V23();
    virtual void __stdcall V24();
    virtual void __stdcall V25();
    virtual void __stdcall V26();
    virtual void __stdcall V27();
    virtual void __stdcall V28();
    virtual void __stdcall V29();
    virtual void __stdcall V30();
    virtual void __stdcall V31();
    virtual void __stdcall V32();
    virtual void __stdcall V33();
    virtual void __stdcall V34();
    virtual void __stdcall V35();
    virtual void __stdcall V36();
    virtual int __stdcall SetRenderTarget(unsigned int renderTargetIndex, Surface* renderTarget);
};

extern int nWidth;
extern int nHeight;
extern int dword_76F8F8;
extern Device* dword_76F4F8;
extern void __cdecl sub_5CBEF0(int a1, void* a2, void* a3, int a4, int a5);

void __cdecl sub_5CDFC0(void* a1, void* a2)
{
    int width = nWidth;
    if (dword_76F8F8 != 0)
        width += width;

    sub_5CBEF0(0, a2, a1, width, nHeight);

    Surface* surface;
    dword_76F4F8->GetBackBuffer(0, 0, 0, &surface);
    dword_76F4F8->SetRenderTarget(0, surface);
    surface->Release();
}
