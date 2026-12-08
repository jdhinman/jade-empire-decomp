// Function: je_game_0040e820
// Address:  0x0040e820 (637 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:31.559Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040e820
/*
 * Notes:
 * Constructor of a large BioWare game-logic object (637 B, __thiscall, this in ECX, no stack args). It builds three GameString members (+0x8, +0x14, +0x74), a 0xeaac-byte subsystem at +0xdc and an inline SubState at +0xeb88 under SEH unwind states 1/2/4, calls the engine global-init hook, assigns the empty-string singletons, then seeds the SubState: object id from a global, 1.0f vector/scale defaults, 5.0f and 30.0f floats, -1 sentinel ints, and finally sets a process-wide initialized flag. All stores hit fixed offsets of this, so the body is one long store run; the only codegen-sensitive spots are stores whose value comes from a global load or an immediate, which the scheduler otherwise sinks to the end of the run. The two pinned stores use a named reference alias (&member) because a direct member store is rematerializable and gets sunk by the scheduler.
 */

#include "je_common.h"

extern uint32_t g_nInitValA;
extern uint32_t g_nInitValB;
extern uint32_t g_nBodyValA;
extern uint32_t g_nBodyValB;
extern uint32_t g_bInitialized;
extern const char g_szEmpty0[];
extern const char g_szEmpty1[];
extern const char g_szEmpty2[];

void GlobalInitHook();

struct GameString {
    char *m_sString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    GameString();
    ~GameString();
    GameString &operator=(const char *szText);
};

struct LargeSubsystem {
    uint8_t m_aRaw[0xeaac];

    LargeSubsystem();
    ~LargeSubsystem();
};

struct SubState {
    uint32_t m_nObjId;
    uint8_t m_pad04[0x08];
    uint32_t m_nField0c;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    float m_fField1c;
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2c;
    uint32_t m_nField30;
    int32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3c;
    uint32_t m_nField40;
    uint8_t m_bField44;
    uint8_t m_pad45[0x3f];
    uint32_t m_nField84;
    float m_fField88;
    float m_fField8c;
    float m_fField90;
    uint32_t m_nField94;
    uint32_t m_nField98;
    uint32_t m_nField9c;
    float m_fFielda0;
    float m_fFielda4;
    uint32_t m_nFielda8;
    uint8_t m_bFieldac;
    uint8_t m_padad[0xff];
    float m_fField1ac;
    float m_fField1b0;
    float m_fField1b4;
    float m_fField1b8;
    int32_t m_nField1bc;
    uint32_t m_nField1c0;
    uint32_t m_nField1c4;
    uint32_t m_nField1c8;
    uint32_t m_pad1cc;

    SubState() {
        m_nObjId = g_nInitValA;
        m_nField28 = 0;
        m_nField2c = 0;
        m_nField30 = 0;
        m_nField34 = -1;
        m_nField38 = 0;
        m_nField3c = 0;
        m_nField40 = 0;
        m_bField44 = 0;
        m_nField9c = g_nInitValB;
        m_fField1ac = 0.0f;
        m_fField1b0 = 0.0f;
        m_fField1b4 = 0.0f;
    }
    ~SubState();
};

