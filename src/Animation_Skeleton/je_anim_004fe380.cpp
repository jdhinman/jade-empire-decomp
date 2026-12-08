// Function: je_anim_004fe380
// Address:  0x004fe380 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:49:26.440Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe380
/*
 * Notes:
 * AnimOwner::Apply walks an inline array of 12-byte animation elements and re-binds each one into a resource block. The first call resolves a pair of -1 handle slots (handles[2]) through the owner object, the caller-supplied pool id and a global geometry descriptor; a zero result aborts the whole operation and is returned verbatim. The loop is guarded by m_count at this+0x08 and indexes an array based at this+0x04 with a 0xc stride that the compiler strength-reduces into a second induction variable. Per element the pool parameter becomes a local -1 handle: the incoming argument slot itself is reused as that local, which is why the write and the later reads address [esp+arg] instead of a fresh frame slot. BindEntry fills the handle plus a three-dword zero vector, SampleElem inspects the element and only on success SubmitEntry registers it against a global vertex descriptor. The function always returns 1 once the first resolution succeeded. Calling convention is __thiscall with two stack arguments (ret 0x8); the animation scheduler calls it, so a failed resolution is a silent skip rather than an error. Struct offsets: this+0x04 is the element array, this+0x08 its count, elements are three dwords each. Codegen notes: the element offset starts at zero and advances by 12 per iteration, giving the add ebx,0xc tail; the vector is zeroed with three immediate dword stores because the compiler expands the aggregate initialization of a 12-byte struct; the -1 handle reuses the incoming pool argument slot, so MSVC emits mov dword [esp+arg],0xffffffff right before the bind call.
 */

#include "je_common.h"

class CResBlock {
public:
    int ResolveHandles(void* handles, int pool, void* geometry);
    int BindEntry(void* handle, void* table, int unused);
    int SubmitEntry(void* handle, void* entry, void* vertex);
};

struct AnimElem {
    int m_data[3];
};

extern int g_geometryRef;
extern int g_vertexRef;

extern "C" int SampleElem(void* entry, void* vec);

struct AnimOwner {
    char m_pad00[4];
    AnimElem* m_elems;
    unsigned int m_count;

    int Apply(void* block, int pool);
};

int AnimOwner::Apply(void* block, int pool)
{
    int handles[2] = { -1, -1 };
    int found = (*(CResBlock* volatile*)&block)->ResolveHandles(handles, pool, &g_geometryRef);
    if (found == 0)
        return found;

    for (unsigned int i = 0; i < m_count; i++) {
        pool = -1;
        (*(CResBlock* volatile*)&block)->BindEntry(&pool, handles, 0);
        AnimElem* elem = &m_elems[i];
        Vector3 vec;
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = 0.0f;
        if (SampleElem(elem, &vec) == 0)
            (*(CResBlock* volatile*)&block)->SubmitEntry(&pool, elem, &g_vertexRef);
    }
    return 1;
}
