# ESP-IDF firmware template with OTA updates

A small, clean ESP-IDF project skeleton for connected products. It boots with a version banner, connects to Wi-Fi, checks for firmware updates over HTTPS, and rolls back automatically if a new image fails its self-test. A GitHub Actions workflow builds it for ESP32-S3 and ESP32-C3.

## What is included

| File | Purpose |
|---|---|
| `main/app_main.c` | Boot flow: banner, NVS, Wi-Fi, update confirmation, periodic update checks, main loop |
| `main/app_log.c` | Boot banner with project name, version, build date, IDF version, flash size, reset reason and running partition |
| `main/wifi.c` | Wi-Fi station connect with retries and a timeout |
| `main/ota.c` | HTTPS OTA download using the ESP certificate bundle, plus rollback helpers |
| `main/Kconfig.projbuild` | Settings for Wi-Fi SSID, password, update URL and check period |
| `partitions.csv` | 4 MB flash layout with two OTA app slots (`ota_0`, `ota_1`), OTA data, NVS and storage |
| `sdkconfig.defaults` | ESP32-S3 target, 4 MB flash, custom partition table, rollback enabled |
| `.github/workflows/build.yml` | Builds ESP32-S3 and ESP32-C3 on ESP-IDF v5.3.2 and v5.4.2 and uploads the binaries |

## How OTA and rollback work

1. The device downloads a new image over HTTPS into the spare OTA slot and restarts into it.
2. The bootloader marks the new image as pending verification.
3. On the first boot of the new image, `app_main` runs `self_test()`. If it passes, the image is confirmed. If it fails, the device rolls back to the previous image.
4. If the new image crashes or hangs before it is confirmed, the bootloader rolls back on the next reset, because rollback is enabled in `sdkconfig.defaults`.

Replace the placeholder `self_test()` with checks that matter for your product, such as sensor reads, peripheral responses or a server connection.

## Build

Requires ESP-IDF v5.3 or v5.4.

```bash
. $HOME/esp/esp-idf/export.sh
idf.py set-target esp32s3
idf.py menuconfig      # Firmware template: Wi-Fi SSID, password, update URL
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```

For ESP32-C3, run `idf.py set-target esp32c3` instead.

Do not commit real Wi-Fi credentials. Keep them in a local `sdkconfig`, which is ignored by git, or load them from NVS.

## Checked with

- ESP-IDF v5.4.2: clean build for ESP32-S3 (app 0x3a2d0 bytes) and ESP32-C3 (app 0x345c0 bytes), no compiler warnings.
- Not flashed to hardware. The GitHub Actions workflow is written but has not run on GitHub.

## Licence

MIT. See [LICENSE](LICENSE).

---

**Need a custom board or firmware? Engineering Services — [rizwan-isa.github.io](https://rizwan-isa.github.io)**

Embedded firmware for ESP32, STM32 and RP2040, OTA updates, bring-up, and multilayer KiCad PCB design with JLCPCB production packages.
