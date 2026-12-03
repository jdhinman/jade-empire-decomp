// Function: je_crt_00582a10
// Address:  0x00582a10 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:51:25.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582a10
/*
 * Notes:
 * Non-virtual destructor for a composite GUI panel class inheriting from a 0xd4-byte CGuiBase. With an empty destructor body, the compiler emits the reverse-order member destruction sequence across SEH unwind states 6 down to 0: first the trailing control at +0xc80, then the 0x1fc-byte control at +0xa84, followed by five identical 0x1f0-byte slot controls at +0x894, +0x6a4, +0x4b4, +0x2c4, and +0xd4. Finally, it transitions to SEH state -1 and invokes the base CGuiBase destructor before restoring FS:[0]. Modders reversing panel layouts can use these exact member offsets to locate all seven child controls.
 */

typedef unsigned char uint8_t;

class CGuiBase {
public:
    ~CGuiBase();
    uint8_t m_pad00[0xd4];
};

class CGuiSlot1F0 {
public:
    ~CGuiSlot1F0();
    uint8_t m_pad00[0x1f0];
};

class CGuiSlot1FC {
public:
    ~CGuiSlot1FC();
    uint8_t m_pad00[0x1fc];
};

class CGuiSlotEnd {
public:
    ~CGuiSlotEnd();
    uint8_t m_pad00[0x10];
};

class CGuiMultiSlotPanel : public CGuiBase {
public:
    CGuiSlot1F0 m_slotD4;
    CGuiSlot1F0 m_slot2C4;
    CGuiSlot1F0 m_slot4B4;
    CGuiSlot1F0 m_slot6A4;
    CGuiSlot1F0 m_slot894;
    CGuiSlot1FC m_slotA84;
    CGuiSlotEnd m_slotC80;

    ~CGuiMultiSlotPanel();
};

CGuiMultiSlotPanel::~CGuiMultiSlotPanel() {
}
