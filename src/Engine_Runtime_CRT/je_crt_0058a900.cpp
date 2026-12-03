// Function: je_crt_0058a900
// Address:  0x0058a900 (1070 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:19:52.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a900
/*
 * Notes:
 * GUI panel/dialog class constructor (VA 0x0058A900, 1070 bytes, __thiscall taking 1 stack arg, ret 0x4, returning `this` in EAX, MSVC .NET 2003 /O2 /EHsc with SEH frame fs:0 and 0x14-byte local frame).
 * 
 * Class Layout & Offsets:
 * - +0x0000 (size 0xD4): Polymorphic base class `GuiPanelBase` (vtable overwritten at +0x00 after base ctor; owner interface pointer at +0x28).
 * - +0x00D4 (size 0x1F0): Single GUI control member (`m_ctrlD4`, EH state 1).
 * - +0x02C4 (size 0x54C): Primary panel/list control (`m_ctrl2C4`, EH state 2), holding a flag byte at member offset +0x516 (object offset +0x7DA) whose bit 1 (0x02) is cleared via an inline setter.
 * - +0x0810 (4 x 0x1F0 = 0x7C0): First array of four 0x1F0-byte GUI controls (`m_arr810[4]`, EH state 3, constructed via `eh vector constructor iterator`).
 * - +0x0FD0 (4 x 0x1F0 = 0x7C0): Second array of four 0x1F0-byte GUI controls (`m_arrFD0[4]`, EH state 4, constructed via `eh vector constructor iterator`).
 * - +0x1790 (size 0x2C4): Interactive list/scroll control (`m_ctrl1790`, EH state 5) receiving event callbacks for event IDs 0x05, 0x29, and 0x1D.
 * - +0x1A54 (size 0x04): 4-byte helper subobject (`m_sub1A54`, EH state 6).
 * - +0x1A58 (size 0x0C): Inline-constructed array list (`m_list1A58` with data/count/capacity zeroed at +0x1A58/+0x1A5C/+0x1A60, non-trivial dtor advancing EH state directly from 5 to 7).
 * - +0x1A64, +0x1A68: Two 32-bit fields zero-initialized in the body (`+0x1A68` then `+0x1A64`).
 * - +0x1A6C: 32-bit animation-active flag set to 1 if the preview model exists and has >0 animations, else 0.
 * 
 * Behavior, ABI & Codegen Notes:
 * After constructing all subobjects, the constructor loads the GUI resource via an implicit 16-byte `GuiResRef` temporary (reusing the `[esp+0x14]` stack slot) and registers all 11 controls via implicit 12-byte `GuiString` temporaries (EH states 0x08..0x12). Using a 12-byte string struct avoids MSVC 7.1's 8-byte stack alignment (`and esp, -8`) while overlapping the 16-byte `GuiResRef` slot. An inline `ClearFlag()` method on `m_ctrl2C4` preserves `[edi+0x516]` addressing and exact `edi`/`ebp` register assignment. After calling three panel setup methods and focusing `m_ctrl2C4`, it queries `[this+0x28]->vfn_00()->m_pModel` (+0x6C); if non-null, it calls `pModel->vfn_7c(0)` and checks `pModel->m_anim` (+0x80) count > 0 before setting `+0x1A6C = 1` and invoking `Play(0, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f)`. Structuring the fallback as a single `m_nField1A6C = 0` tail prevents MSVC 7.1 from constant-hoisting zero into `ebx`, matching all 292 instructions verbatim. Finally it notifies the global GUI singleton. Edge cases: null model pointer or non-positive animation count safely skip playback and clear `+0x1A6C`.
 */

#include "je_common.h"

class GuiResRef {
public:
    char m_resRef[16];
    GuiResRef(const char* name);
};

class GuiString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;
    GuiString(const char* str);
    ~GuiString();
};

class AnimPlayer {
public:
    int32_t GetCount() ;
    void Play(int32_t a, float b, float c, float d, float e, float f) ;
};

class SceneModel {
public:
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c(int32_t arg) ;

    uint8_t m_pad04[0x7c];
    AnimPlayer m_anim;
};

struct SceneHolder {
    uint8_t m_pad00[0x6c];
    SceneModel* m_pModel;
};

class PanelOwner {
public:
    virtual SceneHolder* GetHolder() ;
};

class GlobalGuiSystem {
public:
    void Notify() ;
};

extern GlobalGuiSystem g_GuiSystem;

