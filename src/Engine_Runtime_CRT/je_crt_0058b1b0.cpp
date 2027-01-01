// Function: je_crt_0058b1b0
// Address:  0x0058b1b0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:51.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b1b0
/*
 * Notes:
 * SetTexture updates the icon widget embedded at offset +0x794 on this larger panel. The method takes a 12-byte GUI string by value, converts it into a 16-byte resource reference, and calls SetTextureResRef with flag 0. The by-value string is destroyed by the callee, producing ret 0xc and an EH frame. The resource reference is four dwords so no security cookie is emitted. Modders swapping this texture must keep the +0x794 offset, which is specific to this panel layout and differs from the otherwise identical setters at +0x260 and +0x298.
 */

struct GuiString {
    char* data;
    unsigned int length;
    unsigned int capacity;
    ~GuiString();
};
struct ResRef16 {
    unsigned int w0, w1, w2, w3;
    ResRef16(const GuiString& str);
};
struct GuiIconWidget {
    char pad[0xc4];
    void SetTextureResRef(const ResRef16& resRef, int flag);
};
struct Obj0058b1b0 {
    char m_pad[0x794];
    GuiIconWidget m_icon;
    void SetTexture(GuiString name);
};
void Obj0058b1b0::SetTexture(GuiString name) {
    ResRef16 res(name);
    m_icon.SetTextureResRef(res, 0);
}
