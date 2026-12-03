// Function: je_anim_004a6f80
// Address:  0x004a6f80 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:40:00.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a6f80
/*
 * Notes:
 * Animation_Skeleton destructor (~ClassName) for Jade Empire SE (Aurora engine). Called via scalar deleting destructor je_anim_004a6f60. Tears down a skeleton instance: frees an array of 30 bone/transform pointers (member at +0x11c) via je_anim_004a7290, then three render-resource handles (vertex/index buffers at +0x108, +0xb4, +0xa0) via je_render_005a1a50, then the base Resource_Scripting destructor (je_res_00651550) at +0. SEH frame tracks construction state (3..0) so partial destruction runs correctly if a member destructor throws. Modding: skeleton lifetime tied to animation system; buffers must be released before base resource; offsets are fixed by Aurora struct layout—do not reorder members. thiscall, no return value.
 */

void cpp_free(void* p);

struct BaseRes {
    void* ptr;
    char pad[0xa0 - 4];
    __declspec(noinline) ~BaseRes() {
        if (ptr) cpp_free(ptr);
    }
};

struct RenderMember {
    void* ptr;
    char pad[0x14 - 4];
    __declspec(noinline) ~RenderMember() {
        if (ptr) cpp_free(ptr);
    }
};

struct ArrayMember {
    void* arr[30];
    __declspec(noinline) ~ArrayMember() {
        for (int i = 0; i < 30; i++) cpp_free(arr[i]);
    }
};

struct MyClass : BaseRes {
    RenderMember m0;
    RenderMember m1;
    char gap1[0x40];
    RenderMember m2;
    ArrayMember m3;
};

MyClass::~MyClass() {}

MyClass g_obj;
