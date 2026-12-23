# Hệ sinh thái Việt hóa Fallout 4 `1.11.240` (AE) — Khung chuẩn v100

Cấu trúc repository hợp nhất cho cả **Mod Organizer 2 (FOMOD)** lẫn **Plugin F4SE tự động đổi xưng hô Nam/Nữ**.

## Yêu cầu runtime cho Fallout 4 `1.11.240`
- **Fallout 4 runtime**: `1.11.240` (AE)
- **F4SE**: `0.7.9` (`https://f4se.silverlock.org/`)
- **Address Library for F4SE Plugins**: bản có `version-1-11-240-0.bin` (`https://www.nexusmods.com/fallout4/mods/47327`)
- **Thư viện C++ (khi build plugin)**: `CommonLibF4RD` (`https://github.com/zzyxz/commonlibf4rd`)

## Cấu trúc thư mục
```
├── .github/workflows/
│   └── build-f4se-ae.yml         # Tự động build DLL bằng GitHub Actions (windows-2022)
├── plugin/
│   ├── CMakeLists.txt
│   ├── CMakePresets.json
│   ├── vcpkg.json
│   └── src/
│       └── main.cpp              # Logic đọc PlayerCharacter::GetSex() + nạp TSV
├── data/
│   └── F4SE/Plugins/
│       ├── Fallout4_VN_GenderSwap.tsv       # 7.309 dòng diff Nam <-> Nữ (v100)
│       └── Fallout4_VN_GenderSwap_map.json  # 7.154 cặp tra nhanh UTF-8
└── tools/
    └── export_genderswap_tsv.py  # Script tự xuất lại TSV/JSON khi ra bản v101+
```

## Quy trình cập nhật & phát hành
1. Mỗi khi có bản Việt hóa mới (`v101`, `v102`...), chạy:
   ```bash
   python tools/export_genderswap_tsv.py Nam_v101.zip Nu_v101.zip data/F4SE/Plugins
   ```
2. Đẩy repo lên GitHub kèm `CommonLibF4RD` (cấu hình vào `plugin/` hoặc qua `vcpkg`/submodule), gắn hook `REL::ID` đúng từ `version-1-11-240-0.bin` cho `SubtitleManager` / `DialogueMenu`.
3. Tab **Actions** trên GitHub sẽ chạy `build-f4se-ae.yml` và xuất artifact `Fallout4_VN_GenderSwap.dll`.
4. Đặt `.dll` + `.tsv` chung với gói **FOMOD v100** (hoặc bản **Nam v100**) trong **Mod Organizer 2**, đảm bảo bật `Fallout4_VN_INNR.esp` ở **cuối load order**.
