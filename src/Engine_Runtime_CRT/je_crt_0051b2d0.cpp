// Function: je_crt_0051b2d0
// Address:  0x0051b2d0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:14.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b2d0
/*
 * Notes:
 * Purpose: Iterates through an embedded dynamic pointer array at this+0x0C and prunes elements whose virtual predicate (vtable +0x04) returns 0 (false). For each falsy element, it deletes the object via its virtual scalar deleting destructor (vtable +0x00, flag 1), removes the slot from the array via RemoveAt(i) (je_crt_0057ebe0), and decrements i so the shifted next element is not skipped on the subsequent i++.
 * 
 * Struct offsets & layout:
 * - Owning class (this): +0x00..+0x0B reserved/other fields; +0x0C embedded pointer array (CManagedObjectArray).
 * - CManagedObjectArray (at this+0x0C): +0x00 int32_t m_count (current element count), +0x04 uint32_t m_capacity (allocated capacity/padding), +0x08 CManagedObject **m_items (backing pointer buffer).
 * - CManagedObject vtable: +0x00 virtual ~CManagedObject() (scalar deleting destructor), +0x04 virtual int32_t UpdateOrCheck().
 * - Global assert system pointer: +0x08 points to CAssertLogger, whose Report(0x72b, file, 0) method (je_res_006531f0) is invoked on out-of-bounds array indexing (line 1835 / 0x72b).
 * 
 * ABI & codegen rationale:
 * - Standard __thiscall member function (this in ECX, 0 stack args) preserving ESI (loop index i) and EDI (&this->m_array).
 * - Reading m_array.m_count directly in the for-loop header without an alias pointer or volatile cast lets MSVC 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) schedule cmp [ecx+0xc], esi ahead of lea edi, [ecx+0xc], fall straight into the 16-byte aligned loop header (lea esp, [esp+0x0]), and inline both operator[] bounds checks identically.
 * - Using C++ delete on the polymorphic element naturally generates the null check (test ecx, ecx; je) and virtual deleting destructor dispatch (push 1; call [edx]).
 * 
 * Edge cases & modding considerations:
 * - If m_count <= 0 on entry, the function returns immediately without reading m_items.
 * - The first m_array[i] access dereferences the pointer unconditionally to invoke the virtual predicate, so null pointers in the array prior to the check will crash; however, delete still null-checks the second fetch in case the predicate cleared the slot.
 * - Removing elements compacts the array in place; any hook or mod altering the array during the predicate callback must keep m_count and indices coherent with the i-- / i++ adjustment.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_51b2d0;
static const char g_file_51b2d0[] = "x";

struct Obj_51b2d0 {
    virtual ~Obj_51b2d0();
    virtual int32_t pred_51b2d0();
};

struct Arr_51b2d0 {
    int32_t count;
    uint32_t pad04;
    Obj_51b2d0 **items;

    Obj_51b2d0 *&operator[](int32_t i) {
        if (i < 0 || i >= count) {
            g_as_51b2d0->logger->Report(0x72b, g_file_51b2d0, 0);
        }
        return items[i];
    }
    void removeAt_51b2d0(int32_t i);
};

struct C_51b2d0 {
    uint8_t pad00[0xc];
    Arr_51b2d0 arr;

    void sub_0051b2d0();
};

void C_51b2d0::sub_0051b2d0()
{
    for (int32_t i = 0; i < arr.count; ++i)
    {
        if (!arr[i]->pred_51b2d0())
        {
            delete arr[i];
            arr.removeAt_51b2d0(i);
            --i;
        }
    }
}
