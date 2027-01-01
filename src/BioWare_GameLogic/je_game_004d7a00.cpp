// Function: je_game_004d7a00
// Address:  0x004d7a00 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:16.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d7a00
/*
 * Notes:
 * GameManager destructor at VA 0x004d7a00, 89 bytes, thiscall with no stack arguments. It first destroys the 60-element array of 0x74-byte items at offset +0x3f4 using the MSVC vector destructor iterator, then runs the base destructor at 0x004d8da0. The same +0x3f4 / 60 / 0x74 layout is used by the matched loader at 0x004d7a60. Changing the array count or element size breaks both teardown and every later access to those encounter slots. The SEH frame exists so a throw while destroying one item still unwinds the rest of the array and the base.
 */

#include "je_common.h"

struct Base004d7a00 {
    char pad[0x3f4];
    ~Base004d7a00();
};

struct Item74004d7a00 {
    char data[0x74];
    ~Item74004d7a00();
};

struct GameManager004d7a00 : Base004d7a00 {
    Item74004d7a00 m_items[0x3c];
    ~GameManager004d7a00();
};

GameManager004d7a00::~GameManager004d7a00()
{
}
