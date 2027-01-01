// Function: je_render_005c7fe0
// Address:  0x005c7fe0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:42.903Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7fe0
/*
 * Notes:
 * cdecl renderer helper with one stack argument and caller cleanup. On first call it tests a guard bit, sets the bit, and stores the pointer returned by 0x0063dbd0 into a function-local static. The SEH frame around that initialization rolls the guard back if the getter throws. After the cache is warm, the function reloads the static pointer into ECX, pushes the original argument, and calls 0x0063cec0. Sibling 0x005c9200 is the same wrapper with a different apply method. Callers include 0x005c87f0, 0x005c8a70, and the 0x005c9e80 family. Because the static is cached for the process lifetime, a mod that replaces the shader-state object must run before the first call or also patch the cached pointer. The argument is forwarded unchanged; this wrapper does not null-check the cached pointer, so a failed getter that returns null will crash on the subsequent thiscall.
 */

class ShaderState_005c7fe0 {
public:
    void Apply(void* p);
};
ShaderState_005c7fe0* GetShaderState_005c7fe0();
void __cdecl sub_005c7fe0(void* p) {
    static ShaderState_005c7fe0* s_pState = GetShaderState_005c7fe0();
    s_pState->Apply(p);
}
