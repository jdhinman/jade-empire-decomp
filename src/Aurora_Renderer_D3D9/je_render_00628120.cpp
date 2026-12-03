// Function: je_render_00628120
// Address:  0x00628120 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:19:52.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628120
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall destructor (VA 0x00628120, 196 bytes, 0 stack args, called by je_render_00628860) for an owning pointer-list subclass derived from BioWare's 12-byte CExoArrayList<T*> container. Struct layout: +0x00 `element` (T** backing buffer), +0x04 `num` (signed int32 active element count), +0x08 `array_size` (signed int32 allocated capacity). Behavior: iterates `i` from `0` to `num - 1`, deleting every non-null `element[i]` via `operator delete` (`je_crt_006b2306`) and clearing each freed slot to null; then calls inlined `Allocate(0)` to zero `array_size` and `element`, copy `min(0, num)` entries, and `delete[]` the prior backing buffer if non-null; finally resets `num = 0` and exits through the inlined base destructor `~CExoArrayList()` which re-checks `element != 0` after the CRT `operator delete` call due to pointer aliasing. ABI & SEH rationale: under MSVC .NET 2003 `/EHsc`, the derived destructor installs a standard `fs:0x0` unwind frame saving `this` to `[esp+0x8]` and setting EH state `0` around its body so exceptions unwind the `CExoArrayList` base subobject, then restores state `-1` before running `~CExoArrayList()`. Edge cases: safely handles empty arrays (`num <= 0`), sparse null entries, and already-null backing buffers; note that because `Allocate(0)` folds `count = (0 < num) ? 0 : num` into branchless `setg`/`sub`/`and`, negative `num` values would still skip the copy loop via `test ecx, ecx; jle`.
 */

#include "je_common.h"

struct RenderItem {
    uint32_t m_data;
};

template <class T>
class CExoArrayList {
public:
    T* element;
    int32_t num;
    int32_t array_size;

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int32_t s) {
        T* old_element = element;
        array_size = s;
        if (s > 0) {
            element = new T[s];
        } else {
            element = 0;
        }
        int32_t count = (s < num) ? s : num;
        for (int32_t i = 0; i < count; ++i) {
            element[i] = old_element[i];
        }
        if (old_element) {
            delete[] old_element;
        }
    }
};

class sub_00628120 : public CExoArrayList<RenderItem*> {
public:
    ~sub_00628120();
};

sub_00628120::~sub_00628120() {
    for (int32_t i = 0; i < num; ++i) {
        if (element[i]) {
            delete element[i];
            element[i] = 0;
        }
    }
    Allocate(0);
    num = 0;
}
