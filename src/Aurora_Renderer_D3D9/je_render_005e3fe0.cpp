// Function: je_render_005e3fe0
// Address:  0x005e3fe0 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:44.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e3fe0
/*
 * Notes:
 * Factory member function CAuroraRendererD3D9::sub_005e3fe0() in Aurora_Renderer_D3D9.cpp (148 bytes, 50 instructions). It allocates a 120-byte (0x78) D3D9 resource object via operator new(0x78) (je_crt_006b27aa), constructs a 3-level class hierarchy passing the renderer this pointer, calls virtual slot 47 (vtable offset 0xbc) to initialize the resource, and returns the resulting pointer.
 * 
 * Struct layout and offsets:
 * - CResourceBase (0x00..0x43, 0x44 bytes): vtable pointer at +0x00 (48+ virtual slots through +0xbc) and 0x40 bytes of base fields initialized by external constructor je_render_005a3220(CAuroraRendererD3D9*).
 * - CResourceMid (0x44..0x6b, 0x6c bytes): inherits CResourceBase; its inlined constructor zero-initializes six 32-bit fields at +0x44, +0x48, +0x4c, +0x50, +0x54, +0x58, three 32-bit fields at +0x60, +0x64, +0x68, and a 1-byte flag at +0x5c (with 3 bytes of padding at +0x5d..+0x5f) in that exact statement order.
 * - CResourceD3D9 (0x6c..0x77, 0x78 bytes): inherits CResourceMid; installs the derived vtable pointer at +0x00 and zero-initializes three 32-bit D3D9 fields at +0x6c, +0x70, and +0x74.
 * 
 * ABI and codegen rationale:
 * - Implicit __thiscall member function receiving CAuroraRendererD3D9* in ECX with 0 stack arguments and returning the new object pointer in EAX.
 * - Under MSVC .NET 2003 /EHsc, operator new combined with the potentially-throwing external base constructor generates an fs:0 SEH frame storing the raw pointer at [esp+0xc] and setting EH state 0 during construction so operator delete runs on unwind, then resets EH state to -1 interleaved with the virtual call at [eax+0xbc].
 * - Inlining CResourceMid's constructor eliminates its dead intermediate vtable store, placing CResourceD3D9's vtable store precisely between +0x5c and +0x6c.
 * 
 * Edge cases:
 * - If operator new(0x78) returns NULL, the constructor is skipped (ESI = 0), and execution falls through directly to the virtual call at [ESI]+0xbc without a null guard, matching the original engine behavior.
 */

#include "je_common.h"

class CAuroraRendererD3D9;

class CResourceBase {
public:
    CResourceBase(CAuroraRendererD3D9* renderer);
    virtual ~CResourceBase();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46();
    virtual void InitResource();

    uint32_t m_baseFields[16];
};

class CResourceMid : public CResourceBase {
public:
    CResourceMid(CAuroraRendererD3D9* renderer) : CResourceBase(renderer) {
        m_f44 = 0;
        m_f48 = 0;
        m_f4c = 0;
        m_f50 = 0;
        m_f54 = 0;
        m_f58 = 0;
        m_f60 = 0;
        m_f64 = 0;
        m_f68 = 0;
        m_b5c = 0;
    }
    uint32_t m_f44;
    uint32_t m_f48;
    uint32_t m_f4c;
    uint32_t m_f50;
    uint32_t m_f54;
    uint32_t m_f58;
    uint8_t  m_b5c;
    uint32_t m_f60;
    uint32_t m_f64;
    uint32_t m_f68;
};

class CResourceD3D9 : public CResourceMid {
public:
    CResourceD3D9(CAuroraRendererD3D9* renderer) : CResourceMid(renderer) {
        m_f6c = 0;
        m_f70 = 0;
        m_f74 = 0;
    }
    uint32_t m_f6c;
    uint32_t m_f70;
    uint32_t m_f74;
};

class CAuroraRendererD3D9 {
public:
    CResourceD3D9* sub_005e3fe0();
};

CResourceD3D9* CAuroraRendererD3D9::sub_005e3fe0() {
    CResourceD3D9* res = new CResourceD3D9(this);
    res->InitResource();
    return res;
}
