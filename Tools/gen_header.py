#!/usr/bin/env python3
r"""
PY32H859xI CMSIS Device Header Generator
Reads: D:\PC100\PY32H859\Doc\PCD100 寄存器列表260519_zgl.xlsx
Writes: D:\PC100\PY32H859\Drivers\CMSIS\Device\PUYA\PY32H859\Include\py32h859xI.h

Usage:
    python gen_header.py [--excel <path>] [--output <path>] [--dry-run]
"""

import sys
import io
import re
import argparse
from collections import OrderedDict
from pathlib import Path

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8')
sys.stderr = io.TextIOWrapper(sys.stderr.buffer, encoding='utf-8')

try:
    import openpyxl
except ImportError:
    print("ERROR: openpyxl not installed. Run: pip install openpyxl", file=sys.stderr)
    sys.exit(1)

EXCEL_PATH  = r"D:\PC100\PY32H859\Doc\PCD100 寄存器列表260519_zgl.xlsx"
HEADER_PATH = r"D:\PC100\PY32H859\Drivers\CMSIS\Device\PUYA\PY32H859\Include\py32h859xI.h"

# Sheets to skip entirely
SKIP_SHEETS = {'存储器映射', 'DBG(待更新)'}

# Name alignment column for #define macros
DEFINE_ALIGN = 55


# ---------------------------------------------------------------------------
# Value parsing helpers
# ---------------------------------------------------------------------------

def parse_hex(val):
    """Parse a cell value (str/int/float) as integer, supports 0x prefix."""
    if val is None:
        return None
    if isinstance(val, float):
        return int(val)
    if isinstance(val, int):
        return val
    s = str(val).strip().replace('_', '')  # handle "0x400F_6000"
    if not s:
        return None
    try:
        return int(s, 16) if s.lower().startswith('0x') else int(s)
    except ValueError:
        return None


def parse_bits(val):
    """
    Parse a Bits cell like "[31:26]", "31:22", "18", or integer 18.
    Returns (high, low, width) or (None, None, None) on failure.
    """
    if val is None:
        return None, None, None
    if isinstance(val, (int, float)):
        p = int(val)
        return p, p, 1
    s = str(val).strip().strip('[]')
    if not s:
        return None, None, None
    if ':' in s:
        try:
            parts = s.split(':')
            h = int(parts[0].strip())
            lo = int(parts[1].strip())
            if h < lo:
                h, lo = lo, h
            return h, lo, h - lo + 1
        except ValueError:
            return None, None, None
    try:
        p = int(s)
        return p, p, 1
    except ValueError:
        return None, None, None


def parse_base_addresses(val, sheet_name):
    """
    Parse BaseAddress cell. Handles many formats:
      - "0x40010000"                  → [(SHEET, addr)]
      - "GPIOA:0x40100000\n..."       → [(GPIOA, addr), ...]
      - "SPI1：0x402F8000\n..."       → Chinese colon, auto-normalized
      - "LPTIM0基地址：0x402E7000\n..." → Chinese text stripped from name
      - "0x400Fb000\n0x400Fc000"      → unnamed multi-instance
      - "0x40380000/0x40490000"       → slash-separated unnamed instances

    Returns list of (instance_name: str, address: int).
    """
    if val is None:
        return []
    # Normalize: Chinese full-width colon → ASCII, strip Windows CR
    s = str(val).strip()
    s = s.replace('：', ':')   # ： → :
    s = s.replace('\r\n', '\n').replace('\r', '\n')
    if not s:
        return []

    # Slash-separated plain addresses: "0x40380000/0x40490000"
    if '/' in s and ':' not in s:
        parts = [p.strip() for p in s.split('/')]
        result = []
        for i, p in enumerate(parts, start=1):
            addr = parse_hex(p.replace('_', ''))
            if addr is not None:
                result.append((sheet_name.upper() + str(i), addr))
        return result

    lines = [l.strip() for l in s.split('\n') if l.strip()]
    result = []
    auto_idx = 1

    for line in lines:
        if ':' in line:
            name_part, _, addr_str = line.partition(':')
            # Strip non-ASCII chars from name (removes Chinese like "基地址")
            name_clean = re.sub(r'[^\x20-\x7E]', '', name_part).strip().upper()
            if not name_clean:
                name_clean = sheet_name.upper() + str(auto_idx)
                auto_idx += 1
            addr = parse_hex(addr_str.strip().replace('_', ''))
            if addr is not None:
                result.append((name_clean, addr))
        else:
            addr = parse_hex(line.replace('_', ''))
            if addr is not None:
                if len(lines) == 1:
                    result.append((sheet_name.upper(), addr))
                else:
                    result.append((sheet_name.upper() + str(auto_idx), addr))
                    auto_idx += 1

    return result


