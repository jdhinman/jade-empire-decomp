// Function: je_render_00602a20
// Address:  0x00602a20 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:28.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602a20
/*
 * Notes:
 * AuroraRendererD3D9::sub_00602a20 (0x00602a20, 142 B, Aurora_Renderer_D3D9.cpp) prepares renderer state and binds a formatted resource/shader name for a render material descriptor passed via stack argument (`RenderMaterial* material`). Struct layout recovered from offsets: `material+0x0c` holds a pointer to a name block whose inline string starts at `+0x08` (`nameBlock->name`); `material+0x14` is a 32-bit render flags bitmask; and `material+0x24` is a single-precision `float` parameter (e.g., opacity/alpha or scale) compared against `0.0f`. Behavior: First, if `(material->flags & 0x2) != 0` or `material->alpha == 0.0f`, the renderer invokes virtual method at vtable offset `0x5c` (index 23) with argument `0x40000`. Second, if `(material->flags & 0x4000) != 0`, that bit is cleared in place via `material->flags -= 0x4000` (yielding `add eax, 0xffffc000` in MSVC 2003); otherwise, the non-virtual member helper `je_render_005acb30` is called on `this`. Finally, a 64-byte stack buffer (`char shaderName[64]`) is populated via the cdecl formatting helper `je_render_005d5030(shaderName, 64, fmt, material->nameBlock->name)` and passed along with `0` to the virtual method at vtable offset `0x22c` (index 139). ABI & codegen notes: `__thiscall` (`ecx` = `this`, `ret 0x4`), `/GS` cookie protection is automatically emitted (`sub esp, 0x44` + `je_crt_006b2a40`) due to the 64-byte local `char` buffer, and x87 unordered equality (`fld` + `fld` + `fucompp` + `fnstsw ax` + `test ah, 0x44` + `jp`) skips the `0x40000` vtable call on NaN or non-zero values. Edge cases for modders: `material` and `material->nameBlock` are dereferenced without null checks, the formatted name is bounded to 64 bytes, and bit `0x4000` acts as a one-shot bypass that suppresses `je_render_005acb30` on the first call and clears itself immediately.
 */

#include "je_common.h"

extern "C" int __cdecl FormatString(char* dst, int maxLen, const char* fmt, ...);

struct MaterialNameBlock {
    uint32_t reserved0;
    uint32_t reserved4;
    char name[1];
};

struct RenderMaterial {
    uint32_t pad00[3];
    MaterialNameBlock* nameBlock;
    uint32_t pad10;
    uint32_t flags;
    uint32_t pad18[3];
    float alpha;
};

