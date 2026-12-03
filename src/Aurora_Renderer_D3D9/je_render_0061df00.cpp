// Function: je_render_0061df00
// Address:  0x0061df00 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:13:03.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061df00
/*
 * Notes:
 * Aurora renderer pair-validator at 0x0061df00 (thiscall, two int args, int 0/1 result). Saves this in ebx, hoists both args into esi/edi (a2 then a1), calls bool Check(a1, a2) as thiscall on its own object; on false tail-jumps to shared xor-eax return-0 epilogue. On true loads row-table pointer at +0x120 and addresses two rows with *13 strength reduction (lea/sub/add lea chain: x*8-x=7x, doubled to 14x, minus x = 13x, folded *4 in [eax+ecx*4] for 52-byte rows), pushing &rows[a2] then &rows[a1] for cdecl MergeRows(&rows[a1], &rows[a2]); on false jumps to the same return-0 epilogue, on true falls into mov-eax-1 success epilogue. Row struct is 13 ints (52 bytes); table base is a pointer member at +0x120, not inline (mov, not lea). Both callees return 1-byte bool tested via test-al-al. Frameless: push ebx/esi/edi only, no EBP, no stack frame, no CRT calls; all callees are renderer-TU functions. Useful for modders touching renderer validation tables: row stride 52, args are row indices validated pairwise.
 */

struct Row13 { int v[13]; };
bool MergeRows(Row13* a, Row13* b);
struct Owner3 {
    char _pad[0x120];
    Row13* rows;
    bool Check(int x, int y);
    int Run(int a1, int a2);
};
int Owner3::Run(int a1, int a2) {
    if (Check(a1, a2)) {
        if (MergeRows(&rows[a1], &rows[a2]))
            return 1;
    }
    return 0;
}
