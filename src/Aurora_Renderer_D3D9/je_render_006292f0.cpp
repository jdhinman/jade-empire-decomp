// Function: je_render_006292f0
// Address:  0x006292f0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:19.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006292f0
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CAuroraModelManager::LoadModelFromBuffer` in the Aurora D3D9 renderer subsystem (adjacent to binary `.mdl`/`.mdx` model loading and version/platform validation strings). It instantiates a stack-allocated 24-byte `CAuroraModelLoader` helper object, zeroes its version/flags field at offset `+0x14`, and invokes `CAuroraModelLoader::LoadBinaryModel` on the supplied model buffer.
 * 
 * Parameters and stack layout:
 * Uses `__thiscall` / `__stdcall` with one 32-bit pointer parameter `pModelData` (`[esp+0x1C]` after allocating the `0x18`-byte local frame), cleaned up by the callee (`ret 0x4`).
 * - `loader` (`[esp+0x00 .. esp+0x17]`): 24-byte stack-allocated `CAuroraModelLoader` instance.
 * - `loader + 0x14`: `int m_nVersionFlags` (zero-initialized prior to loading).
 * 
 * Algorithm and side effects:
 * 1. Allocates 24 bytes (`sub esp, 0x18`) on the stack for `loader`.
 * 2. Loads `pModelData` from `[esp+0x1C]` and pushes it as the argument to `LoadBinaryModel`.
 * 3. Computes `&loader` into `ecx` (`lea ecx, [esp+0x4]` after the push) and zeroes `loader.m_nVersionFlags` (`mov DWORD PTR [esp+0x18], 0x0`).
 * 4. Calls `CAuroraModelLoader::LoadBinaryModel(pModelData)` (at VA 0x00628F60), releases the 24-byte frame (`add esp, 0x18`), and returns (`ret 0x4`).
 * 
 * Edge cases and compiler codegen:
 * Under MSVC 7.1 `/O2 /Oy`, scheduling `mov DWORD PTR [esp+0x18], 0x0` after `push eax` and `lea ecx, [esp+0x4]` cleanly populates the `+0x14` member offset right before the call in 8 instructions.
 */

class CAuroraModelLoader {
public:
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nVersionFlags;

    void LoadBinaryModel(void* pModelData);
};

class CAuroraModelManager {
public:
    void LoadModelFromBuffer(void* pModelData);
};

void CAuroraModelManager::LoadModelFromBuffer(void* pModelData) {
    CAuroraModelLoader loader;
    loader.m_nVersionFlags = 0;
    loader.LoadBinaryModel(pModelData);
}
