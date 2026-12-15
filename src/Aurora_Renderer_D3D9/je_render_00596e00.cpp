// Function: je_render_00596e00
// Address:  0x00596e00 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:44:49.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596e00
/*
 * Notes:
 * CheckD3DResult (Aurora_Renderer_D3D9.cpp, VA 0x00596E00) is a free `__cdecl` Direct3D 9 error-checking and diagnostic logging helper invoked via macro wrappers across the D3D9 renderer subsystem.
 * 
 * Parameters:
 * - `hr` (long / HRESULT, `[esp+4]`): status code returned by a Direct3D 9 API call.
 * - `sFileName` (const char*, `[esp+8]`): source file path (`__FILE__`) of the call site.
 * - `nLineNumber` (int, `[esp+12]`): source line number (`__LINE__`) of the call site.
 * - Return value (`bool` in AL): `true` if `hr < 0` (`FAILED(hr)`), `false` otherwise (`S_OK` or non-error positive status).
 * 
 * Algorithm and side effects: fast-paths `hr == 0` (`S_OK`) by returning `false` immediately without touching the DirectX error lookup tables. For any non-zero `hr`, calls `__stdcall` `DXGetErrorString9A(hr)` (VA 0x0069D936) and `DXGetErrorDescription9A(hr)` (VA 0x006AF5E4), formats `"%s(%i): %s - %s\n"` through the renderer debug logger `LogRendererDebug` (VA 0x00596CE0), and returns `hr < 0`.
 * 
 * Edge cases and invariants: non-zero success codes (`hr > 0`, e.g., `S_FALSE`) are still logged as diagnostics, while the return value remains `false` because only negative `HRESULT` values represent failure.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): `edi` is saved only on the non-zero path to preserve the first `__stdcall` string across the second call; the final `hr < 0` test compiles to `xor eax, eax; test esi, esi; pop edi; setl al`.
 */

#include "je_common.h"

extern "C" const char* __stdcall DXGetErrorString9A(long hr);
extern "C" const char* __stdcall DXGetErrorDescription9A(long hr);
extern "C" void LogRendererDebug(const char* sFormat, ...);

bool CheckD3DResult(long hr, const char* sFileName, int nLineNumber) {
    if (hr == 0) {
        return false;
    }
    const char* sErrStr = DXGetErrorString9A(hr);
    const char* sErrDesc = DXGetErrorDescription9A(hr);
    LogRendererDebug("%s(%i): %s - %s\n", sFileName, nLineNumber, sErrStr, sErrDesc);
    return hr < 0;
}