struct sub_0040e820 {
    uint32_t m_nField00;
    uint32_t m_nField04;
    GameString m_sName08;
    GameString m_sName14;
    uint32_t m_nField20;
    uint8_t m_pad24[0x08];
    uint32_t m_nField2c;
    uint32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3c;
    uint32_t m_nField40;
    uint32_t m_nField44;
    uint32_t m_nField48;
    uint32_t m_nField4c;
    uint32_t m_nField50;
    uint32_t m_nField54;
    uint8_t m_pad58[0x08];
    uint32_t m_nField60;
    uint32_t m_nField64;
    uint32_t m_nField68;
    uint32_t m_nField6c;
    uint32_t m_nField70;
    GameString m_sName74;
    uint8_t m_pad80[0x08];
    float m_fField88;
    uint32_t m_nField8c;
    int32_t m_nField90;
    int32_t m_nField94;
    uint32_t m_nField98;
    uint32_t m_nField9c;
    uint32_t m_nFielda0;
    uint8_t m_pada4[0x0c];
    uint32_t m_nFieldb0;
    uint32_t m_nFieldb4;
    uint32_t m_nFieldb8;
    uint32_t m_nFieldbc;
    uint32_t m_nFieldc0;
    uint32_t m_nFieldc4;
    uint32_t m_nFieldc8;
    uint32_t m_nFieldcc;
    uint32_t m_nFieldd0;
    uint32_t m_nFieldd4;
    uint32_t m_nFieldd8;
    LargeSubsystem m_subDc;
    SubState m_subEb88;
    uint32_t m_nFieldEd58;
    uint32_t m_nFieldEd5c;

    sub_0040e820();
};

sub_0040e820::sub_0040e820() : m_nFieldEd58(1), m_nFieldEd5c(0) {

    GlobalInitHook();
    m_nField00 = 0x2a6ad;
    m_nField04 = 0;
    m_sName08 = g_szEmpty0;
    m_sName14 = g_szEmpty1;
    m_nField98 = 0;
    m_nField9c = 0;
    m_nFieldcc = 0;
    m_nFieldd0 = 0;
    m_nFieldd4 = 0;
    m_nFieldbc = 0;
    m_nFielda0 = 0;
    m_nFieldb0 = 0;
    m_nFieldb8 = 0;
    m_fField88 = -1.0f;
    m_nField8c = 0;
    m_nField90 = -1;
    m_nField94 = -1;
    m_nFieldb4 = 0;
    m_nField38 = 1;
    m_nField20 = 0;
    m_nField3c = 0;
    m_nField40 = 0;
    m_nField44 = 0;
    m_nField48 = 0;
    m_nField4c = 1;
    m_nField64 = 0;
    m_nField68 = 0;
    m_nField6c = 0;
    m_nField30 = 0;
    m_nField34 = 0;
    m_nField50 = 0;
    m_nField54 = 0;
    m_nFieldc0 = 0;
    m_nFieldc4 = 0;
    m_nFieldc8 = 0;
    m_nFieldd8 = 0;
    m_nField70 = 0;
    m_sName74 = g_szEmpty2;
    { uint32_t& r = m_subEb88.m_nObjId; r = g_nBodyValA; }
    m_subEb88.m_nField0c = 0;
    m_subEb88.m_nField10 = 0;
    m_subEb88.m_nField14 = 0;
    m_nField2c = 0;
    m_subEb88.m_nField18 = 0;
    m_nField60 = 1;
    m_subEb88.m_fField1c = 1.0f;
    m_subEb88.m_nField20 = 1;
    m_subEb88.m_nField24 = 0;
    m_subEb88.m_nField84 = 0;
    m_subEb88.m_fField88 = 1.0f;
    m_subEb88.m_fField8c = 1.0f;
    m_subEb88.m_fField90 = 1.0f;
    m_subEb88.m_nField9c = g_nBodyValB;
    m_subEb88.m_nFielda8 = 0;
    { float& r = m_subEb88.m_fFielda0; r = 5.0f; }
    m_subEb88.m_fField1ac = 1.0f;
    m_subEb88.m_fField1b0 = 1.0f;
    m_subEb88.m_fField1b4 = 1.0f;
    m_subEb88.m_fField1b8 = 1.0f;
    m_subEb88.m_nField94 = 0;
    m_subEb88.m_nField98 = 0;
    m_subEb88.m_bFieldac = 0;
    m_subEb88.m_nField1bc = -1;
    m_subEb88.m_nField1c0 = 0;
    m_subEb88.m_nField1c4 = 0;
    m_subEb88.m_nField1c8 = 0;
    m_subEb88.m_fFielda4 = 30.0f;
    g_bInitialized = 1;
}