# ---------------------------------------------------------------------------
# Column layout detection
# ---------------------------------------------------------------------------

def detect_columns(header_row):
    """
    Auto-detect column indices from the header row values.
    Handles standard and non-standard (DAO, I3CS, I3CM) layouts.

    Returns dict with keys: base, offset, reg, width, bits, field, access, reset, func
    Missing keys are absent from the dict.
    """
    col = {}
    for i, cell in enumerate(header_row):
        if cell is None:
            continue
        name = str(cell).strip()
        if name == 'BaseAddress' and 'base' not in col:
            col['base'] = i
        elif name == 'OffsetAddress' and 'offset' not in col:
            col['offset'] = i
        elif name == 'RegName' and 'reg' not in col:
            col['reg'] = i
        elif name == 'Width' and 'width' not in col:
            col['width'] = i
        elif name == 'Bits' and 'bits' not in col:
            col['bits'] = i
        elif name == 'FieldName' and 'field' not in col:
            col['field'] = i
        elif name == 'Access' and 'access' not in col:
            col['access'] = i
        elif name == 'ResetValue' and 'reset' not in col:
            col['reset'] = i
        elif name == 'Function' and 'func' not in col:
            col['func'] = i
    return col


def get_cell(row, col_map, key):
    """Safely get a cell value using the column map."""
    idx = col_map.get(key)
    if idx is None or idx >= len(row):
        return None
    return row[idx]


# ---------------------------------------------------------------------------
# Sheet parser
# ---------------------------------------------------------------------------

def parse_sheet(ws, sheet_name):
    """
    Parse one peripheral sheet.

    Returns:
        base_addresses : list[(instance_name: str, address: int)]
        registers      : OrderedDict {reg_name: {'offset': int, 'width': int, 'fields': list}}

    Each field entry: {'name': str, 'high': int, 'low': int, 'fwidth': int, 'access': str, 'func': str}
    """
    base_addresses = []
    registers = OrderedDict()
    col_map = None
    base_parsed = False
    current_reg = None   # track last valid register name (for continuation rows)

    for row in ws.iter_rows(min_row=1, values_only=True):
        # First row: detect column layout
        if col_map is None:
            col_map = detect_columns(row)
            # Require at minimum 'reg' column to proceed
            if 'reg' not in col_map:
                return [], OrderedDict()
            continue

        if not any(cell is not None for cell in row):
            continue

        # Base address (first non-None occurrence)
        if not base_parsed:
            base_val = get_cell(row, col_map, 'base')
            if base_val:
                addrs = parse_base_addresses(base_val, sheet_name)
                if addrs:
                    base_addresses = addrs
                    base_parsed = True

        # Register name: may be empty on continuation rows — use last known name
        reg_val = get_cell(row, col_map, 'reg')
        if reg_val:
            candidate = str(reg_val).strip().upper()
            if candidate and candidate not in ('NONE', 'NAN', '-', 'RESERVED', 'RESERVED.'):
                current_reg = candidate

        if current_reg is None:
            continue  # No register context yet, skip row
        reg_name = current_reg

        # Offset (only meaningful on the first row of a register)
        offset = parse_hex(get_cell(row, col_map, 'offset'))

        # Width (bits) — default 32
        width_raw = get_cell(row, col_map, 'width')
        width = int(width_raw) if isinstance(width_raw, (int, float)) and width_raw else 32

        # Bits
        high, low, fwidth = parse_bits(get_cell(row, col_map, 'bits'))

        # Field name
        field_raw = get_cell(row, col_map, 'field')
        field_name = str(field_raw).strip() if field_raw is not None else ''
        if field_name.lower() in ('none', 'nan', '-', '', 'reserved', 'rsvd', 'rfu'):
            field_name = ''

        # Access
        access_raw = get_cell(row, col_map, 'access')
        access = str(access_raw).strip() if access_raw else 'RW'

        # Function description
        func_raw = get_cell(row, col_map, 'func')
        func = str(func_raw).strip() if func_raw else ''

        # Insert register entry (first occurrence sets offset/width)
        if reg_name not in registers:
            registers[reg_name] = {'offset': offset, 'width': width, 'fields': []}
        else:
            # Update offset if not yet set
            if registers[reg_name]['offset'] is None and offset is not None:
                registers[reg_name]['offset'] = offset

        # Add field if valid
        if high is not None and field_name and field_name.lower() != 'reserved':
            registers[reg_name]['fields'].append({
                'name':   field_name,
                'high':   high,
                'low':    low,
                'fwidth': fwidth,
                'access': access,
                'func':   func,
            })

    return base_addresses, registers