class AuroraRendererD3D9 {
public:
    virtual void ReservedVFunc_000();
    virtual void ReservedVFunc_001();
    virtual void ReservedVFunc_002();
    virtual void ReservedVFunc_003();
    virtual void ReservedVFunc_004();
    virtual void ReservedVFunc_005();
    virtual void ReservedVFunc_006();
    virtual void ReservedVFunc_007();
    virtual void ReservedVFunc_008();
    virtual void ReservedVFunc_009();
    virtual void ReservedVFunc_010();
    virtual void ReservedVFunc_011();
    virtual void ReservedVFunc_012();
    virtual void ReservedVFunc_013();
    virtual void ReservedVFunc_014();
    virtual void ReservedVFunc_015();
    virtual void ReservedVFunc_016();
    virtual void ReservedVFunc_017();
    virtual void ReservedVFunc_018();
    virtual void ReservedVFunc_019();
    virtual void ReservedVFunc_020();
    virtual void ReservedVFunc_021();
    virtual void ReservedVFunc_022();
    virtual void ApplyRenderState(uint32_t mask);
    virtual void ReservedVFunc_024();
    virtual void ReservedVFunc_025();
    virtual void ReservedVFunc_026();
    virtual void ReservedVFunc_027();
    virtual void ReservedVFunc_028();
    virtual void ReservedVFunc_029();
    virtual void ReservedVFunc_030();
    virtual void ReservedVFunc_031();
    virtual void ReservedVFunc_032();
    virtual void ReservedVFunc_033();
    virtual void ReservedVFunc_034();
    virtual void ReservedVFunc_035();
    virtual void ReservedVFunc_036();
    virtual void ReservedVFunc_037();
    virtual void ReservedVFunc_038();
    virtual void ReservedVFunc_039();
    virtual void ReservedVFunc_040();
    virtual void ReservedVFunc_041();
    virtual void ReservedVFunc_042();
    virtual void ReservedVFunc_043();
    virtual void ReservedVFunc_044();
    virtual void ReservedVFunc_045();
    virtual void ReservedVFunc_046();
    virtual void ReservedVFunc_047();
    virtual void ReservedVFunc_048();
    virtual void ReservedVFunc_049();
    virtual void ReservedVFunc_050();
    virtual void ReservedVFunc_051();
    virtual void ReservedVFunc_052();
    virtual void ReservedVFunc_053();
    virtual void ReservedVFunc_054();
    virtual void ReservedVFunc_055();
    virtual void ReservedVFunc_056();
    virtual void ReservedVFunc_057();
    virtual void ReservedVFunc_058();
    virtual void ReservedVFunc_059();
    virtual void ReservedVFunc_060();
    virtual void ReservedVFunc_061();
    virtual void ReservedVFunc_062();
    virtual void ReservedVFunc_063();
    virtual void ReservedVFunc_064();
    virtual void ReservedVFunc_065();
    virtual void ReservedVFunc_066();
    virtual void ReservedVFunc_067();
    virtual void ReservedVFunc_068();
    virtual void ReservedVFunc_069();
    virtual void ReservedVFunc_070();
    virtual void ReservedVFunc_071();
    virtual void ReservedVFunc_072();
    virtual void ReservedVFunc_073();
    virtual void ReservedVFunc_074();
    virtual void ReservedVFunc_075();
    virtual void ReservedVFunc_076();
    virtual void ReservedVFunc_077();
    virtual void ReservedVFunc_078();
    virtual void ReservedVFunc_079();
    virtual void ReservedVFunc_080();
    virtual void ReservedVFunc_081();
    virtual void ReservedVFunc_082();
    virtual void ReservedVFunc_083();
    virtual void ReservedVFunc_084();
    virtual void ReservedVFunc_085();
    virtual void ReservedVFunc_086();
    virtual void ReservedVFunc_087();
    virtual void ReservedVFunc_088();
    virtual void ReservedVFunc_089();
    virtual void ReservedVFunc_090();
    virtual void ReservedVFunc_091();
    virtual void ReservedVFunc_092();
    virtual void ReservedVFunc_093();
    virtual void ReservedVFunc_094();
    virtual void ReservedVFunc_095();
    virtual void ReservedVFunc_096();
    virtual void ReservedVFunc_097();
    virtual void ReservedVFunc_098();
    virtual void ReservedVFunc_099();
    virtual void ReservedVFunc_100();
    virtual void ReservedVFunc_101();
    virtual void ReservedVFunc_102();
    virtual void ReservedVFunc_103();
    virtual void ReservedVFunc_104();
    virtual void ReservedVFunc_105();
    virtual void ReservedVFunc_106();
    virtual void ReservedVFunc_107();
    virtual void ReservedVFunc_108();
    virtual void ReservedVFunc_109();
    virtual void ReservedVFunc_110();
    virtual void ReservedVFunc_111();
    virtual void ReservedVFunc_112();
    virtual void ReservedVFunc_113();
    virtual void ReservedVFunc_114();
    virtual void ReservedVFunc_115();
    virtual void ReservedVFunc_116();
    virtual void ReservedVFunc_117();
    virtual void ReservedVFunc_118();
    virtual void ReservedVFunc_119();
    virtual void ReservedVFunc_120();
    virtual void ReservedVFunc_121();
    virtual void ReservedVFunc_122();
    virtual void ReservedVFunc_123();
    virtual void ReservedVFunc_124();
    virtual void ReservedVFunc_125();
    virtual void ReservedVFunc_126();
    virtual void ReservedVFunc_127();
    virtual void ReservedVFunc_128();
    virtual void ReservedVFunc_129();
    virtual void ReservedVFunc_130();
    virtual void ReservedVFunc_131();
    virtual void ReservedVFunc_132();
    virtual void ReservedVFunc_133();
    virtual void ReservedVFunc_134();
    virtual void ReservedVFunc_135();
    virtual void ReservedVFunc_136();
    virtual void ReservedVFunc_137();
    virtual void ReservedVFunc_138();
    virtual void BindShaderName(const char* name, int slot);

    void SyncRenderState();
    void sub_00602a20(RenderMaterial* material);
};

void AuroraRendererD3D9::sub_00602a20(RenderMaterial* material) {
    char shaderName[64];

    if ((material->flags & 0x2) != 0 || material->alpha == 0.0f) {
        ApplyRenderState(0x40000);
    }

    if ((material->flags & 0x4000) != 0) {
        material->flags -= 0x4000;
    } else {
        SyncRenderState();
    }

    FormatString(shaderName, 64, "%s", material->nameBlock->name);
    BindShaderName(shaderName, 0);
}
