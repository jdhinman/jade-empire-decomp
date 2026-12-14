// Function: je_render_0061caf0
// Address:  0x0061caf0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:36.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061caf0
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCAurShaderDistortLayer@@UAEPAXI@Z`) occupying vtable slot 0 (`0x0070cc44`) for the Aurora Direct3D 9 shader distortion layer object (`CAurShaderDistortLayer`, associated with UV/distortion shader parameters `channelscale`, `channeltranslate`, `distort`, `distortangle`, and `distortionamplitude`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CAurShaderDistortLayer::~CAurShaderDistortLayer()` (`0x0061cb10`), releasing owned D3D9 shader/scene resources and member containers.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or stack/embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CAurShaderDistortLayer()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CAurShaderDistortLayer {
public:
    ~CAurShaderDistortLayer();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAurShaderDistortLayer::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CAurShaderDistortLayer();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
