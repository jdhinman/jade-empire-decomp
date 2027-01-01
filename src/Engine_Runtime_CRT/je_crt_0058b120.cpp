// Function: je_crt_0058b120
// Address:  0x0058b120 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:38:53.355Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b120
/*
 * Notes:
 * Panel58b120::SetName copies a caller-supplied GUI label into the embedded string at offset 0x66c, then sets the dirty/applied flag at 0x894 to 1. If the integer flag argument is nonzero, it immediately rebuilds or reapplies the panel text through ApplyName. The string is passed by value, so this function owns destruction of that temporary after the assignment. Modders changing label flow should preserve the 0x66c string layout, the 0x894 flag, and the optional ApplyName call; skipping ApplyName leaves the stored string updated while the visible control stays stale. A zero flag still writes the member string and the dirty flag, which later refresh paths can observe.
 */

class BioStr {
public:
    char* m_s;
    unsigned m_n;
    unsigned m_tag;
    BioStr& operator=(const BioStr& o);
    ~BioStr();
};
class Panel58b120 {
public:
    char pad[0x66c];
    BioStr m_sName;
    char pad2[0x894 - 0x66c - 12];
    int m_bFlag;
    void ApplyName();
    void SetName(BioStr s, int nFlag);
};
void Panel58b120::SetName(BioStr s, int nFlag) {
    m_sName = s;
    m_bFlag = 1;
    if (nFlag != 0) {
        ApplyName();
    }
}