extern void Callback1();
extern void Callback2();
extern void Callback3();
extern void Callback4();
extern void Callback5();
extern void Callback6();

class GuiControl1F0 {
public:
    uint8_t m_data[0x1f0];
    GuiControl1F0();
    ~GuiControl1F0();
};

class GuiControl54C {
public:
    uint8_t m_pad000[0x516];
    uint8_t m_nFlags516;
    uint8_t m_pad517[0x35];
    GuiControl54C();
    ~GuiControl54C();
    void ClearFlag() { m_nFlags516 &= ~0x02; }
};

class GuiListControl {
public:
    uint8_t m_data[0x2c4];
    GuiListControl();
    ~GuiListControl();
    void RegisterEvent(int32_t eventId, void* target, void (*cb)());
};

class GuiSubObject4 {
public:
    uint32_t m_nData;
    GuiSubObject4();
    ~GuiSubObject4();
};

class SimpleArrayList {
public:
    void* m_pElement;
    int32_t m_nNum;
    int32_t m_nAllocatedSize;
    SimpleArrayList() : m_pElement(0), m_nNum(0), m_nAllocatedSize(0) {}
    ~SimpleArrayList();
};

class GuiPanelBase {
public:
    virtual void vfn_00();
    GuiPanelBase(void* arg);
    ~GuiPanelBase();

    void LoadPanel(const GuiResRef& resRef);
    void RegisterControl(void* ctrl, const GuiString& name, int32_t flag);
    void RegisterEvent(int32_t eventId, void* target, void (*cb)());
    void MethodA();
    void MethodB();
    void MethodC();
    void SetFocusedControl(void* ctrl, int32_t flag) ;

    uint8_t m_pad04[0x24];
    PanelOwner* m_pOwner;
    uint8_t m_pad2c[0xa8];
};

class sub_0058a900 : public GuiPanelBase {
public:
    GuiControl1F0 m_ctrlD4;
    GuiControl54C m_ctrl2C4;
    GuiControl1F0 m_arr810[4];
    GuiControl1F0 m_arrFD0[4];
    GuiListControl m_ctrl1790;
    GuiSubObject4 m_sub1A54;
    SimpleArrayList m_list1A58;
    uint32_t m_nField1A64;
    uint32_t m_nField1A68;
    int32_t m_nField1A6C;

    virtual void vfn_00();
    sub_0058a900(void* arg);

};

sub_0058a900::sub_0058a900(void* arg)
    : GuiPanelBase(arg)
{
    m_nField1A68 = 0;
    m_nField1A64 = 0;
    LoadPanel("panel_res");
    RegisterControl(&m_ctrlD4, "ctrl_0", 1);
    RegisterControl(&m_ctrl2C4, "ctrl_1", 1);
    RegisterControl(&m_ctrl1790, "ctrl_2", 1);
    RegisterControl(&m_arr810[0], "ctrl_3", 1);
    RegisterControl(&m_arr810[1], "ctrl_4", 1);
    RegisterControl(&m_arr810[2], "ctrl_5", 1);
    RegisterControl(&m_arr810[3], "ctrl_6", 1);
    RegisterControl(&m_arrFD0[0], "ctrl_7", 1);
    RegisterControl(&m_arrFD0[1], "ctrl_8", 1);
    RegisterControl(&m_arrFD0[2], "ctrl_9", 1);
    RegisterControl(&m_arrFD0[3], "ctrl_10", 1);

    m_ctrl1790.RegisterEvent(0x5, this, &Callback1);
    m_ctrl1790.RegisterEvent(0x29, this, &Callback2);
    m_ctrl1790.RegisterEvent(0x1d, this, &Callback3);
    RegisterEvent(0x19, this, &Callback4);
    RegisterEvent(0xd, this, &Callback5);
    RegisterEvent(0x6, this, &Callback6);

    m_ctrl2C4.ClearFlag();
    MethodA();
    MethodB();
    MethodC();
    SetFocusedControl(&m_ctrl2C4, 0);

    SceneModel* pModel = m_pOwner->GetHolder()->m_pModel;
    if (pModel != 0) {
        pModel->vfn_7c(0);
        if (pModel->m_anim.GetCount() > 0) {
            m_nField1A6C = 1;
            pModel->m_anim.Play(0, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
            goto done_anim;
        }
    }
    m_nField1A6C = 0;
done_anim:
    g_GuiSystem.Notify();
}
