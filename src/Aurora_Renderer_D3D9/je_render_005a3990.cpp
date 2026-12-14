// Function: je_render_005a3990
// Address:  0x005a3990 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:07:53.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3990
/*
 * Notes:
 * CUser::Run loads the pointer at offset 0x6C and passes it, plus a mode integer, to a cdecl helper. The helper pops both arguments, which is why this function adds 8 to esp after the call. Mode 0 and mode 1 are two separate functions with the same body otherwise. The pointer is not null-checked here. If the slot at +0x6C is null, the helper still receives null. Mods that hook Run should preserve both the pointer and the mode. Nothing else on the object is read. The pad before +0x6C is whatever renderer state sits in front of this pointer, often a device or window object.
 */

void __cdecl Use(void* pObj, int nMode);

struct CUser {
    char m_pad0[0x6c];
    void* m_pObj;
    void Run();
};

void CUser::Run()
{
    Use(m_pObj, 0);
}
