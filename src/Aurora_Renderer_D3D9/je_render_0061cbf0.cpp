// Function: je_render_0061cbf0
// Address:  0x0061cbf0 (1220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:30:12.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061cbf0
/*
 * Notes:
 * Purpose: Parses a single text line from an Aurora/Odyssey renderer definition (Aurora_Renderer_D3D9.cpp) into a parameter block object. For each supported keyword, it extracts the leading token via je_render_005b6600 and performs a case-insensitive comparison via je_crt_006b56cc, then parses the remainder of the line starting at a fixed byte offset past the keyword.
 * 
 * Struct layout (this in ECX): +0x0c (int32_t, 7-byte key offset) and +0x10 (int32_t, 12-byte key offset) parsed via je_render_005b66b0; +0x14 (float, 19-byte key offset) and +0x18 (float, 5-byte key offset) parsed via je_render_005b6690; +0x1c (CExoArrayList<float>, 12 bytes: float* element at +0x1c, int32_t num at +0x20, int32_t array_size at +0x24) parsed as a whole list at +12 or per-component RGBA at +13; +0x28 (CExoArrayList<float>, 12 bytes: element at +0x28, num at +0x2c, array_size at +0x30) parsed as a whole list at +16 or per-component RGBA at +17.
 * 
 * ABI & Codegen: __thiscall method taking one const char* stack parameter (ret 0x4). MSVC .NET 2003 (/O2 /Ob2 /Oy) moves line into EBP and reuses the dead parameter stack slot [esp+0x14] for the local float val, initializes val to -1.0f before each of the 8 per-channel checks, hoists 1.0f (0x3f800000) into EDI once before the first x87 fcomp against 0.0f, and addresses num via [ebx+0x4] when CExoArrayList::SetSize(4) is inlined.
 * 
 * Edge cases: If a per-channel float key matches and yields a non-negative value (>= 0.0f) while the target CExoArrayList is still empty (num == 0), the array is lazily allocated to 4 elements via je_render_005a1a60, filled with 1.0f defaults, and then the specific channel (0..3) is overwritten. Negative values (or unmatched lines leaving val == -1.0f) leave the array untouched, and all 14 checks run sequentially rather than short-circuiting with else-if.
 */

#include "je_common.h"

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t size);
    void SetSize(int32_t size) {
        Allocate(size);
        num = size;
    }
};

extern "C" const char* __cdecl ExtractToken(const char* line);
extern "C" int __cdecl CompareNoCase(const char* a, const char* b);
extern "C" void __cdecl ParseFloatArray(const char* text, CExoArrayList<float>* out);
extern "C" void __cdecl ParseInt(const char* text, int32_t* out);
extern "C" void __cdecl ParseFloat(const char* text, float* out);

struct ShaderParamBlock {
    uint32_t pad0[3];
    int32_t field_0c;
    int32_t field_10;
    float field_14;
    float field_18;
    CExoArrayList<float> colorA;
    CExoArrayList<float> colorB;

    void sub_0061cbf0(const char* line);
};

void ShaderParamBlock::sub_0061cbf0(const char* line) {
    if (CompareNoCase("key_color_a", ExtractToken(line)) == 0) {
        ParseFloatArray(line + 12, &colorA);
    }
    if (CompareNoCase("key_color_b_xxxx", ExtractToken(line)) == 0) {
        ParseFloatArray(line + 16, &colorB);
    }
    if (CompareNoCase("key_i1", ExtractToken(line)) == 0) {
        ParseInt(line + 7, &field_0c);
    }
    if (CompareNoCase("key_int_two", ExtractToken(line)) == 0) {
        ParseInt(line + 12, &field_10);
    }
    if (CompareNoCase("key_float_one_xxxxx", ExtractToken(line)) == 0) {
        ParseFloat(line + 19, &field_14);
    }
    if (CompareNoCase("keyf", ExtractToken(line)) == 0) {
        ParseFloat(line + 5, &field_18);
    }

    float val;

    val = -1.0f;
    if (CompareNoCase("key_color_a_r", ExtractToken(line)) == 0) {
        ParseFloat(line + 13, &val);
    }
    if (val >= 0.0f) {
        if (colorA.num == 0) {
            colorA.SetSize(4);
            colorA.element[0] = 1.0f;
            colorA.element[1] = 1.0f;
            colorA.element[2] = 1.0f;
            colorA.element[3] = 1.0f;
        }
        colorA.element[0] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_a_g", ExtractToken(line)) == 0) {
        ParseFloat(line + 13, &val);
    }
    if (val >= 0.0f) {
        if (colorA.num == 0) {
            colorA.SetSize(4);
            colorA.element[0] = 1.0f;
            colorA.element[1] = 1.0f;
            colorA.element[2] = 1.0f;
            colorA.element[3] = 1.0f;
        }
        colorA.element[1] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_a_b", ExtractToken(line)) == 0) {
        ParseFloat(line + 13, &val);
    }
    if (val >= 0.0f) {
        if (colorA.num == 0) {
            colorA.SetSize(4);
            colorA.element[0] = 1.0f;
            colorA.element[1] = 1.0f;
            colorA.element[2] = 1.0f;
            colorA.element[3] = 1.0f;
        }
        colorA.element[2] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_a_a", ExtractToken(line)) == 0) {
        ParseFloat(line + 13, &val);
    }
    if (val >= 0.0f) {
        if (colorA.num == 0) {
            colorA.SetSize(4);
            colorA.element[0] = 1.0f;
            colorA.element[1] = 1.0f;
            colorA.element[2] = 1.0f;
            colorA.element[3] = 1.0f;
        }
        colorA.element[3] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_b_xxxxr", ExtractToken(line)) == 0) {
        ParseFloat(line + 17, &val);
    }
    if (val >= 0.0f) {
        if (colorB.num == 0) {
            colorB.SetSize(4);
            colorB.element[0] = 1.0f;
            colorB.element[1] = 1.0f;
            colorB.element[2] = 1.0f;
            colorB.element[3] = 1.0f;
        }
        colorB.element[0] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_b_xxxxg", ExtractToken(line)) == 0) {
        ParseFloat(line + 17, &val);
    }
    if (val >= 0.0f) {
        if (colorB.num == 0) {
            colorB.SetSize(4);
            colorB.element[0] = 1.0f;
            colorB.element[1] = 1.0f;
            colorB.element[2] = 1.0f;
            colorB.element[3] = 1.0f;
        }
        colorB.element[1] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_b_xxxxb", ExtractToken(line)) == 0) {
        ParseFloat(line + 17, &val);
    }
    if (val >= 0.0f) {
        if (colorB.num == 0) {
            colorB.SetSize(4);
            colorB.element[0] = 1.0f;
            colorB.element[1] = 1.0f;
            colorB.element[2] = 1.0f;
            colorB.element[3] = 1.0f;
        }
        colorB.element[2] = val;
    }

    val = -1.0f;
    if (CompareNoCase("key_color_b_xxxxa", ExtractToken(line)) == 0) {
        ParseFloat(line + 17, &val);
    }
    if (val >= 0.0f) {
        if (colorB.num == 0) {
            colorB.SetSize(4);
            colorB.element[0] = 1.0f;
            colorB.element[1] = 1.0f;
            colorB.element[2] = 1.0f;
            colorB.element[3] = 1.0f;
        }
        colorB.element[3] = val;
    }
}
