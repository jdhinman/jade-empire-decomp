// Function: je_render_004030f0
// Address:  0x004030f0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:38:29.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004030f0
/*
 * Notes:
 * Constructor for a Direct3D 9 renderer object in Aurora_Renderer_D3D9.cpp (sub_004030f0, 137 bytes). It uses the standard MSVC x86 __thiscall constructor ABI (this passed in ECX, 0 stack arguments, returns this in EAX) and delegates base initialization to je_crt_0042fbe0(0x805, 0x805), passing the prime capacity 2053 (0x805) twice for internal hash/lookup tables. Struct layout: offset 0x00 holds the compiler-generated vtable pointer; 0x04..0x6B (0x68 bytes) is base class storage; 0x6C and the nine contiguous DWORDs at 0xA0..0xC0 are zero-initialized state/handle slots; 0x70..0x8B (0x1C bytes) is left untouched by this constructor (initialized by the base class or later during device creation); 0x8C..0x9C stores five 32-bit bitmask constants matching D3D9 color-write channel enable flags: 0x8C=4 (Blue), 0x90=1 (Red), 0x94=8 (Alpha), 0x98=0xF (All), and 0x9C=2 (Green). Codegen rationale: because the base class has no non-trivial destructor and the constructor body contains only non-throwing scalar stores, /EHsc emits no SEH unwind frame (fs:0). Under /O2, MSVC 2003 hoists xor eax, eax to share zero across the 10 zero-stores (0xBC, 0xC0, 0xA0..0xA8, 0x6C, 0xAC..0xB8), schedules the derived vtable store at [esi] immediately afterward, then emits the five immediate stores in assignment order (1, 2, 4, 8, 0xF). Modders adjusting renderer capacities or color-channel masks should verify whether je_crt_0042fbe0 assumes prime table sizes and ensure fields in 0x70..0x8B are not relied upon before device init.
 */

#include "je_common.h"

class CAuroraRendererBase {
public:
    CAuroraRendererBase(uint32_t tableSizeA, uint32_t tableSizeB);
    virtual void Destroy();
    uint8_t m_baseData[0x68];
};

class sub_004030f0 : public CAuroraRendererBase {
public:
    uint32_t m_state6C;
    uint8_t m_pad70[0x1c];
    uint32_t m_maskBlue;
    uint32_t m_maskRed;
    uint32_t m_maskAlpha;
    uint32_t m_maskAll;
    uint32_t m_maskGreen;
    uint32_t m_fieldA0;
    uint32_t m_fieldA4;
    uint32_t m_fieldA8;
    uint32_t m_fieldAC;
    uint32_t m_fieldB0;
    uint32_t m_fieldB4;
    uint32_t m_fieldB8;
    uint32_t m_fieldBC;
    uint32_t m_fieldC0;

    sub_004030f0();
    virtual void Destroy();
};

sub_004030f0::sub_004030f0() : CAuroraRendererBase(0x805, 0x805) {
    m_fieldBC = 0;
    m_fieldC0 = 0;
    m_fieldA0 = 0;
    m_fieldA4 = 0;
    m_fieldA8 = 0;
    m_state6C = 0;
    m_fieldAC = 0;
    m_fieldB0 = 0;
    m_fieldB4 = 0;
    m_fieldB8 = 0;
    m_maskRed = 1;
    m_maskGreen = 2;
    m_maskBlue = 4;
    m_maskAlpha = 8;
    m_maskAll = 0xf;
}
