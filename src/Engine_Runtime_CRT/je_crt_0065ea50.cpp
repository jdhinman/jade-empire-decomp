// Function: je_crt_0065ea50
// Address:  0x0065ea50 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:32:50.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065ea50
/*
 * Notes:
 * Subsystem & Role:
 * Aurora resource management subsystem constructor for a derived resource object (`CResGff::CResGff`, inheriting from `CResBase`). Initializes the base resource descriptor and clears all derived header, table pointer, and size/count fields to zero before the resource is loaded or populated.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`__thiscall` in `ecx`): pointer to the 0x70-byte `CResGff` object.
 * - Base `CResBase` layout:
 *   - `+0x00`: vtable pointer (set to `CResBase` vtable during inlined base construction, then updated to `CResGff` vtable at the end of the constructor).
 *   - `+0x04`: `m_nField04` (cleared to 0).
 *   - `+0x08`: `m_nField08` (cleared to 0 prior to `CResRef::operator=`).
 *   - `+0x0C..+0x1B`: 16-byte `CResRef m_resRef` member default-constructed and assigned `""`.
 * - Derived `CResGff` layout:
 *   - `+0x20..+0x6C`: 20 32-bit fields (table pointers, counts, buffer pointers, and flags) all zero-initialized in the exact member initialization order (`+0x24, +0x38, +0x44, +0x28, +0x3C, +0x48, +0x2C, +0x40, +0x4C, +0x30, +0x50..+0x60, +0x34, +0x64..+0x6C, +0x20`).
 * 
 * Algorithm & Codegen Details:
 * - The base constructor `CResBase::CResBase()` is inlined, installing the base vtable before constructing `m_resRef` and calling `CResRef::operator=(const char*)` with an empty string literal. Because `operator=` returns a 16-byte `CResRef` by value, MSVC allocates a 0x10-byte hidden sret stack slot (`sub esp, 0x10`).
 * - MSVC keeps zero in `edi` (`xor edi, edi`) across all 22 field stores and defers the derived vtable store (`mov [esi], vftable`) until right before returning `this` in `eax`.
 */

class CResRef {
public:
    char m_szResRef[16];

    CResRef();
    CResRef operator=(const char* pszRef);
};

class CResBase {
public:
    int m_nField04;
    int m_nField08;
    CResRef m_resRef;
    int m_nField1C;

    CResBase() {
        m_nField08 = 0;
        m_resRef = "";
        m_nField04 = 0;
    }

    virtual ~CResBase();
};

class CResGff : public CResBase {
public:
    int m_nField20;
    int m_nField24;
    int m_nField28;
    int m_nField2C;
    int m_nField30;
    int m_nField34;
    int m_nField38;
    int m_nField3C;
    int m_nField40;
    int m_nField44;
    int m_nField48;
    int m_nField4C;
    int m_nField50;
    int m_nField54;
    int m_nField58;
    int m_nField5C;
    int m_nField60;
    int m_nField64;
    int m_nField68;
    int m_nField6C;

    CResGff();
    virtual ~CResGff();
};

CResGff::CResGff() {
    m_nField24 = 0;
    m_nField38 = 0;
    m_nField44 = 0;
    m_nField28 = 0;
    m_nField3C = 0;
    m_nField48 = 0;
    m_nField2C = 0;
    m_nField40 = 0;
    m_nField4C = 0;
    m_nField30 = 0;
    m_nField50 = 0;
    m_nField54 = 0;
    m_nField58 = 0;
    m_nField5C = 0;
    m_nField60 = 0;
    m_nField34 = 0;
    m_nField64 = 0;
    m_nField68 = 0;
    m_nField6C = 0;
    m_nField20 = 0;
}
