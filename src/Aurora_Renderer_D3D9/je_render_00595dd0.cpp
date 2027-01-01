// Function: je_render_00595dd0
// Address:  0x00595dd0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:59.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595dd0
/*
 * Notes:
 * Renderer ready check at 0x00595DD0. this is ECX. The object stores a ready or resource pointer/flag at offset +0x5E8. If that field is zero the function returns 0 in EAX. If it is nonzero, control jumps to OtherReady, which supplies the real result. Caller 0x00597C60 uses this predicate before continuing a render path. There are no stack arguments and the zero path ends with a plain ret. Modders who leave +0x5E8 null will force the zero return and skip OtherReady. Changing the field to a non-null value is not enough by itself; OtherReady still decides the nonzero result.
 */

int OtherReady();
struct CRenderReady {
    char m_pad[0x5e8];
    int m_nReady;
    int GetReady();
};
int CRenderReady::GetReady() {
    if (m_nReady == 0)
        return 0;
    return OtherReady();
}
