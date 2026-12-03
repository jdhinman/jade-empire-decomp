// Function: je_ui_0051d640
// Address:  0x0051d640 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:00.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d640
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall constructor (VA 0x0051D640, 147 bytes, 0 stack args, returns `this` in `eax`) for a polymorphic GUI menu object of at least 0x50 bytes. Layout: `+0x00` vtable pointer; `+0x04` and `+0x0C` uninitialized 32-bit slots (deferred or unused here); `+0x08` 32-bit field; `+0x10` and `+0x12` 16-bit fields; `+0x14` and `+0x15` 8-bit flags (with 2-byte alignment padding at `+0x16`); `+0x18` string subobject constructed via `je_crt_00653480` and populated via `je_crt_00653700` with a default C-string address; `+0x20` uninitialized 32-bit slot; `+0x24`, `+0x28`, `+0x2C` 32-bit fields; `+0x30..+0x38` and `+0x3C..+0x44` two 12-byte dynamic array subobjects (pointer, count, capacity) whose default constructors inline to six zero-stores and whose non-trivial destructors drive `/EHsc` unwind tracking; `+0x48` 32-bit field and `+0x4C` 8-bit flag. ABI and codegen: MSVC .NET 2003 (`/O2 /EHsc`) establishes an `fs:0x0` SEH frame with initial state `-1`, writes the vtable, constructs `+0x18`, updates EH state to `0` (`DWORD` store clearing `-1`), inlines both array constructors (merging state `1` into the `BYTE` store `2` after hoisting `push <addr>` and `mov ecx, edi` ahead of the eight POD zero-stores), invokes `je_crt_00653700`, hoists `mov ecx, esi` before zeroing `+0x48`/`+0x4C`, and finishes with `je_ui_0051bd50`. Edge cases: if `je_crt_00653700` or `je_ui_0051bd50` throws, SEH state `2` guarantees destruction of `+0x3C`, `+0x30`, and `+0x18` in reverse declaration order; `+0x04`, `+0x0C`, and `+0x20` are left untouched prior to `je_ui_0051bd50`.
 */

#include "je_common.h"

struct MenuString {
    char *data;
    uint32_t length;
    MenuString();
    ~MenuString();
    void Assign(const char *str);
};

struct MenuArray {
    void *elements;
    int32_t count;
    int32_t capacity;
    MenuArray() : elements(0), count(0), capacity(0) {}
    ~MenuArray();
};

extern const char g_szDefaultName[];

struct sub_0051d640 {
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint16_t m_wField10;
    uint16_t m_wField12;
    uint8_t m_bField14;
    uint8_t m_bField15;
    uint16_t m_wPad16;
    MenuString m_sName;
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2C;
    MenuArray m_aList30;
    MenuArray m_aList3C;
    uint32_t m_nField48;
    uint8_t m_bField4C;

    virtual void vfn_00();
    void InitMenu();
    sub_0051d640();
};

sub_0051d640::sub_0051d640() {
    m_wField10 = 0;
    m_wField12 = 0;
    m_bField14 = 0;
    m_nField08 = 0;
    m_bField15 = 0;
    m_nField28 = 0;
    m_nField2C = 0;
    m_nField24 = 0;
    m_sName.Assign(g_szDefaultName);
    m_nField48 = 0;
    m_bField4C = 0;
    InitMenu();
}
