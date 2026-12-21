# reTerminal Sticky development

Start with the user's goal. Work in their language and match their experience.
For a simple idea, choose sensible defaults and implement a working first version.
For an existing project, respect its architecture, local changes and toolchain.
Ask only about choices that materially affect the result or require permission.

For firmware creation, setup, builds, device work or debugging, read the
[Sticky ESP-IDF development skill](.agents/skills/sticky-idf-development/SKILL.md).
If your tool does not discover skills, read the linked Markdown directly.
The board examples and drivers are in this repository. No global skill installation is needed.

## Choose the right starting point

Target ESP32-S3 with ESP-IDF v5.4 for new standalone firmware. Flashing replaces
the running firmware. If the user wants to keep it or requests a `.stickyapp`,
explain that this workflow builds standalone firmware and excludes package creation.

| Goal | Reference |
| --- | --- |
| Build an interactive application | [Dashboard](examples/esp-idf/dashboard/README.md) for device wrappers, Canvas and events |
| Use or troubleshoot one peripheral | [Peripherals](examples/esp-idf/peripherals/README.md) and its `demo_*` pairs |
| Extract a project or inspect drivers | [ESP-IDF guide](examples/esp-idf/README.md) and [shared components](examples/esp-idf/components/) |
| Check wiring or mechanics | [Hardware](hardware/README.md), [schematic](hardware/schematics/reTerminal_Sticky_Schematic_diagram_260609.pdf) and the example's `main/pin_config.h` |
| Restore factory firmware | [Release images and offsets](firmware/README.md) for the selected version |

## Apply the user's design

- The user decides what the product does, how it looks and how it responds.
  Use example behavior only to fill gaps. New applications may use a single
  screen, different controls, their own event model or no display at all.
- Reuse the board code and drivers needed by the application. Preserve electrical
  constraints, resource ownership and error handling. For display applications,
  keep automatic SSD1677/SSD2677 support in one image. Keep routine UI work
  out of the [panel driver](examples/esp-idf/components/seeed_epaper/).
- Inspect the working tree when available. Create a separate project for a new
  app. Modify an official example in place only when that is the requested task.
  Keep private paths, credentials and build artifacts out of tracked source.

## Check the first-use experience

- Follow the skill even when your client does not load it automatically.
  For a fresh computer check the host, prerequisites and physical project
  path before installation. Never assume a local SDK alias or serial port.
- Check first paint, missing sensors, input during refresh and recovery.
  For battery displays, distinguish raw state of charge (SOC), the displayed
  percentage, external power, and charge completion. See the display helper
  linked in the skill.
  For clocks preserve valid RTC time and verify any initialization by readback.
- Keep one owner for each bus and shared interrupt service. Verify SD and
  display together if both are used. Check wake and the first action after it.

## Work within the requested scope

- Reuse a working environment. Before downloading or installing a missing SDK,
  toolchain or prerequisite, obtain approval for the components and destinations
  following the skill. Prefer a suitable non-system drive on Windows.
- Build affected projects. Changes to repository-wide shared drivers warrant
  building both official examples. Report evidence and any remaining gaps.
- For projects using the Dashboard display, run the skill's PSRAM preflight
  on the exact build directory before delivery or flashing. A successful
  build and panel detection can still precede framebuffer allocation failure.
- After a successful firmware build, include a ready-to-run flash and monitor
  command in the reply, even when asked to stop before flashing. Specify the
  project directory, actual build directory and port placeholder if unknown.
- Flash only with authorization. Resolve ambiguous device selection first.
  Full-chip erase requires explicit permission. A build request alone authorizes
  neither device writes nor publication.
