// Function: je_game_00593070
// Address:  0x00593070 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:29:53.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00593070
/*
 * Notes:
 * For modders/texture tooling: the returned byte is the bytes-per-format code the engine uses when describing a texture, so a mod that ships custom textures should make sure its format tag lands in one of the supported ids (21/22/29 -> 8, 24/25 -> 1, 26/30 -> 4, 31 -> 2) or uses one of the DXT1..DXT5 FourCCs; any other tag yields 0 and is rejected/ignored by the three callers in the render path (je_render_005931e0, je_render_005935e0, je_render_00596c60). The numeric tags 23, 27 and 28 share the zero return path with unknown tags, i.e. they are not treated as supported formats here. Since the helper is a pure leaf with no globals, no vtable reads and no stack frame, it is safe to hook or replace in isolation when adding a new compressed format - only the tag constant needs to be added to the appropriate switch.
 */

unsigned char je_game_00593070(int nFormat)
{
    if (nFormat <= 31) {
        if (nFormat != 31) {
            switch (nFormat) {
            case 21:
            case 22:
            case 29:
                return 8;
            case 24:
            case 25:
                return 1;
            case 26:
            case 30:
                return 4;
            }
        } else {
            return 2;
        }
    } else {
        switch (nFormat) {
        case 0x31545844: // 'DXT1'
        case 0x32545844: // 'DXT2'
        case 0x33545844: // 'DXT3'
        case 0x34545844: // 'DXT4'
        case 0x35545844: // 'DXT5'
            return 8;
        }
    }
    return 0;
}
