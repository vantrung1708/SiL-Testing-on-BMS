# sil_bms_demo (SIL Testing Demo)

Demo cho đồ án SIL Testing: giám sát và bảo vệ nhiệt độ pin (BMS Thermal Manager) + driver TC74 (I2C).

## Mục tiêu
- Cùng một code C core (driver + logic) chạy được trên:
  - Target (MCU) thông qua adapter HAL/SDK
  - Host (PC) để chạy SIL test bằng GoogleTest/GoogleMock

## Cấu trúc
- `src/`: code core (C) dùng cho cả host/target
- `tests/`: unit test (C++) dùng GoogleTest/Mock (chỉ build trên host)
- `src/platform/`: adapter I2C cho từng nền tảng (ví dụ)

## Build & test (host)
```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . -j
ctest --output-on-failure
```

> Ghi chú: repo này chỉ cung cấp ví dụ, chưa kèm submodule googletest.
Bạn có thể dùng `FetchContent` hoặc add submodule `googletest` vào `third_party/`.

## Build cho target
- Tích hợp các file trong `src/` vào project STM32CubeIDE/NXP IDE
- Hiện thực `i2c_if_t` bằng HAL/SDK thật (xem `src/platform/`)
