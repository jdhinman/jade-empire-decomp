// Function: je_game_00682f60
// Address:  0x00682f60 (655 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:26:54.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682f60
/*
 * Notes:
 * Destructor for a large fixed-capacity object pool container (CPoolManager, spanning 0x20980 bytes). In its body, it releases two heap-allocated dynamic object arrays via array delete[] (element sizes 0x84 at +0x20974 and 0x54 at +0x2097C) whenever their pointers are non-null, invoking each element destructor before freeing the backing allocation. It then unwinds 18 embedded fixed-size object pools in reverse declaration order via the runtime vector destructor iterator: 5x0x10C at +0x20434, 20x0xDC at +0x1F300, 30x0xF4 at +0x1D664, 50x0x104 at +0x1A398, 10x0xDC at +0x19AFC, 20x0xE0 at +0x18978, 30x0xF4 at +0x16CDC, 20x0x11C at +0x156A8, 50x0xF4 at +0x126FC, 10x0x138 at +0x11AC8, 30x0x158 at +0x0F274, 5x0x164 at +0x0EB7C, 1x0x1A4 at +0x0E9D4, 3x0x168 at +0x0E598, 30x0x178 at +0x0B984, 70x0x118 at +0x06CF0, 70x0xF4 at +0x02A34, and 30x0x168 at +0x00000, each paired with a 4-byte active-count slot. Helpful for modders mapping game entity pool capacities and memory offsets.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CDynElem84 { uint8_t m_pad[0x84]; ~CDynElem84(); };
struct CDynElem54 { uint8_t m_pad[0x54]; ~CDynElem54(); };

struct CElem168 { uint8_t m_pad[0x168]; ~CElem168(); };
struct CElem0F4 { uint8_t m_pad[0x0f4]; ~CElem0F4(); };
struct CElem118 { uint8_t m_pad[0x118]; ~CElem118(); };
struct CElem178 { uint8_t m_pad[0x178]; ~CElem178(); };
struct CElem1A4 { uint8_t m_pad[0x1a4]; ~CElem1A4(); };
struct CElem164 { uint8_t m_pad[0x164]; ~CElem164(); };
struct CElem158 { uint8_t m_pad[0x158]; ~CElem158(); };
struct CElem138 { uint8_t m_pad[0x138]; ~CElem138(); };
struct CElem11C { uint8_t m_pad[0x11c]; ~CElem11C(); };
struct CElem0E0 { uint8_t m_pad[0x0e0]; ~CElem0E0(); };
struct CElem0DC { uint8_t m_pad[0x0dc]; ~CElem0DC(); };
struct CElem104 { uint8_t m_pad[0x104]; ~CElem104(); };
struct CElem10C { uint8_t m_pad[0x10c]; ~CElem10C(); };

struct CPoolManager {
    CElem168 m_arr00[0x1e]; uint32_t m_n00;
    CElem0F4 m_arr01[0x46]; uint32_t m_n01;
    CElem118 m_arr02[0x46]; uint32_t m_n02;
    CElem178 m_arr03[0x1e]; uint32_t m_n03;
    CElem168 m_arr04[0x03]; uint32_t m_n04;
    CElem1A4 m_arr05[0x01]; uint32_t m_n05;
    CElem164 m_arr06[0x05]; uint32_t m_n06;
    CElem158 m_arr07[0x1e]; uint32_t m_n07;
    CElem138 m_arr08[0x0a]; uint32_t m_n08;
    CElem0F4 m_arr09[0x32]; uint32_t m_n09;
    CElem11C m_arr10[0x14]; uint32_t m_n10;
    CElem0F4 m_arr11[0x1e]; uint32_t m_n11;
    CElem0E0 m_arr12[0x14]; uint32_t m_n12;
    CElem0DC m_arr13[0x0a]; uint32_t m_n13;
    CElem104 m_arr14[0x32]; uint32_t m_n14;
    CElem0F4 m_arr15[0x1e]; uint32_t m_n15;
    CElem0DC m_arr16[0x14]; uint32_t m_n16;
    CElem10C m_arr17[0x05]; uint32_t m_n17;
    CDynElem84* m_pArrA;
    uint32_t m_nCountA;
    CDynElem54* m_pArrB;

    ~CPoolManager();
};

CPoolManager::~CPoolManager() {
    if (m_pArrA != 0) {
        delete[] m_pArrA;
    }
    if (m_pArrB != 0) {
        delete[] m_pArrB;
    }
}
