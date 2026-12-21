---
name: sticky-idf-development
description: Set up, create, adapt, compile or debug standalone ESP-IDF v5.4 firmware for reTerminal Sticky (ESP32-S3). Use for natural-language app ideas, e-paper, sensors, storage, touch, audio and power. Excludes .stickyapp packaging.
---

# Develop for reTerminal Sticky

## Start from observable behavior

Translate the request into a first result, inputs and expected response. For a
beginner, infer board details and explain only decisions they need to make.
For developers, follow supplied interfaces, project structure and build options.
Proceed with reasonable defaults. A build needs no serial port or attached board.

Use the checkout containing `examples/esp-idf/`. Forks and extracted ZIPs work.
Read the relevant headers and their callers before changing code. The public
[Dashboard guide](../../../examples/esp-idf/dashboard/README.md) and
[Peripherals guide](../../../examples/esp-idf/peripherals/README.md) document
the examples. Paths below start at `examples/esp-idf/` unless stated otherwise.
Use the setup, build and delivery checks for every firmware task. Read the
hardware sections for every resource used, including implicit dependencies.
In tools without skill discovery, open this file by its literal path from
AGENTS.md. If multiple agents collaborate, assign one owner per shared file
and one final build owner. Avoid concurrent configuration in the same project.

## Find or prepare ESP-IDF

Skip setup for documentation or design-only requests. For builds, inspect the
actual OS, shell, architecture and available tools in the execution environment.
A remote shell, container or WSL instance may have different tools and devices
from the host.

1. Run `idf.py --version`. Check `IDF_PATH`, `IDF_TOOLS_PATH` and the resolved
   executable or shell function. Use `Get-Command idf.py` in PowerShell,
   `where idf.py` in Command Prompt or `command -v idf.py` in a POSIX shell.
   Both examples target `esp32s3` and record IDF 5.4.0 in `dependencies.lock`.
   Prefer an existing working v5.4 environment. For another version explicitly
   selected by the user, report the version tested and any incompatibilities.
2. If unavailable or mismatched, look for an existing installation in the
   user's configured IDE, IDF terminal, environment and common install locations.
   Activate the matching checkout with its corresponding tools directory in a
   fresh shell. Recheck the version. An inactive shell alone does not justify
   downloading a second SDK.
3. If activation fails, inspect the error for missing Python packages, Git,
   submodules, compiler or build tools. Use the matching IDF installation's
   `python tools/idf_tools.py check` when applicable. Repair only missing pieces.
   If the environment works, go straight to project selection.

### Start on a clean computer

