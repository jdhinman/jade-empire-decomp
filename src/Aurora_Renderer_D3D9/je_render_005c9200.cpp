// Function: je_render_005c9200
// Address:  0x005c9200 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:44.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9200
/*
 * Notes:
 * Second cdecl shader-state trampoline. It uses its own guard bit and function-local static pointer, initialized once from 0x0063dbd0, then forwards the single argument to 0x0063d620. EH state 0 covers the getter so a throw leaves the static uninitialized. Callers are the 0x005c9e80 / 0x005c9ed0 / 0x005c9f20 trio, which also call the sibling trampoline 0x005c7fe0. The two wrappers therefore share a getter but keep separate caches and separate apply methods, which is useful if one path mutates shader constants and the other binds a different state block. Mods should treat the cached pointer as immortal after first use. There is no null check after the getter. Argument is an opaque pointer passed through in the same stack slot the caller provided.
 */

class ShaderState_005c9200 {
public:
    void Apply(void* p);
};
ShaderState_005c9200* GetShaderState_005c9200();
void __cdecl sub_005c9200(void* p) {
    static ShaderState_005c9200* s_pState = GetShaderState_005c9200();
    s_pState->Apply(p);
}
