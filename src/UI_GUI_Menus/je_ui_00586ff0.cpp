// Function: je_ui_00586ff0
// Address:  0x00586ff0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:45.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586ff0
/*
 * Notes:
 * UI panel method that refreshes a text field from a numeric member. this is a large panel: the text field lives at +0x0e30 and the source integer at +0x3134. The method constructs a 12-byte temporary string from that integer using 0x00653650, passes the temporary by const reference to the field setter 0x00529280, then destroys the temporary with 0x005a1a50. /EHsc emits a frame because the temporary has a destructor; state 0 covers SetText so a throw still frees the string. Caller 0x00587fe0 is the surrounding panel update. Modders changing the displayed number should write +0x3134 and call this refresh, or call the field setter with an equivalent temporary. The conversion is integer-to-string; it does not format with extra labels. The field object at +0x0e30 is embedded, not a pointer, so a null-field check is unnecessary.
 */

class TempStr_00586ff0 {
public:
    unsigned int m_data[3];
    TempStr_00586ff0(int v);
    ~TempStr_00586ff0();
};
class Field_00586ff0 {
public:
    void SetText(const TempStr_00586ff0& s);
};
class Cls_00586ff0 {
public:
    unsigned char pad0[0xe30];
    Field_00586ff0 m_field;
    unsigned char pad1[0x3134 - 0xe30 - 1];
    int m_nValue;
    void Refresh();
};
void Cls_00586ff0::Refresh() {
    m_field.SetText(TempStr_00586ff0(m_nValue));
}