# ---------------------------------------------------------------------------
# Code generation helpers
# ---------------------------------------------------------------------------

def strip_periph_prefix(reg_name, periph_name):
    """
    Strip peripheral prefix from register name to get struct field name.
    E.g. RCCCORE_CR → CR,  GPIO_MODER → MODER
    """
    prefix = periph_name.upper() + '_'
    if reg_name.upper().startswith(prefix):
        return reg_name[len(prefix):]
    return reg_name


def gen_typedef_struct(periph_name, registers):
    """Generate typedef struct { ... } PERIPH_TypeDef; from register map."""
    out = []
    out.append(f"/**\n * @brief {periph_name} Registers\n */\n")
    out.append(f"typedef struct\n{{\n")

    # Sort by offset, skip registers without a valid offset
    valid = [(n, i) for n, i in registers.items() if i['offset'] is not None]
    valid.sort(key=lambda x: x[1]['offset'])

    cur_offset = 0
    res_cnt = 1

    for reg_name, info in valid:
        off   = info['offset']
        width = info['width'] if info['width'] else 32
        bsize = max(1, width // 8)

        # Fill gap
        if off > cur_offset:
            gap   = off - cur_offset
            words = gap // 4
            rem   = gap % 4
            if words == 1:
                out.append(f"   __IO uint32_t RESERVED{res_cnt};\n")
                res_cnt += 1
            elif words > 1:
                out.append(f"   __IO uint32_t RESERVED{res_cnt}[{words}];\n")
                res_cnt += 1
            if rem:
                out.append(f"   __IO uint8_t  RESERVED{res_cnt}[{rem}];\n")
                res_cnt += 1
        elif off < cur_offset:
            # Overlapping register — emit comment and skip
            out.append(f"   /* {reg_name}: 0x{off:04X} overlaps previous field — skipped */\n")
            continue

        field  = strip_periph_prefix(reg_name, periph_name)
        if   width == 64: tname = "uint64_t"
        elif width == 16: tname = "uint16_t"
        elif width ==  8: tname = "uint8_t"
        else:             tname = "uint32_t"

        offstr = f"0x{off:04X}" if off >= 0x100 else f"0x{off:02X}"
        decl   = f"   __IO {tname} {field};"
        cmt    = f"/*!<  {reg_name} Register,  Address offset: {offstr}  */"
        out.append(f"{decl:<50}   {cmt}\n")

        cur_offset = off + bsize

    out.append(f"}} {periph_name}_TypeDef;\n")
    return ''.join(out)


def gen_bit_macros(reg_name, fields):
    """Generate _Pos / _Msk / value (and sub-bit) macros for one register's fields."""
    if not fields:
        return ''
    out = []
    hdr_fill = max(1, 97 - len(reg_name) - 26)
    out.append(f"\n/{'*' * 33} Bit definition for {reg_name} register {'*' * hdr_fill}/\n")

    for f in fields:
        fname  = f['name']
        lo     = f['low']
        fwidth = f['fwidth']
        base   = f"{reg_name}_{fname}"

        mask_int = ((1 << fwidth) - 1) << lo
        mask_hex = f"0x{mask_int:08X}"
        n_mask   = (1 << fwidth) - 1

        pad = DEFINE_ALIGN - len(base)

        # _Pos
        pos_name = base + "_Pos"
        pos_pad  = DEFINE_ALIGN - len(pos_name)
        out.append(f"#define {pos_name}{' ' * max(1, pos_pad)}({lo}U)\n")

        # _Msk
        msk_name = base + "_Msk"
        msk_pad  = DEFINE_ALIGN - len(msk_name)
        if fwidth == 1:
            msk_expr = f"(0x1UL<<{base}_Pos)"
        else:
            msk_expr = f"(0x{n_mask:X}UL<<{base}_Pos)"
        out.append(f"#define {msk_name}{' ' * max(1, msk_pad)}{msk_expr:<45} /*!< {mask_hex} */\n")

        # value
        out.append(f"#define {base}{' ' * max(1, pad)}{base}_Msk\n")

        # sub-bit constants for multi-bit fields
        if fwidth > 1:
            for i in range(fwidth):
                sub_name = f"{base}_{i}"
                sub_pad  = DEFINE_ALIGN - len(sub_name)
                sub_int  = (1 << i) << lo
                out.append(
                    f"#define {sub_name}{' ' * max(1, sub_pad)}"
                    f"(0x{1 << i:X}UL<<{base}_Pos)  "
                    f"/*!< 0x{sub_int:08X} */\n"
                )

        out.append('\n')

    return ''.join(out)


# ---------------------------------------------------------------------------
# Static section extraction from existing header
# ---------------------------------------------------------------------------

ANON_UNION_OPEN = """\
/* -------  Start of section using anonymous unions and disabling warnings  ------- */
#if   defined (__CC_ARM)
  #pragma push
  #pragma anon_unions
#elif defined (__ICCARM__)
  #pragma language=extended
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wc11-extensions"
  #pragma clang diagnostic ignored "-Wreserved-id-macro"
  #pragma clang diagnostic ignored "-Wgnu-anonymous-struct"
  #pragma clang diagnostic ignored "-Wnested-anon-types"
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning 586
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

"""

ANON_UNION_CLOSE = """\
/* -------  End of section using anonymous unions  ------- */
#if   defined (__CC_ARM)
  #pragma pop
#elif defined (__ICCARM__)
  /* leave anonymous unions enabled */
#elif (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic pop
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning restore
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

"""


def extract_static_sections(header_path):
    """
    Extract the static prefix and footer from the existing header file.

    prefix: everything from file start through `#include "system_py32h8xx.h"` line.
    footer: everything from the first `IS_xxx` instance macro through end of file.
    """
    with open(header_path, 'r', encoding='utf-8', errors='replace') as fh:
        lines = fh.readlines()

    # --- Prefix: up to and including the system include line ---
    prefix_end = None
    for i, line in enumerate(lines):
        if 'system_py32h8xx.h' in line:
            prefix_end = i + 1
            break
    if prefix_end is None:
        raise RuntimeError("Cannot find '#include \"system_py32h8xx.h\"' in existing header")

    prefix = ''.join(lines[:prefix_end])
    # Correct stale identifiers
    prefix = prefix.replace('py32h859xG.h',   'py32h859xI.h')
    prefix = prefix.replace('__PY32H859xG_H', '__PY32H859xI_H')
    prefix = re.sub(r'Cortex-M52', 'Cortex-M85', prefix)

    # --- Footer: from first IS_xxx macro through end ---
    footer_start = None
    for i, line in enumerate(lines):
        s = line.strip()
        if s.startswith('#define IS_') or s.startswith('/****** ADC') or \
                ('ADC Instances' in s and s.startswith('/***')):
            footer_start = i
            break
    # Fallback: search last 2000 lines
    if footer_start is None:
        for i in range(max(0, len(lines) - 2000), len(lines)):
            if lines[i].strip().startswith('#define IS_'):
                footer_start = i
                break

    if footer_start is not None:
        footer = ''.join(lines[footer_start:])
        footer = re.sub(r'Cortex-M52', 'Cortex-M85', footer)
        footer = footer.replace('__PY32H859xG_H', '__PY32H859xI_H')
        footer = footer.replace('py32h859xG.h',   'py32h859xI.h')
    else:
        footer = (
            "\n#ifdef __cplusplus\n}\n#endif /* __cplusplus */\n\n"
            "#endif /* __PY32H859xI_H */\n\n"
            "/************************ (C) COPYRIGHT Puya *****END OF FILE******************/\n"
        )

    return prefix, footer


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(description="Generate PY32H859xI header from Excel register list")
    parser.add_argument('--excel',   default=EXCEL_PATH,  help="Path to register list xlsx")
    parser.add_argument('--output',  default=HEADER_PATH, help="Output header file path")
    parser.add_argument('--dry-run', action='store_true',  help="Print stats but do not write")
    args = parser.parse_args()

    print(f"Loading Excel: {args.excel}")
    wb = openpyxl.load_workbook(args.excel, read_only=True, data_only=True)

    print(f"Reading existing header: {args.output}")
    static_prefix, static_footer = extract_static_sections(args.output)

    # --- Parse all sheets ---
    print("Parsing sheets...")
    all_periphs = OrderedDict()  # {sheet_name: (base_addresses, registers)}

    for sname in wb.sheetnames:
        if sname in SKIP_SHEETS:
            continue
        ws = wb[sname]
        base_addrs, registers = parse_sheet(ws, sname)
        if registers:
            all_periphs[sname] = (base_addrs, registers)
            nfields = sum(len(r['fields']) for r in registers.values())
            print(f"  {sname:<20s}  {len(registers):3d} registers  "
                  f"{nfields:4d} fields  "
                  f"{len(base_addrs)} instance(s)")

    print(f"Total: {len(all_periphs)} peripherals")

    if args.dry_run:
        print("Dry run — not writing output.")
        return

    # --- Build output ---
    parts = []

    # 1. Static prefix (file header, IRQn enum, CMSIS config, includes)
    parts.append(static_prefix)
    parts.append('\n')

    # 2. Peripheral TypeDef structs
    parts.append(ANON_UNION_OPEN)
    parts.append("/********************************************************************************************************************/\n")
    parts.append("/****** Peripheral Register Structures *******************************************************************************/\n")
    parts.append("/********************************************************************************************************************/\n\n")

    for sname, (base_addrs, registers) in all_periphs.items():
        parts.append(gen_typedef_struct(sname, registers))
        parts.append('\n')

    parts.append(ANON_UNION_CLOSE)

    # 3. Peripheral base address #defines
    parts.append("/********************************************************************************************************************/\n")
    parts.append("/****** Peripheral Base Addresses ************************************************************************************/\n")
    parts.append("/********************************************************************************************************************/\n\n")

    for sname, (base_addrs, registers) in all_periphs.items():
        if not base_addrs:
            continue
        parts.append(f"/* {sname} */\n")
        for inst_name, addr in base_addrs:
            def_name = f"{inst_name}_BASE_NS"
            parts.append(f"#define {def_name:<45} 0x{addr:08X}UL\n")
        parts.append('\n')

    # 4. Peripheral pointer macros
    parts.append("/********************************************************************************************************************/\n")
    parts.append("/****** Peripheral Pointer Macros *************************************************************************************/\n")
    parts.append("/********************************************************************************************************************/\n\n")

    for sname, (base_addrs, registers) in all_periphs.items():
        if not base_addrs:
            continue
        for inst_name, addr in base_addrs:
            def_name = f"{inst_name}_BASE_NS"
            parts.append(
                f"#define {inst_name:<35} (({sname}_TypeDef *) {def_name})\n"
            )
    parts.append('\n')

    # 5. Bit field definitions
    parts.append("/********************************************************************************************************************/\n")
    parts.append("/****** Bit Field Definitions ****************************************************************************************/\n")
    parts.append("/********************************************************************************************************************/\n")

    for sname, (base_addrs, registers) in all_periphs.items():
        sep = '*' * 100
        parts.append(f"\n/{sep}/\n")
        parts.append(f"/*{'*' * 30} {sname} {'*' * max(1, 65 - len(sname))}/\n")
        parts.append(f"/{sep}/\n\n")
        for reg_name, info in registers.items():
            if info['fields']:
                parts.append(gen_bit_macros(reg_name, info['fields']))

    # 6. Static footer (IS_xxx instance macros, closing guards)
    parts.append(static_footer)

    # --- Write file ---
    print(f"\nWriting: {args.output}")
    with open(args.output, 'w', encoding='utf-8') as fh:
        fh.writelines(parts)

    total_lines = sum(p.count('\n') for p in parts)
    print(f"Done. ~{total_lines:,} lines written.")


if __name__ == '__main__':
    main()
