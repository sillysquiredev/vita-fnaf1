#!/usr/bin/env python3
"""
Builds an unsigned TROPHY.TRP laid out like a known working pack (needs NoTrpDrm on console).
Requires: Pillow (pip install pillow)

This is mostly AI generated I will check it later. But it works!
"""

import csv
import hashlib
import io
import struct
import sys
from pathlib import Path

try:
    from PIL import Image
except ImportError:
    print("Error: Pillow is required. Install it with: pip install pillow", file=sys.stderr)
    sys.exit(1)

def xml_escape(text: str) -> str:
    return (
        text.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
        .replace('"', "&quot;")
    )

def png_to_bytes(src_path: Path, size: tuple[int, int]) -> bytes:
    """Resizes if needed and saves as a plain 8-bit RGBA PNG."""
    buf = io.BytesIO()
    with Image.open(src_path) as img:
        rgba = img.convert("RGBA")
        if rgba.size != size:
            rgba = rgba.resize(size, Image.Resampling.LANCZOS)
        rgba.save(buf, format="PNG", compress_level=9)
    return buf.getvalue()

def main() -> None:
    script_dir = Path(__file__).resolve().parent

    csv_file = Path(sys.argv[1]) if len(sys.argv) > 1 else script_dir / "list.csv"
    assets_dir = Path(sys.argv[2]) if len(sys.argv) > 2 else script_dir
    npcommid = sys.argv[3] if len(sys.argv) > 3 else "TEST00001"
    out_trp = (
        Path(sys.argv[4])
        if len(sys.argv) > 4
        else script_dir.parent / "sce_sys" / "trophy" / f"{npcommid}_00" / "TROPHY.TRP"
    )
    title = sys.argv[5] if len(sys.argv) > 5 and sys.argv[5] else "<title>"
    detail = sys.argv[6] if len(sys.argv) > 6 and sys.argv[6] else "<detail>"

    images_dir = assets_dir / "images"

    if not csv_file.is_file():
        print(f"Error: Missing CSV file {csv_file}", file=sys.stderr)
        sys.exit(1)

    icon0_src = images_dir / "ICON0.PNG"
    if not icon0_src.is_file():
        print(f"Error: Missing {icon0_src}", file=sys.stderr)
        sys.exit(1)

    rows = []
    with csv_file.open(mode="r", encoding="utf-8-sig", newline="") as f:
        reader = csv.reader(f)
        for raw_row in reader:
            if not raw_row or not any(cell.strip() for cell in raw_row):
                continue
            row = [c.strip() for c in raw_row]
            if row[0].lower() == "id" or not row[0]:
                continue
            if len(row) < 6:
                print(f"Error: Invalid CSV row (expected 6 columns): {raw_row}", file=sys.stderr)
                sys.exit(1)
            rows.append(row[:6])

    if not rows:
        print("Error: No trophy entries found in CSV", file=sys.stderr)
        sys.exit(1)

    first_ttype = rows[0][1].upper()
    policy = "large" if first_ttype == "P" else "small"

    signature = "x" * 320
    header_xml = [
        f"<!--Sce-Np-Trophy-Signature: {signature}-->",
        f'<trophyconf version="1.1" platform="psp2" policy="{policy}">',
        f" <npcommid>{npcommid}_00</npcommid>",
        " <trophyset-version>01.00</trophyset-version>",
        ' <parental-level license-area="default">0</parental-level>',
    ]

    tropconf_lines = list(header_xml)
    trop_lines = list(header_xml) + [
        f" <title-name>{xml_escape(title)}</title-name>",
        f" <title-detail>{xml_escape(detail)}</title-detail>",
    ]

    icon0_bytes = png_to_bytes(icon0_src, (320, 176))

    parent = "-1"
    trophy_entries: list[tuple[str, bytes]] = []

    for idx, (id_str, ttype_raw, hidden_raw, name, desc, image_name) in enumerate(rows):
        try:
            parsed_id = int(id_str, 10)
        except ValueError:
            print(f"Error: Invalid trophy ID '{id_str}' on row {idx + 1}", file=sys.stderr)
            sys.exit(1)

        if parsed_id != idx:
            print(
                f"Error: Row {idx + 1} has ID '{id_str}' (must be sequential 000..N-1)",
                file=sys.stderr,
            )
            sys.exit(1)

        tid = f"{idx:03d}"
        ttype = ttype_raw.upper()
        hidden = "yes" if hidden_raw.lower() in ("true", "1", "yes") else "no"

        if ttype == "P":
            if idx != 0:
                print("Error: Platinum must be trophy 000", file=sys.stderr)
                sys.exit(1)
            pid = "-1"
            parent = "000"
        else:
            pid = parent

        conf_attrs = f'id="{tid}" hidden="{hidden}" ttype="{ttype}" pid="{pid}"'
        tropconf_lines.append(f" <trophy {conf_attrs}/>")

        trop_lines.extend(
            [
                f" <trophy {conf_attrs}>",
                f"  <name>{xml_escape(name)}</name>",
                f"  <detail>{xml_escape(desc)}</detail>",
                " </trophy>",
            ]
        )

        src_img = images_dir / image_name
        if not src_img.is_file():
            print(f"Error: Missing {src_img}", file=sys.stderr)
            sys.exit(1)

        trophy_entries.append((f"TROP{tid}.PNG", png_to_bytes(src_img, (240, 240))))

    tropconf_lines.append("</trophyconf>")
    trop_lines.append("</trophyconf>")

    tropconf_bytes = ("\n".join(tropconf_lines) + "\n").encode("utf-8")
    trop_bytes = ("\n".join(trop_lines) + "\n").encode("utf-8")

    archive_files: list[tuple[str, bytes]] = [
        ("TROPCONF.SFM", tropconf_bytes),
        ("TROP.SFM", trop_bytes),
        ("ICON0.PNG", icon0_bytes),
    ]
    archive_files.extend(trophy_entries)

    num_files = len(archive_files)
    header_size = 64
    table_size = num_files * 64
    curr_offset = header_size + table_size

    table_buf = bytearray()
    data_buf = bytearray()

    for fname, fdata in archive_files:
        fsize = len(fdata)

        fname_bytes = fname.encode("ascii")
        if len(fname_bytes) > 32:
            print(f"Error: Archive filename too long: {fname}", file=sys.stderr)
            sys.exit(1)

        table_entry = struct.pack(
            ">32sQQI12x",
            fname_bytes.ljust(32, b"\x00"),
            curr_offset,
            fsize,
            0,  # flag: 0 = plain file, as in the working pack
        )
        table_buf.extend(table_entry)

        data_buf.extend(fdata)
        curr_offset += fsize

        pad = (16 - (fsize % 16)) % 16
        if pad > 0:
            data_buf.extend(b"\x00" * pad)
            curr_offset += pad

    total_size = curr_offset

    header_prefix = struct.pack(
        ">4sIQIII",
        b"\xdc\xa2\x4d\x00",
        2,
        total_size,
        num_files,
        64,
        0,
    )

    hasher = hashlib.sha1()
    hasher.update(header_prefix)
    hasher.update(b"\x00" * 36)
    hasher.update(table_buf)
    hasher.update(data_buf)
    sha1_digest = hasher.digest()

    out_trp.parent.mkdir(parents=True, exist_ok=True)
    with out_trp.open("wb") as out_f:
        out_f.write(header_prefix)
        out_f.write(sha1_digest)
        out_f.write(b"\x00" * 16)
        out_f.write(table_buf)
        out_f.write(data_buf)

    print(f"[build_trophies] Packed {num_files} files into {out_trp} ({total_size} bytes, policy={policy})")

if __name__ == "__main__":
    main()