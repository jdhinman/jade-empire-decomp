// Function: je_crt_00458250
// Address:  0x00458250 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:19.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458250
/*
 * Notes:
 * This destructor releases an animation controller. It first checks the owned node pointer at +0x48 and, if present, deletes it through virtual destructor slot 1 because slot 0 is occupied by another virtual method. The pointer is then cleared. Next the destructor destroys the member at +0x34 and finally the 0x34-byte base. EH states step from 1 to 0 to -1 across those three phases. Modders replacing the node type must keep the virtual destructor in slot 1 and the +0x48 pointer, otherwise this path will call the wrong virtual method or leak the node.
 */

class CAnimNodeBase {
public:
    virtual void VFunc0();
    virtual ~CAnimNodeBase();
};
class CAnimMember34 {
public:
    ~CAnimMember34();
    unsigned char m_data[0x14];
};
class CAnimCtrlBase {
public:
    ~CAnimCtrlBase();
    unsigned char m_pad[0x34];
};
class CAnimCtrl8250 : public CAnimCtrlBase {
public:
    CAnimMember34 m_member;
    CAnimNodeBase* m_pNode;
    ~CAnimCtrl8250();
};
CAnimCtrl8250::~CAnimCtrl8250() {
    delete m_pNode;
    m_pNode = 0;
}
