// Function: je_render_005c8110
// Address:  0x005c8110 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:38:54.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8110
/*
 * Notes:
 * sub_005c8110 is a renderer helper that ensures a process-lifetime shader state object exists, then applies two caller-supplied parameters together with a global extra pointer. The first call runs GetShaderState and caches the result in a local static; later calls skip construction. Apply is a thiscall on the cached object. Modders hooking shader setup should treat the cached pointer as sticky for the rest of the process and preserve the three-argument Apply signature. If GetShaderState returns null, the subsequent thiscall will crash, so replacement factories must always return a live object. The extra global is read on every call, not only during initialization.
 */

class ShaderState_005c8110 {
public:
    void Apply(void* a, void* b, void* c);
};
ShaderState_005c8110* GetShaderState_005c8110();
extern void* g_pShaderExtra_005c8110;
void __cdecl sub_005c8110(void* a, void* b) {
    static ShaderState_005c8110* s_pState = GetShaderState_005c8110();
    s_pState->Apply(a, b, g_pShaderExtra_005c8110);
}
