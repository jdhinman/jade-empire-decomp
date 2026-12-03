// Function: je_crt_0053d950
// Address:  0x0053d950 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:19:25.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053d950
/*
 * Notes:
 * Per-frame update handler on a GUI subpanel that manages both an optional control at offset +0xd4 and input-gated base panel updates. First, if m_pControlD4 is non-null and its virtual count method (vtable +0x34) returns 1 or less, it calls GetLabel() returning a 12-byte CExoString temporary via hidden sret stack space (SEH state 0), invokes its formatting helper with parameters (1.0f, 0x61, 0, 0.5f, 0), passes the result to m_pControlD4 virtual method +0x18, and destroys the temporary string. Next, it queries the input device at this+0x28 via vtable slot 0 for key codes 6 and 0x46; only when neither key is currently pressed does it forward the frame parameter to OnUpdateBase. Modders can hook this update routine to customize the panel label formatting parameters or remap the input keys that suppress base panel updates.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    ~CExoString();
    void* Format(float f1, int32_t n2, int32_t n3, float f4, int32_t n5);
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void SetFormatted(void* pFormatted);
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual int32_t GetCount();
};

class CKeyBinding {
public:
    int32_t IsPressed();
};

class CInputDevice {
public:
    virtual CKeyBinding* GetKey(int32_t nKeyCode);
};

class CGuiSubPanel {
public:
    uint8_t m_pad00[0x28];
    CInputDevice* m_pInput28;
    uint8_t m_pad2C[0xa8];
    CGuiControl* m_pControlD4;

    CExoString GetLabel();
    void OnUpdateBase(int32_t nParam);
    void Update(int32_t nParam);
};

void CGuiSubPanel::Update(int32_t nParam) {
    if (m_pControlD4 != 0 && m_pControlD4->GetCount() <= 1) {
        m_pControlD4->SetFormatted(GetLabel().Format(1.0f, 0x61, 0, 0.5f, 0));
    }
    if (!m_pInput28->GetKey(6)->IsPressed() && !m_pInput28->GetKey(0x46)->IsPressed()) {
        OnUpdateBase(nParam);
    }
}
