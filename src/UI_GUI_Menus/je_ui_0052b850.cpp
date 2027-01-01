// Function: je_ui_0052b850
// Address:  0x0052b850 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:10:00.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052b850
/*
 * Notes:
 * This derived GUI panel constructor first runs the base constructor with the caller argument, then checks the metrics pointer at +0x28. If that pointer is null, it loads the global application object, takes the metrics pointer at +0xb4, stores it at +0x28, clears the integers at +0x08 and +0x04, reloads the metrics pointer, copies the signed shorts at +0x10 and +0x12 into +0x0c and +0x10, and calls Init. The function is thiscall with one stack argument, ret 4, and returns this in EAX. A virtual destructor on the base keeps the SEH frame; EH state is 0 after the base constructor. The reload of +0x28 after the clears is required to match the original schedule. Callers use this constructor when creating a panel that inherits default GUI metrics from the application. Width and height are signed 16-bit fields, so the copies use movsx into 32-bit members.
 */

struct CGuiMetrics52b850 {
    unsigned char m_pad[0x10];
    short m_nW;
    short m_nH;
};
struct CGuiApp52b850 {
    unsigned char m_pad[0xb4];
    CGuiMetrics52b850* m_pMetrics;
};
extern CGuiApp52b850* g_pApp52b850;
class CGuiBase52b850 {
public:
    CGuiBase52b850(void* p);
    virtual ~CGuiBase52b850();
    int m_n04;
    int m_n08;
    int m_n0c;
    int m_n10;
    unsigned char m_pad14[0x28 - 0x14];
    CGuiMetrics52b850* m_pMetrics;
};
class CGuiPanel52b850 : public CGuiBase52b850 {
public:
    void Init();
    CGuiPanel52b850(void* p);
};
CGuiPanel52b850::CGuiPanel52b850(void* p) : CGuiBase52b850(p) {
    if (m_pMetrics == 0) {
        *(CGuiMetrics52b850* volatile*)&m_pMetrics = g_pApp52b850->m_pMetrics;
        m_n08 = 0;
        m_n04 = 0;
        m_n0c = m_pMetrics->m_nW;
        m_n10 = m_pMetrics->m_nH;
        Init();
    }
}
