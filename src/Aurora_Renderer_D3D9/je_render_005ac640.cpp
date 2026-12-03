// Function: je_render_005ac640
// Address:  0x005ac640 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:13:31.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac640
/*
 * Notes:
 * Purpose: Virtual destructor for a D3D9 renderer object in Aurora_Renderer_D3D9.cpp that owns a dynamic array of polymorphic child objects and maintains a global live-instance counter. On destruction it deletes every non-null element through vtable slot 0 (scalar deleting destructor with flag 1), resizes its internal pointer array to 0 (freeing the backing buffer), decrements the global counter, runs the member array destructor, and tears down the base class.
 * 
 * Struct layout (this in ECX): +0x00 vtable pointer (set to derived vftable on entry, restored to base vftable on exit); +0x04..+0x2b 40 bytes (0x28) of trivially destructible base/derived fields; +0x2c PtrArray::data (RenderItem** backing allocation); +0x30 PtrArray::count (int32_t element count).
 * 
 * ABI & MSVC 2003 codegen rationale: Uses __thiscall with 0 stack arguments. Under /EHsc, MSVC sets up an fs:0 unwind frame with state 1 while both BaseObject and PtrArray are live, transitions to state 0 (byte store) immediately before the inlined ~PtrArray() operator delete call, and inlines BaseObject::~BaseObject() as a vtable restore. Inlining Resize(0) sets count = 0 before data = 0, lowers min(oldCount, 0) to the branchless setg/sub/and idiom (retaining the guarded copy loop), and conditionally frees the previous buffer.
 * 
 * Edge cases: Safely skips the element deletion loop when count <= 0, skips null slots inside the pointer array before virtual dispatch, and guards the Resize(0) deallocation against a null old buffer while relying on operator delete(NULL) being a no-op during ~PtrArray().
 */

#include "je_common.h"

struct RenderItem {
    virtual ~RenderItem();
};

template <typename T>
struct PtrArray {
    T* data;
    int32_t count;

    ~PtrArray() {
        delete[] data;
    }

    void Resize(int32_t newCount) {
        int32_t oldCount = count;
        T* oldData = data;
        count = newCount;
        if (newCount > 0) {
            data = new T[newCount];
        } else {
            data = 0;
        }
        int32_t copyCount = (oldCount > newCount) ? newCount : oldCount;
        for (int32_t i = 0; i < copyCount; ++i) {
            data[i] = oldData[i];
        }
        if (oldData) {
            delete[] oldData;
        }
    }
};

extern int32_t g_renderObjectCount;

struct BaseObject {
    uint32_t pad[10];
    virtual ~BaseObject() {}
};

struct sub_005ac640 : public BaseObject {
    PtrArray<RenderItem*> items;
    virtual ~sub_005ac640();
};

sub_005ac640::~sub_005ac640() {
    for (int32_t i = 0; i < items.count; ++i) {
        delete items.data[i];
    }
    items.Resize(0);
    --g_renderObjectCount;
}
