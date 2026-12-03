// Function: je_crt_0054cb30
// Address:  0x0054cb30 (1038 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:13:43.529Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054cb30
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall UI panel initialization method (VA 0x0054CB30, 1038 bytes, 0 stack args, 0x58-byte local stack frame with MSVC /EHsc SEH frame). On a panel/dialog object, it constructs two 12-byte BioString prefixes, reads item count from m_items (+0x2DC, 12-byte array header: count +0x00, capacity +0x04, data ptr +0x08), and resizes parallel dynamic arrays m_buttons (+0x2C4, element size 0x2C4) and m_labels (+0x2D0, element size 0x1F0). For each index i in [0, count), every array subscript performs an inline bounds check (index < 0 || index >= m_nCount) reporting assertion line 0x72B (1835) through the global assertion logger ([g_pAssertSystem+0x8]). Within the loop, it builds 1-based indexed control names via prefix + BioString(i + 1) (generating EH states 2->4 and 5->7 around the temporary BioString(int) arguments), binds each button and label control to the panel with flag 1, registers five UI event handlers (IDs 0x1D, 0x1E, 0x2A, 0x05, 0x29) on each button and one handler (ID 0x29) on each label, updates ControlBase flag bits at +0x38 (clearing mask 0x14 / setting 0x28 on buttons, clearing 0x04 / setting 0x08 on labels), initializes the embedded button sub-control at +0x28C from item->m_nTextId (+0x20), stores the item pointer at ControlBase +0x4C via an inline SetUserData setter (which preserves add eax, ebx materialization), and finishes with a final layout update call on this. Edge case: when m_items.m_nCount <= 0, the loop is skipped completely while both arrays are still resized and FinalizeLayout is still invoked.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t m_pad00;
    uint32_t m_pad04;
    AssertLogger *m_pLogger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szArrayFile[];
extern const char g_szPrefix1[];
extern const char g_szPrefix2[];

class BioString {
public:
    uint32_t m_data0;
    uint32_t m_data1;
    uint32_t m_data2;

    BioString(const char *str);
    BioString(int32_t value);
    ~BioString();
    BioString operator+(const BioString &rhs) const;
};

template <typename T>
class BioArray {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    T *m_pData;

    void SetSize(int32_t count);

    T &operator[](int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pAssertSystem->m_pLogger->Report(0x72b, g_szArrayFile, 0);
        }
        return m_pData[index];
    }
};

struct ItemData {
    uint8_t m_pad00[0x20];
    uint32_t m_nTextId;
};

struct SubControl {
    void SetValue(uint32_t value);
};

class PanelDialog;

typedef void (*EventCallback)();

extern void OnEvent1D();
extern void OnEvent1E();
extern void OnEvent2A();
extern void OnEvent05();
extern void OnEvent29A();
extern void OnEvent29B();

struct ControlBase {
    uint8_t m_pad00[0x38];
    uint32_t m_nFlags;
    uint8_t m_pad3C[0x10];
    ItemData *m_pUserData;

    void RegisterHandler(int32_t eventId, PanelDialog *target, EventCallback cb);

    void SetAlignmentBoth() {
        m_nFlags = (m_nFlags & ~0x3cu) | 0x28u;
    }

    void SetAlignmentOne() {
        m_nFlags = (m_nFlags & ~0x0cu) | 0x08u;
    }

    void SetUserData(ItemData *data) {
        m_pUserData = data;
    }
};

struct ButtonControl : public ControlBase {
    uint8_t m_pad50[0x28c - 0x50];
    SubControl m_subControl;
    uint8_t m_padEnd[0x2c4 - 0x28d];
};

struct LabelControl : public ControlBase {
    uint8_t m_pad50[0x1f0 - 0x50];
};

class PanelDialog {
public:
    uint8_t m_pad00[0x2c4];
    BioArray<ButtonControl> m_buttons;
    BioArray<LabelControl> m_labels;
    BioArray<ItemData *> m_items;

    void BindControl(ControlBase *ctrl, const BioString &name, int32_t flag);
    void FinalizeLayout();
    void sub_0054cb30();
};

void PanelDialog::sub_0054cb30() {
    BioString prefix1(g_szPrefix1);
    BioString prefix2(g_szPrefix2);

    int32_t count = m_items.m_nCount;
    m_buttons.SetSize(count);
    m_labels.SetSize(count);

    for (int32_t i = 0; i < count; ++i) {
        ItemData *item = m_items[i];
        BioString btnName = prefix1 + BioString(i + 1);
        BioString lblName = prefix2 + BioString(i + 1);

        BindControl(&m_buttons[i], btnName, 1);
        BindControl(&m_labels[i], lblName, 1);

        m_buttons[i].RegisterHandler(0x1d, this, OnEvent1D);
        m_buttons[i].RegisterHandler(0x1e, this, OnEvent1E);
        m_buttons[i].RegisterHandler(0x2a, this, OnEvent2A);
        m_buttons[i].RegisterHandler(0x5, this, OnEvent05);
        m_buttons[i].RegisterHandler(0x29, this, OnEvent29A);

        m_buttons[i].SetAlignmentBoth();
        m_buttons[i].m_subControl.SetValue(item->m_nTextId);
        m_buttons[i].SetUserData(item);

        m_labels[i].SetAlignmentOne();
        m_labels[i].RegisterHandler(0x29, this, OnEvent29B);
    }

    FinalizeLayout();
}
