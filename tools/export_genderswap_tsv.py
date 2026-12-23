#!/usr/bin/env python3
"""Xuat lai bang Fallout4_VN_GenderSwap.tsv & .json tu 2 goi Nam/Nu moi nhat."""
import json, struct, sys, zipfile
from pathlib import Path

DIFF_FILES = [
    ("Fallout4.esm", "STRINGS", "Data/Strings/Fallout4_en.STRINGS"),
    ("Fallout4.esm", "DLSTRINGS", "Data/Strings/Fallout4_en.DLSTRINGS"),
    ("Fallout4.esm", "ILSTRINGS", "Data/Strings/Fallout4_en.ILSTRINGS"),
    ("DLCCoast.esm", "ILSTRINGS", "Data/Strings/DLCCoast_en.ILSTRINGS"),
    ("DLCNukaWorld.esm", "ILSTRINGS", "Data/Strings/DLCNukaWorld_en.ILSTRINGS"),
    ("DLCworkshop03.esm", "ILSTRINGS", "Data/Strings/DLCworkshop03_en.ILSTRINGS"),
]

def read_str(data: bytes, is_strings: bool):
    cnt, _ = struct.unpack_from("<II", data, 0)
    base = 8 + cnt * 8
    out = {}
    for i in range(cnt):
        sid, off = struct.unpack_from("<II", data, 8 + i * 8)
        pos = base + off
        if is_strings:
            end = data.find(b"\x00", pos)
            out[sid] = data[pos:end].decode("utf-8", errors="replace")
        else:
            l = struct.unpack_from("<I", data, pos)[0]
            out[sid] = data[pos+4:pos+4+l].rstrip(b"\x00").decode("utf-8", errors="replace")
    return out

def esc_tsv(s: str) -> str:
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\r", "\\r").replace("\n", "\\n")

def main():
    if len(sys.argv) != 4:
        print("Cach dung: python export_genderswap_tsv.py <nam.zip> <nu.zip> <out_dir>")
        sys.exit(1)
    nam_zip, nu_zip, out_dir = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    out_dir.mkdir(parents=True, exist_ok=True)
    lines = ["plugin\tlist_type\tsid_hex\tnam_vi\tnu_vi"]
    nam_to_nu = {}
    with zipfile.ZipFile(nam_zip) as znam, zipfile.ZipFile(nu_zip) as znu:
        for plugin, ltype, path in DIFF_FILES:
            is_s = ltype == "STRINGS"
            a = read_str(znam.read(path), is_s)
            b = read_str(znu.read(path), is_s)
            for sid in sorted(a):
                va, vb = a[sid], b.get(sid, a[sid])
                if va != vb:
                    lines.append(f"{plugin}\t{ltype}\t{sid:06X}\t{esc_tsv(va)}\t{esc_tsv(vb)}")
                    nam_to_nu.setdefault(va, vb)
    (out_dir / "Fallout4_VN_GenderSwap.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    (out_dir / "Fallout4_VN_GenderSwap_map.json").write_text(json.dumps(nam_to_nu, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"Da xuat {len(lines)-1} dong diff va {len(nam_to_nu)} cap duy nhat.")

if __name__ == "__main__":
    main()
