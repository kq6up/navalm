NavAlm 6.1.0 adds **Sight Planner**: print a day’s Sun or Moon sight windows and a matching custom Universal Plotting Sheet for fast reduction with dividers.

- Choose date, body, ALAT, window-centre longitude and one to four UTC alarms.
- Preview pages and export a vector PDF in the native or web interface; the `navalm-book --sight-pack` command also generates packs. No TeX installation needed.
- Read Hc from LHA, measure the corrected Ho–Hc difference vertically, and transfer the divider opening directly to the UPS at 1.5 mm/NM.
- Custom UPS with latitude labels, blank whole-degree longitude labels, meridians spaced for ALAT, a fixed longitude ruler, and longer five-/ten-NM ticks. UPS-only export included.
- Moon windows include UTC-specific Hc curves when changing declination matters; use them within the printed ±2m30s time interval.
- Almanac input transfer, physical printer-check rulers, documentation and cross-platform regression checks.
- README includes the Fedora TeX Live package list contributed by K for optional annual-book LaTeX compilation.

Downloads: macOS arm64 application and portable Windows x64 ZIP with embedded ephemeris and coastline data. Linux users can build from source. The Mac package is ad-hoc signed, not Apple-notarized; see DESKTOP.md for the documented first-launch procedure.

See SIGHT_PLANNER.md for the paper workflow and limits. Print at Actual Size / 100% and measure the 50 mm check ruler. Existing almanac, sight reduction, saved sights, Chrono, lunar/occultation time recovery and annual-book tools remain available.
