// Function: je_crt_00523870
// Address:  0x00523870 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:10:28.309Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523870
/*
 * Notes:
 * Destructor for a GUI dialog panel class inheriting from a 0xb0-byte base GUI panel. On entry, it installs the class vtable and sets SEH unwind state 5. It checks the owned polymorphic child pointer at offset +0x524 and, if non-null, invokes its virtual scalar deleting destructor (vtable slot 0 with flag 1) before nulling the pointer. Next, it calls an internal Cleanup() member function to tear down panel bindings or UI references. The compiler-generated destructor epilogue then unwinds five data members in reverse declaration order: two inlined dynamic array buffers whose data pointers reside at +0x504 (SEH state 4) and +0x4f8 (SEH state 3), followed by three embedded subobject destructors at offsets +0x238 (SEH state 2), +0x174 (SEH state 1), and +0xb0 (SEH state 0). Finally, it transitions to SEH state -1 and calls the base CGuiBase destructor before restoring the FS:[0] exception chain.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CBaseChild {
public:
    virtual ~CBaseChild();
};

class CGuiBase {
public:
    virtual ~CGuiBase();
    uint8_t m_pad04[0xac];
};

class CGuiSubObjA {
public:
    ~CGuiSubObjA();
    uint8_t m_pad00[0xc4];
};

class CGuiSubObjB {
public:
    ~CGuiSubObjB();
    uint8_t m_pad00[0x2b8];
};

class CSimpleArray {
public:
    int32_t m_nNum;
    int32_t m_nAlloc;
    void* m_pData;

    ~CSimpleArray() {
        if (m_pData) {
            delete[] (char*)m_pData;
        }
    }
};

class CGuiDialogPanel : public CGuiBase {
public:
    CGuiSubObjA m_subB0;
    CGuiSubObjA m_sub174;
    CGuiSubObjB m_sub238;
    CSimpleArray m_arr4F0;
    CSimpleArray m_arr4FC;
    uint8_t m_pad508[0x1c];
    CBaseChild* m_pChild524;

    virtual ~CGuiDialogPanel();
    void Cleanup();
};

CGuiDialogPanel::~CGuiDialogPanel() {
    if (m_pChild524) {
        delete m_pChild524;
        m_pChild524 = 0;
    }
    Cleanup();
}
