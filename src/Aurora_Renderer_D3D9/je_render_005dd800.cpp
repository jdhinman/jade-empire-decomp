// Function: je_render_005dd800
// Address:  0x005dd800 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:59.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd800
/*
 * Notes:
 * This factory creates a D3D9 text-run object used by the Aurora renderer. It takes three cdecl arguments: the UTF-8 string, the font resource name, and a pointer to a 3-dword position or color vector. On success it returns the new 0x4c-byte CTextRun after the constructor converts the string to UTF-16, resolves the font, and stores the vector. The vector is copied by value onto the stack before the constructor call, so the caller pointer is only read, not retained. If operator new returns null, the factory returns null and does not dereference the text, font, or vector pointers. The SEH frame exists because the constructor can throw; if it does, the allocation is released by the new-expression unwind. Mods that spawn text runs should keep the 0x4c allocation size and the constructor argument order, and must tolerate a null return when the heap is exhausted.
 */

struct Vec3 {
    int x, y, z;
};
struct CTextRun {
    char data[0x4c];
    CTextRun(const char* sText, const char* sFont, Vec3 pos);
};
CTextRun* __cdecl sub_005dd800(const char* sText, const char* sFont, const Vec3* pPos) {
    return new CTextRun(sText, sFont, *pPos);
}