If the checkout already exists, reuse it. Otherwise use the requested fork or
the [official repository](https://github.com/Seeed-Projects/OSHW-reTerminal-Sticky).
For a requested checkout without Git, extract the repository ZIP including
hidden directories. Verify AGENTS.md, this skill, and examples/esp-idf/components
before starting. A ZIP of ESP-IDF itself may lack required submodules.

- [Windows](https://docs.espressif.com/projects/esp-idf/en/v5.4/esp32s3/get-started/windows-setup.html)
  — Check Git, Python and the matching IDF shell. Use the official installer
  or the source route below. Respect execution policy. If PowerShell scripts
  are blocked use the IDF Command Prompt. Choose short ASCII paths without
  spaces for **projects and builds** as well as tools. Check the physical
  path, since junctions may resolve back to Unicode names. For GBK decode
  errors inspect the first CMake/Ninja error in the build logs. Session-only
  `$env:PYTHONUTF8='1'` helps Python diagnostics but cannot fix a native tool
  failing on a path. Reconfigure in a fresh build directory after relocation.
- [macOS and Linux](https://docs.espressif.com/projects/esp-idf/en/v5.4/esp32s3/get-started/linux-macos-setup.html)
  — Check `uname -m`, Git, Python 3 with venv and pip, CMake, Ninja and native
  build prerequisites. On macOS check Command Line Tools and match the shell
  and tool architecture on Apple Silicon. On Linux check the distribution's
  packages and serial permissions. Avoid global pip installs and running
  builds as root. Do not change host security policy to make a build work.

### Before downloading or installing development tools

Check the [official v5.4 setup guide](https://docs.espressif.com/projects/esp-idf/en/v5.4/esp32s3/get-started/)
for host prerequisites and supported packages. Check free space and write access.
On Windows prefer a local fixed volume other than the system drive, usually C:.
Use short paths without spaces or non-ASCII characters for new SDK/tool roots.
Never assume a particular drive exists. On macOS/Linux prefer a writable,
user-owned location with enough space. Keep existing SDKs and projects intact.

Present one concrete proposal in the user's language. List what is missing,
the official source/version, absolute SDK, tools, cache and project/build
locations, available disk space and any system-wide changes. State estimates
only when supported. Ask for approval or an alternate location **before**
downloading or installing. Reuse explicit approval covering the same plan.
If only the system drive is suitable, say so and wait for that choice. If
permission is deferred, continue independent source work and explain what
remains unverified. Never silently fall back to another drive.

### Install only what was approved

- Use the official v5.4 release and its submodules. For a source installation,
  run `git clone --branch v5.4 --recursive https://github.com/espressif/esp-idf.git "<sdk>"`
  with the approved destination substituted. Use an existing checkout when
  repairing a partial installation. Follow the OS guide for missing prerequisites.
- Set `IDF_TOOLS_PATH` to the approved tools directory **before installation
  and activation**. IDF stores downloaded tool archives, compilers and its
  default Python environment there. Check for an inherited `IDF_PYTHON_ENV_PATH`
  pointing to a different SDK. Use a clean session rather than changing global
  settings. For large caches use process-local `PIP_CACHE_DIR` and, when
  supported, `IDF_COMPONENT_CACHE_PATH` under the approved cache root.
  Installer temporary files and OS packages may still use the system volume.
- Run the applicable commands from the SDK checkout. Substitute the real tools
  path. Use the install column only for an approved setup or repair.

| Shell | Tools location for this session | Install | Activate |
| --- | --- | --- | --- |
| Windows PowerShell | `$env:IDF_TOOLS_PATH = '<tools>'` | `.\install.ps1 esp32s3` | `.\export.ps1` |
| Windows Command Prompt | `set "IDF_TOOLS_PATH=<tools>"` | `install.bat esp32s3` | `export.bat` |
| Linux/macOS bash or zsh | `export IDF_TOOLS_PATH="<tools>"` | `./install.sh esp32s3` | `. ./export.sh` |

Keep activation and build in the same shell, or repeat activation in each new
session. Verify `idf.py --version` and a real project build. Explain how to
reopen the environment. If downloads are blocked, identify the failing source
and use an approved local cache or offline installer when available.

## Select code by capability

- For a new screen or application, borrow useful parts of `dashboard/main/`.
  Its `board/`, `devices/` and `ui/` are reusable starting points. Design the
  application around the request. Omit unrelated demo pages, tasks and hardware
  tests. For a small peripheral project, trace `peripherals/main/main.cpp`,
  `demo_board.cpp` and the relevant `demo_*` pair. The complete test sequence
  exercises charger control, microphone and power modes.
- For an existing app, integrate only the required interfaces. Check shared
  bus and GPIO ownership before copying initialization. Keep unrelated behavior.
- For a new standalone project, follow the [extraction guide](../../../examples/esp-idf/README.md).
  Copy the selected example into a fresh writable directory outside the examples.
  Include `main/`, `CMakeLists.txt`, `sdkconfig.defaults`, `dependencies.lock`
  and licenses. Exclude generated `sdkconfig`, `sdkconfig.old`, `managed_components/`
  and all build trees. Copy the complete shared `components/` beside `main/`
  with its local patches. Remove `list(APPEND EXTRA_COMPONENT_DIRS "../components")`
  in the copy only. Keep the IDF project include before `project(...)` and
  assign a new project name.
- Retain `main/idf_component.yml` and the root lockfile. First configuration
  may fetch `espressif/cmake_utilities`. Update `main/CMakeLists.txt` sources,
  includes and requirements as modules change. Preserve ESP32-S3, 32 MB flash,
  8 MB octal PSRAM and example partition settings unless the project requires
  a reviewed change. Allow for framebuffers, task stacks and application size.

## Choose interactions and layout

Use the user's requested controls. For unspecified multipage navigation, UP
(GPIO5) and DOWN (GPIO6) can select previous and next, and horizontal swipes
can mirror them. AI/OK (GPIO4) can confirm or refresh. Long AI enters sleep in
Dashboard. GPIO4 also participates in power and wake, so handle button release
and suppress unintended actions on wake when changing its role.

When extending Dashboard, trace `main.cpp`, `app/app_state.h`, `app/app_data.cpp`
and `app/app.cpp` under `dashboard/main/`. Check first paint, event dispatch,
page bounds and wake restoration. Keep slow I/O and refresh out of callbacks.
Check every producer of shared events. For example, `RefreshPage` also samples
audio on the demo's Microphone page. For a new app choose only the interactions
it needs. See [pages and peripherals](https://www.seeedstudio.com/sticky/docs/zh/device-guide/esp-pages/).

For sensor displays, sample before the first frame and on each requested
update. Handle each sensor failure independently. Verify that reads occur
even when values stay constant. In an existing Dashboard, scope shortcuts
to the intended page and check that navigation still works.

## Hardware dependencies and source map

Paths in this section are relative to `dashboard/main/` unless linked elsewhere.
Use `pin_config.h` and the selected example's actual implementation. Preserve
electrical requirements when changing initialization order or omitting modules.

### Board power and buses

- **Power** — See `board/board.cpp`. Establish POWER_HOLD and POWER_LOCK high
  early. On wake preload their levels before releasing retained GPIO holds.
  Retain charger enable even in apps without battery UI. `devices/sticky_charger.cpp`
  drives active-low GPIO39 low. GPIO9 indicates external power presence only.
  GPIO40 is the raw status input in [demo_charger.cpp](../../../examples/esp-idf/peripherals/main/demo_charger.cpp).
  Leave its disable/restore experiment out of ordinary apps. If holding
  GPIO39 low for charging during deep sleep, preload it low before releasing
  that hold on startup. Verify charging through sleep and wake on hardware.
  Never use GPIO40 as a software-controlled LED output.
- **One owner per bus** — Dashboard creates sensor I2C1 in `board_init()`,
  SPI2 in `sticky_display_init()` and touch I2C0 in `sticky_touch_init()`.
  [demo_board.cpp](../../../examples/esp-idf/peripherals/main/demo_board.cpp)
  creates all three centrally. Choose one initialization path per resource.
  For SD without a display, provide SPI2 before SD access using the board
  example. Verify a bus is configured correctly before reusing its handle.
- **I2C** — Share `board_sensor_i2c_bus()` or its equivalent among SHT40,
  PCF8563, BQ27220 and IMU. Keep GT911 on I2C0. A device releases only
  resources it owns. Handle missing optional devices without inventing data.
- **SPI2 and MicroSD** — See `devices/sticky_display.cpp` and
  `devices/sticky_sdcard.cpp`. Deselect inactive devices, keep separate CS
  lines (EPD GPIO15, SD GPIO8). Dashboard board setup powers SD on GPIO10
  with CS high. Its SD helper subsequently manages power and checks active-low
  detect on GPIO11. Keep the selected lifecycle consistent. Never cut power
  to a mounted card. For writes check space, write count, flush and close
  results. Handle absent, removed, full and corrupt cards without formatting.
  Keep unused SPI data pins at -1 to protect sensor SCL on GPIO0.
  Only the panel needs the half-duplex three-wire probe. Serialize shared
  operations. The SD helper mounts, reads and unmounts before display refresh.
  Keep SPI2 alive while in use. Leave auto-format disabled. The helper blocks
  further access after failed unmount until restart. For large or binary
  files implement appropriate buffered reads beyond the Note text helper.

### Display, touch and sleep

- **Detection** — Follow `devices/sticky_display.cpp` and
  [epaper_panel.c](../../../examples/esp-idf/components/seeed_epaper/epaper_panel.c).
  The SSD1677 constructor argument enters the SSD-family probe. Command
  `0x70` returning `0x07` selects SSD2677 (BUSY low). Other successful IDs
  select SSD1677 (BUSY high). Propagate SPI errors and retain driver timings.
- **Drawing** — `sticky_display_canvas()` exposes an 800 × 480 top-left
  coordinate system after successful initialization. The adapter handles
  rotation. Check glyphs and bounds at device size. `ui/font.cpp` provides
  printable ASCII. `devices/sticky_touch.cpp` already transforms GT911 coordinates
  and detects horizontal swipes on release. Add hit testing for tap controls.
  For localized UI supply licensed glyphs and decode UTF-8. Test the actual
  renderer at 800 × 480 with long labels, 100%, missing data and error states.
  Check clipping, overlap, touch targets and contrast. Use monotonic deadlines
  for timers. Coalesce stale frames during slow refresh and keep input responsive.
  Test orientation, first full frame, repeated partials and full recovery on
  each available controller. A host preview cannot establish panel behavior.
- **Refresh** — Choose cadence from content and user requirements. Use
  `sticky_display_refresh()` for four grays, `sticky_display_refresh_monochrome()`
  for full black and white, and `sticky_display_refresh_partial()` for small
  changes on a monochrome base. The adapter sends a complete comparison frame.
  Start with a successful full frame after initialization or wake.
  Its next partial request becomes a full refresh after failure or 20 consecutive
  successful partials. This recovery policy belongs to the adapter. Avoid
  applying monochrome partials over grayscale content.
- **Power modes** — Choose standby, deep sleep or board power-off to suit
  the product. Preserve the SSD1677 Gray4 standby exception in the adapter.
  Before deep sleep, finish outstanding writes and refreshes, stop active
  peripherals and configure the intended wake source. Dashboard sleeps the
  controller with EPD_EN high and uses GPIO4 active-low EXT1 wake in
  `devices/sticky_power.cpp`. If reusing its byte-copied RTC state, exclude
  pointers and live handles and update `kSavedStateMagic` for incompatible
  changes. For other wake buttons or latch power-off consult
  [demo_power.cpp](../../../examples/esp-idf/peripherals/main/demo_power.cpp).
  Check wake and subsequent operation. Measure current before quoting power
  figures. See [refresh and low power](https://www.seeedstudio.com/sticky/docs/zh/device-guide/esp-refresh/).

### Readings and feedback

- **Temperature and humidity** — Reuse `devices/sticky_sht40.cpp` with both
  CRC checks. Schedule reads at the requested interval or on input.
- **Battery** — Dashboard's `sticky_battery_read()` in
  `devices/sticky_battery.cpp` reports raw SOC. For a consumer UI adapt the
  copied wrapper as described below. For raw BQ27220 data follow
  [demo_battery.cpp](../../../examples/esp-idf/peripherals/main/demo_battery.cpp).
  Stock hardware uses a 100 mΩ shunt and a 750 mAh cell. The demo checks
  raw DesignCapacity 7500 as evidence of the stock profile. With that profile,
  convert signed instantaneous and average current as `raw / 10.0f` mA and
  remaining and full capacity as `raw / 10.0f` mAh. Apply this once at the
  raw-data boundary. Leave voltage, SOC and SOH unscaled. If the profile is
  unknown, label raw readings until verified. Ordinary readings require no
  gauge reprogramming. Do not write gauge profiles, reset learning or alter
  charging based on a display discrepancy.
  - Use the optional [display helper](../../../examples/esp-idf/components/bq27220/include/sticky_battery_display.h)
    inside the copied wrapper with its existing device handle. Check SOC
    before clamping. Show unavailable on a failed read or SOC outside 0..100.
    Read DesignCapacity with `bq27220_read_word` at 0x3C and remaining capacity
    with `bq27220_read_remaining_capacity_mah`. Pass unscaled integers to
    `sticky_battery_display::percent(soc, design_raw, remaining_raw)`, using
    -1 for missing fields. Below 20% on the stock profile this maps 500..1500
    raw to 0..20%, clamped. Thus 10% with 750 raw displays 5%. Otherwise
    preserve SOC. Keep protection decisions separate from display values.
  - Label GPIO9 as external power. GPIO40 is an input. According to the
    [BQ25616 STAT table](https://www.ti.com/lit/ds/symlink/bq25616.pdf),
    low indicates charging, high can mean termination or sleep and a 1 Hz
    blink indicates a fault. One sample cannot distinguish blinking.
    Neither LED color nor a high sample proves 100%. Keep the gauge estimate.
    For a conservative FULL label require successful power, profile, status
    and current reads. Assign `bq27220_read_battery_status` bits to
    `battery_status_t.full`, then call `sticky_battery_display::full` with
    external presence, FC, raw design and signed `bq27220_read_current_ma`
    output. The helper requires FC and current within ±10 raw (±1 mA).
    Otherwise show the power source or unknown. Never infer a fault from SOC alone.
  - Sample at startup, on demand and periodically even if the UI is idle.
    Log raw and shown SOC, remaining capacity, FCC, voltage, current, FC,
    external power and STAT together. Check unplug, replug, near empty and
    charge termination. Retry missing devices without duplicating bus handles.
- **Clock** — Attaching PCF8563 at 0x51 does not set the time. Follow
  `devices/sticky_rtc.cpp` to distinguish invalid data from I2C errors.
  For clock apps, preserve valid time across reset and wake. When a successful
  startup read reports VL, bad BCD or an impossible date, initialize from a
  trusted time source when available. For offline apps default to an explicitly
  approximate local build timestamp with manual correction unless the user
  specifies another policy. The demo date is a placeholder. Never seed after
  a bus error. Clear VL when writing seconds, read back and verify the result.
  Log the source and failures. Test invalid startup, manual setting and restart.
  The demo minute event updates time only. Choose independent data triggers.
- **Motion** — `devices/sticky_imu.cpp` monitors stable orientation using the
  accelerometer. For gyroscope readings see [demo_imu.cpp](../../../examples/esp-idf/peripherals/main/demo_imu.cpp).
  The peripheral pin header assigns both IMU and gauge interrupts to GPIO7.
  Poll by default. If interrupts are needed check shared line behavior and
  identify the source from device status. Coordinate the single GPIO ISR
  service across panel BUSY, buttons and added peripherals. Verify handler
  registration even when the service already exists.
- **Audio** — `devices/sticky_microphone.cpp` demonstrates 16 kHz PDM capture
  and returns one second of level statistics. For recording or continuous
  processing, consume samples before aggregation. Choose triggers and duration
  from the request. Disable I2S and mic power when finished, including on errors.
  `devices/sticky_buzzer.cpp` demonstrates PWM feedback. Coordinate LEDC
  timer and channel ownership with any other PWM outputs. GPIO19/20 serve
  PDM on this board. Check pin conflicts before enabling native USB functions.
- **Connectivity** — For Wi-Fi or BLE use matching IDF v5.4 examples and
  declare dependencies. Keep credentials out of source and logs. Handle
  disconnected startup, bounded retries and stale data without blocking UI.
  For network time set the intended timezone and store RTC time consistently.

## Preserve display memory dependencies

Keep normal IDF component discovery unless a reduced build is needed.
Restricting CMake with `set(COMPONENTS main)` can drop `esp_psram` even
with PSRAM requested in `sdkconfig.defaults`. In restricted builds include
`esp_psram` in the display owner's `REQUIRES` or `PRIV_REQUIRES` in
`idf_component_register`. Preserve other dependencies. For new reduced
builds using the Dashboard display add this guard after `project(...)` in
the top-level CMake file to catch missing settings during configuration.

```cmake
if(NOT CONFIG_SPIRAM OR NOT CONFIG_SPIRAM_MODE_OCT OR NOT CONFIG_SPIRAM_BOOT_INIT
   OR NOT (CONFIG_SPIRAM_USE_MALLOC OR CONFIG_SPIRAM_USE_CAPS_ALLOC))
    message(FATAL_ERROR "Sticky display requires boot-initialized octal PSRAM in the capabilities heap")
endif()
```

## Build and verify

From the app directory containing the top-level `CMakeLists.txt`, run
`idf.py set-target esp32s3` only on first setup or an intentional target
change because it resets local configuration. Run `idf.py build`. For an
interrupted configuration use a fresh `-B build-check` directory consistently
for configure, build and flash. Diagnose the first actionable error and retry.
Check `project_description.json` for target and component paths. An extracted
project should resolve drivers locally. Verify partition fit and identify the
app image separately from a merged firmware image.

### PSRAM preflight for the Dashboard display

Before delivery or flashing, verify the application build directory selected
by `-B` (default `build/`). Repeat for each build offered to the user.

1. Check `project_description.json` for target `esp32s3` and `esp_psram`
   in `build_components`. Inspect generated `config/sdkconfig.h` for
   `CONFIG_SPIRAM`, `CONFIG_SPIRAM_MODE_OCT`, `CONFIG_SPIRAM_BOOT_INIT` and
   either `CONFIG_SPIRAM_USE_MALLOC` or `CONFIG_SPIRAM_USE_CAPS_ALLOC` set to 1.
2. In the IDF v5.4 application map, verify a linked address for
   `esp_psram_init`. Resolve missing evidence before recommending a flash.
   Fix dependency selection and effective configuration, reconfigure and
   rebuild in the same directory. Existing `sdkconfig` can override defaults.
3. On hardware, check boot logs for PSRAM detection and heap registration,
   then verify first paint and continued operation. If needed, inspect
   `heap_caps_get_free_size` and `heap_caps_get_largest_free_block` with
   `MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT` before display initialization.

**Observed boot loop:** SSD1677 detection succeeded, then
`ESP_ERROR_CHECK(sticky_display_init())` aborted with `ESP_ERR_NO_MEM` (0x101).
The reduced project omitted the explicit PSRAM dependency. The
[display adapter](../../../examples/esp-idf/dashboard/main/devices/sticky_display.cpp)
allocates two 96,000-byte external buffers (800 x 480 at 2 bits per pixel)
and a Canvas object. Check the external heap and fragmentation first, then
the Canvas allocation. Flash partition space does not measure available RAM.
Keep automatic panel detection intact while diagnosing this failure.

### Device checks

After a successful build and preflight, include the exact flash command in
the final reply even for build-only requests, unless the user asks to omit it.
Give the project directory, activation prerequisite and actual build directory.
Use `idf.py -B build-check -p PORT flash monitor` for a build in `build-check`,
or `idf.py -p PORT flash monitor` for the default build. Substitute the selected
port if known or explain how to replace PORT. Mention firmware replacement
and Ctrl+] to exit. Run the command only when flashing is authorized and the
target is clear. If asked to flash, perform the operation when possible.
Discover serial candidates with `python -m serial.tools.list_ports` in the
active IDF environment. Use COM ports on Windows, /dev/cu.* on macOS and
/dev/ttyUSB* or /dev/ttyACM* on Linux as applicable. Avoid guessing between
devices. Warn about changed partition layouts and offer backup before writes.
Use generated offsets. If the device is missing, check the USB data cable,
host access, port permissions and other monitors. See [Sticky basics](https://www.seeedstudio.com/sticky/docs/zh/device-guide/esp-basics/).

Check the requested behavior and relevant failure paths. For display work
record the detected panel, verify the physical image and test both variants
when available. For SD plus display, read a file then refresh. For sleep,
exercise wake and the next operation. Ask for a concrete observation if the
physical controls or screen are out of reach.

Report project location, how to build or run it, IDF version, artifact paths
and actual results. Distinguish compilation, flashing, boot logs and observed
device behavior. Attribute user observations and identify untested items.
Include the next actionable fix for any blocker. Redact credentials.
