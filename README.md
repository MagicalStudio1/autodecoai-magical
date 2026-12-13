# AutoDeco AI (Geode v6.1.0 · GD 2.2091)

## Build tự động trên GitHub Actions (Khuyên dùng cho Android)

1. Đẩy toàn bộ thư mục này lên repository GitHub (nhánh `main` hoặc `master`).
2. Vào tab **Actions** -> chọn workflow **Build Geode Mod**.
3. Tải artifact `autodeco-ai-Android64` (hoặc `Android32`, `Win64`).
4. Giải nén lấy file `.geode`, mở Geode Launcher -> **Mods** -> **Install from File**.

## Build cục bộ (Linux / macOS / Windows có Geode SDK & Android NDK)

```bash
export GEODE_SDK=/path/to/geode-sdk
cmake -B build -G Ninja -DGEODE_TARGET_PLATFORM=Android64
cmake --build build
```
