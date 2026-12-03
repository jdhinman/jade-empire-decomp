// Function: je_crt_0055d780
// Address:  0x0055d780 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:24.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d780
/*
 * Notes:
 * Purpose: C++ __thiscall constructor for a derived UI class (inheriting from base class initialized by je_ui_0051d640). It constructs the base subobject, installs the derived vftable at +0x00, sets default viewport/panel dimensions to 640x480, zeroes derived state fields, and allocates a zero-initialized 436-byte (0x1b4) working buffer.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vftable pointer (4B), set after base constructor returns.
 * - +0x10 (uint16_t): width, initialized to 640 (0x280).
 * - +0x12 (uint16_t): height, initialized to 480 (0x1e0).
 * - +0x50, +0x54, +0x58, +0x60, +0x64, +0x68, +0x6c, +0x70, +0x74, +0x78, +0x7c, +0x80, +0x84, +0x88 (uint32_t): zero-initialized in the specific body order emitted by the compiler; note that +0x5c is deliberately left untouched.
 * - +0x8c (uint32_t*): heap buffer of 0x1b4 bytes (0x6d dwords) allocated via operator new (je_crt_006b27aa) and cleared with memset.
 * - +0x90, +0x98 (uint32_t): zero-initialized after the buffer allocation and memset.
 * - +0x94 (4B subobject): default-constructed inline to 0 prior to the constructor body.
 * 
 * ABI, Codegen & Edge Cases:
 * - Uses standard MSVC __thiscall constructor ABI (this in ECX, returned in EAX). Under /EHsc, a standard fs:0x0 SEH frame unwinds CBaseUI::~CBaseUI() if operator new(0x1b4) throws; if allocation fails, no buffer leak occurs because +0x8c is only assigned after operator new returns.
 * - Under /Oi, memset(m_buffer, 0, 0x1b4) lowers to rep stosd with ecx=0x6d. Modders altering the default 640x480 resolution at +0x10/+0x12 or the 436-byte buffer layout at +0x8c must ensure corresponding updates in the destructor and all consumers of this UI class.
 */

#include "je_common.h"
#include <string.h>

struct CBaseUI {
    virtual ~CBaseUI();
    CBaseUI();
    uint8_t m_pad04[0x0c];
    uint16_t m_width;
    uint16_t m_height;
    uint8_t m_pad14[0x3c];
};

struct CSubObj94 {
    uint32_t m_val;
    CSubObj94() : m_val(0) {}
};

struct sub_0055d780 : public CBaseUI {
    uint32_t m_field50;
    uint32_t m_field54;
    uint32_t m_field58;
    uint32_t m_field5c;
    uint32_t m_field60;
    uint32_t m_field64;
    uint32_t m_field68;
    uint32_t m_field6c;
    uint32_t m_field70;
    uint32_t m_field74;
    uint32_t m_field78;
    uint32_t m_field7c;
    uint32_t m_field80;
    uint32_t m_field84;
    uint32_t m_field88;
    uint32_t* m_buffer;
    uint32_t m_field90;
    CSubObj94 m_field94;
    uint32_t m_field98;

    sub_0055d780();
    virtual ~sub_0055d780();
};

sub_0055d780::sub_0055d780()
    : CBaseUI()
{
    m_width = 640;
    m_height = 480;
    m_field50 = 0;
    m_field54 = 0;
    m_field64 = 0;
    m_field78 = 0;
    m_field68 = 0;
    m_field58 = 0;
    m_field60 = 0;
    m_field6c = 0;
    m_field80 = 0;
    m_field84 = 0;
    m_field70 = 0;
    m_field74 = 0;
    m_field7c = 0;
    m_field88 = 0;
    m_buffer = new uint32_t[0x6d];
    memset(m_buffer, 0, 0x1b4);
    m_field90 = 0;
    m_field98 = 0;
}
