// Function: je_game_00591b80
// Address:  0x00591b80 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:44:45.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591b80
/*
 * Notes:
 * CPanelJournal::~CPanelJournal (__thiscall, this in ECX, 0 stack args) is the virtual destructor of a CGuiPanel-derived UI panel class (vtable 0x00701f50, base CGuiPanel destructor 0x0051e490 at +0x00, size 0xd4).
 * 
 * Destructor body and side effects:
 * 1. Restores the class vtable pointer to 0x00701f50 and enters SEH unwind state 13 (0xd).
 * 2. Deletes the owned CSubPanelController* at this+0x2ad0 via its scalar deleting destructor (vtable +0x00, arg 1) if non-null, and zeroes this+0x2ad0.
 * 3. Calls an inline method on m_labelPrimary (at this+0xd00) that sets bit 0 of m_nFlags (this+0x1214 = +0xd00+0x514).
 * 
 * Member destruction order (SEH states 12 down to 0, then base -1):
 * - +0x2ae4, +0x2ad8: two CExoString members (~CExoString 0x005a1a50)
 * - +0x2acc: 4-byte owned buffer wrapper whose inline destructor calls operator delete (0x006b2306) if non-null
 * - +0x1b78: CGuiTabSlot[3] array (elem size 0x514, __ehvec_dtor 0x006b2816 with dtor 0x00525960)
 * - +0x162c, +0x0d00: CGuiLabel (size 0x54c, dtor 0x00523870)
 * - +0x143c, +0x124c, +0x0b10, +0x0920: CGuiButton (size 0x1f0, dtor 0x00513df0)
 * - +0x065c, +0x0398, +0x00d4: CGuiListBox (size 0x2c4, dtor 0x00517f60)
 * - +0x0000: CGuiPanel base dtor (0x0051e490).
 * 
 * Codegen: Calling m_labelPrimary.EnableAutoDestroy() as an inline member method causes MSVC 7.1 to CSE &m_labelPrimary into edi (matching push/pop edi and all 77 instructions).
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemPoolId;

    ~CExoString();
};

class CGuiPanel
{
public:
    unsigned char m_pad04[0xd0];

    virtual ~CGuiPanel();
};

class CGuiListBox
{
public:
    unsigned char m_pad00[0x2c4];

    ~CGuiListBox();
};

class CGuiButton
{
public:
    unsigned char m_pad00[0x1f0];

    ~CGuiButton();
};

class CGuiLabel
{
public:
    unsigned char m_pad00[0x514];
    unsigned int m_nFlags;
    unsigned char m_pad518[0x34];

    inline void EnableAutoDestroy()
    {
        m_nFlags |= 1;
    }

    ~CGuiLabel();
};

class CGuiTabSlot
{
public:
    unsigned char m_pad00[0x514];

    ~CGuiTabSlot();
};

class COwnedBuffer
{
public:
    void* m_pData;

    inline ~COwnedBuffer()
    {
        if (m_pData)
        {
            operator delete(m_pData);
        }
    }
};

class CSubPanelController
{
public:
    virtual ~CSubPanelController();
};

class CPanelJournal : public CGuiPanel
{
public:
    CGuiListBox m_list0;
    CGuiListBox m_list1;
    CGuiListBox m_list2;
    CGuiButton m_btn0;
    CGuiButton m_btn1;
    CGuiLabel m_labelPrimary;
    CGuiButton m_btn2;
    CGuiButton m_btn3;
    CGuiLabel m_labelSecondary;
    CGuiTabSlot m_aTabSlots[3];
    unsigned char m_pad2ab4[0x2acc - 0x2ab4];
    COwnedBuffer m_buffer;
    CSubPanelController* m_pSubController;
    unsigned char m_pad2ad4[4];
    CExoString m_sTitle;
    CExoString m_sSubtitle;

    virtual ~CPanelJournal();
};

CPanelJournal::~CPanelJournal()
{
    if (m_pSubController)
    {
        delete m_pSubController;
    }
    m_pSubController = 0;

    m_labelPrimary.EnableAutoDestroy();
}
