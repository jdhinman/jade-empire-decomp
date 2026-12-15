// Function: je_render_0060be50
// Address:  0x0060be50 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:11:06.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060be50
/*
 * Notes:
 * SetModelPartParamsByName(void* pModel, const char* pszPartName, int nParam1..nParam7) (Aurora_Renderer_D3D9.cpp, __cdecl, 91 bytes) is a named-part lookup wrapper in the Aurora D3D9 model/emitter animation subsystem. It resolves a model and part name into the concrete object and part-node pointers and, if found, forwards all seven trailing parameters to `UpdateModelPartParams`.
 * 
 * Parameters & Stack Layout:
 * - `pModel` (`[esp+0x4]`): model/scene container handle.
 * - `pszPartName` (`[esp+0x8]`): part/node name passed to `ResolveModelPart` (at 0x0060a3e0).
 * - `nParam1..nParam7` (`[esp+0xc]..[esp+0x24]`): seven 32-bit parameter words forwarded verbatim.
 * - Locals (`0x8`-byte frame): `CAurPartNode* pNode` at `[esp+0x0]` and `CAurModelObject* pObj` at `[esp+0x4]`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `ResolveModelPart(pModel, pszPartName, &pObj, &pNode)`, which initializes both output pointers and looks up the named part.
 * 2. If `ResolveModelPart` returns `true` (`al != 0`), invokes `UpdateModelPartParams(pObj, pNode, nParam1..nParam7)` (at 0x0060a690), which checks the object's active time/state via virtual call `+0x270` and updates the part parameters.
 * 3. If resolution fails (`al == 0`), exits cleanly without side effects.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` uses an 8-byte stack frame with no callee-saved registers, pipelining loads and pushes of the 9 `__cdecl` arguments across `eax`/`ecx`/`edx` before `call 0x60a690; add esp, 0x24`.
 */

struct CAurModelObject;
struct CAurPartNode;

bool ResolveModelPart(void* pModel, const char* pszPartName, CAurModelObject** ppOutObj, CAurPartNode** ppOutNode);
void UpdateModelPartParams(
    CAurModelObject* pObj,
    CAurPartNode* pNode,
    int nParam1,
    int nParam2,
    int nParam3,
    int nParam4,
    int nParam5,
    int nParam6,
    int nParam7
);

void SetModelPartParamsByName(
    void* pModel,
    const char* pszPartName,
    int nParam1,
    int nParam2,
    int nParam3,
    int nParam4,
    int nParam5,
    int nParam6,
    int nParam7
) {
    CAurPartNode* pNode;
    CAurModelObject* pObj;
    if (ResolveModelPart(pModel, pszPartName, &pObj, &pNode)) {
        UpdateModelPartParams(pObj, pNode, nParam1, nParam2, nParam3, nParam4, nParam5, nParam6, nParam7);
    }
}
