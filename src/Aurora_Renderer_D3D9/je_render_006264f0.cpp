// Function: je_render_006264f0
// Address:  0x006264f0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:54:04.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006264f0
/*
 * Notes:
 * logic_error constructor used by Jade Empire STL instantiations in Aurora_Renderer_D3D9.cpp, including length_error throws from list::_Incsize. this is ECX; the source std::string is the single stack argument (ret 4). Object layout is MSVC 7.1: exception vtable at +0, message pointer and free flag in the next 8 bytes, then a 28-byte basic_string at +0x0c with allocator pad, 16-byte SSO union, size at +0x14 and capacity at +0x18. Construction installs the SEH frame, calls the exception base constructor, writes the logic_error vtable, SSO-initializes the string, then Assign(src, 0, npos). If Assign throws, the string destructor runs during unwind. Modders hooking STL length failures should treat this as the library logic_error constructor rather than a game-specific type; the stored message is an independent copy of the caller string.
 */

class CBasicString {
public:
    unsigned int m_nAllocPad;
    union {
        char m_aBuf[16];
        char* m_pPtr;
    } m_storage;
    unsigned int m_nSize;
    unsigned int m_nCapacity;
    char* Ptr() {
        return (m_nCapacity < 16) ? m_storage.m_aBuf : m_storage.m_pPtr;
    }
    void Eos(unsigned int n) {
        m_nSize = n;
        Ptr()[n] = 0;
    }
    void Tidy() {
        m_nCapacity = 15;
        Eos(0);
    }
    CBasicString(const CBasicString& s) {
        Tidy();
        Assign(s, 0, 0xffffffff);
    }
    CBasicString& Assign(const CBasicString& right, unsigned int nOffset, unsigned int nCount);
    ~CBasicString();
};
class exception_006264f0 {
public:
    exception_006264f0();
    virtual ~exception_006264f0();
    const char* m_pWhat;
    int m_nDoFree;
};
class logic_error_006264f0 : public exception_006264f0 {
public:
    CBasicString m_str;
    logic_error_006264f0(const CBasicString& s);
    virtual ~logic_error_006264f0();
};
logic_error_006264f0::logic_error_006264f0(const CBasicString& s) : m_str(s) {}
