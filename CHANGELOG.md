# Changes in NavAlm 6.2.0

NavAlm 6.2.0 adds the reviewed **Traditional Universal Plotting Sheet** as an alternative to automatic plotting.

- Fixed 60-NM compass radius with one-degree bearings, minute latitude ticks, three principal parallels/meridians and a correctly scaled curved longitude nomogram.
- Blank Letter/A4 sheets, optional longitude labels, northern/southern latitudes, vector PDF/SVG exports and 20-mm printer calibration marks.
- Thin orange-brown LOPs with open arrowheads; body name and UTC time follow opposite sides of each line.
- Selectable three-sight cocked-hat centroid, with matching numerical coordinates and residuals. Two sights intersect; larger sets retain least squares. Running fixes retain each sight's motion.
- Native UPS settings, web Fix controls, and `navalm-book --traditional-ups` blank exports. The automatic plot, native map overlays, detachment, zoom/pan and geographic exports remain available.

Choose **UPS settings** on the desktop Saved Sights / Fix tab, or **Plotting sheet** on the web Fix tab. Print at Actual size and check both calibration arms. See TRADITIONAL_UPS.md for scale conventions and CLI examples.

The centroid is a plotting convention, not an uncertainty estimate. Nearly parallel triangles are rejected; no least-squares ellipse is shown for a centroid.

# Changes in NavAlm 6.1.5

- Replace folded Ageton tables with direct top/bottom headings, two full degrees
  per page, half-minute rows, corner arrows and optional alternating shading.
- Use 100,000-scale logarithms throughout the tables, instructions and form.
  Values from earlier million-scale NavAlm editions must not be mixed with these.
- Adopt the approved pencil form with separate t magnitude/E-W fields, direct
  K/Z edge choices, named K~L rules and aligned seven-box arithmetic.
- Add complete northeast and southwest worked examples, usable with the blank
  form or a notebook. Show symbolic equations, substitutions and lookup edges.
- Update the independent reduction audit and published accuracy figures for the
  new scale. Interpolation improves spacing error; log rounding still remains.
- Share the content across PDF/LaTeX and desktop, web and command-line exports.

- Replace the coarse Moon correction components with independently generated
  Nautical Almanac style tables: altitude lookup above, HP lookup below,
  lower/upper-limb columns, row shading and explicit upper-limb subtraction.
- Include the approved instructions and worked examples. The Moon section
  covers refraction, parallax and augmented semidiameter at 1010 hPa and 10 C.
- The tables' 1,476 entries were checked against the 2024 reference (maximum
  difference 0.1 arcminute per component), with a separate forward-geometry
  audit. Both book export formats use the same tables and optional shading.

# Changes in NavAlm 6.1.4

- Replace the annual book's Ageton reduction instructions with the compact
  eight-step notebook algorithm from the supplied H.O. 211 reference.
- Put the algorithm first, adapt its scale to the existing 1,000,000 tables,
  explain x/c column entry and acute/obtuse K and Z in plain language, and
  include the K = 87°30′–92°30′ warning.
- Align worksheet step numbers and its K warning with the opening guide.
  Preserve the rounded table values, seven-digit form and 26-page section.
- Apply the same content to direct PDF and editable LaTeX output, across the
  native app, web interface and command-line builder.
- Pin the native planner test's Almanac date so the Moon preview check does not
  depend on the date the release is built.

# Changes in NavAlm 6.1.3

- Add a lower-right standard-atmosphere Hs-to-Ho lookup beside every Sun/Moon
  sight window, shared by native/web previews and exported PDFs.
- Use observed apparent altitude, 1010 hPa and 10°C; include signed refraction,
  lower-limb semidiameter (augmented for the Moon) and parallax. Print totals
  to 0.1 arcminute and an SD reference value for each alarm.
- Show the index/dip sequence and refer nonstandard conditions to the almanac's
  additional corrections. Flag uncertain refraction below 5°.

# Changes in NavAlm 6.1.2

- Make `make all` and plain `make` build the CLI/terminal/web program, book
  builder and native FLTK desktop. On macOS, refresh the application bundle too.
- Keep individual build targets available and exercise `make all` in Mac/Linux CI.

# Changes in NavAlm 6.1.1

- Make the custom UPS center latitude parallel a bold, dark line in Sight Planner previews and PDFs.

# Changes in NavAlm 6.1.0

- Add Sight Planner to native/web interfaces and the book-builder CLI: one to
  four dated Sun/Moon Hc-versus-LHA windows, azimuth curves and matching custom UPS.
- Export and preview vector Letter PDFs at 1.5 mm/NM, with time-specific Moon
  declination curves, blank longitude labels, ALAT-spaced meridians, a fixed
  longitude divider ruler and prominent five-/ten-NM ticks. No TeX needed.
- Transfer Almanac inputs, export a UPS alone, and validate physical scales,
  UTC interpolation, invalid-input handling and native/web generation paths.
- Document Fedora's additional TeX Live packages for optional annual-book LaTeX.

# Changes in NavAlm 6.0.0

- Add adjacent Occultations and Occultation UTC tabs between Lunars and Chrono.
- Predict local lunar stellar occultations from 8,881 bundled XEphem catalogue
  stars using NOVAS/DE440s topocentric geometry, proper motion and observer elevation.
- Sort by UTC, magnitude, most direct track or closest to grazing; filter direct
  and near-limb events, night/daylight and altitude; show D/R, bright/dark limb,
  position angle, contact rate, near misses and a schematic track. Export lists.
- Recover UTC minus watch from an actual timed contact at a fixed AP, with optional
  reaction delay, DUT1 and limb offset. Propagate user-assumed timing, limb/catalog
  and position uncertainty into seconds and equivalent longitude NM.
- Preserve raw inputs in .occ files, export reports, and prepare an explicitly
  reviewed Chrono comparison without silently changing a clock log or saved sights.
- Add matching `occultations` and `occultation` CLI commands. Use a smooth lunar
  sphere; terrain-dependent graze contacts and asteroid/planet occultations are
  outside this version's model. See OCCULTATIONS.md for validation and limits.

# Changes in NavAlm 5.8.1

- Add a command-line upper meridian transit lookup at the entered AP. Report
  UTC to milliseconds using the selected ephemeris, with optional local time
  and local-date search using fixed offsets or installed IANA time zones.

# Changes in NavAlm 5.8.0

- Saved Sights uses the same panel for the position fix chart or an altitude
  versus UTC plot for a short series of observations of one body.
- Fit a representative LOP from separately corrected sights at a common DR.
  Use the exact ephemeris to account for the changing altitude, show rejected
  points and fit scatter, and save the result with or without its source rows.
- Back up or restore the entire saved sight log, including representative LOPs.
  A restore validates the file before replacing an existing log.

# Changes in NavAlm 5.7.2

- Estimate index error from selected saved sights in the FLTK plotting tab.
- Compare altitude residuals with each saved correction and with zero index
  correction. Use each sight's saved DR and UTC, and report the median
  estimated correction to raw Hs, including artificial-horizon readings.
- Show per-sight results and scatter, with an exportable report. Saved sights,
  defaults, and existing fix plots are left intact.

# Changes in NavAlm 5.7.1

- Add daily rise, upper meridian passage and set times immediately below the
  Almanac altitude-correction notes in FLTK, web and console output.
- Use the entered DR/AP and the LMT date containing the lookup instant. LMT is
  UT1 plus east longitude / 15 hours (west subtracts), assuming UT1=UTC;
  it has no civil time-zone or daylight-saving adjustment.
- Evaluate moving-body coordinates at each trial epoch. Use sea-level,
  unobstructed-horizon rise/set conventions with standard refraction and the
  Sun/Moon upper limb; star/planet events use their centres.
- Retain two events when present in one LMT day, distinguish objects above or
  below the horizon all day, and show missing events or unavailable ephemeris
  coverage explicitly. Aries is a reference point and has no event row.
- Round event times to one minute; leave annual-book event tables unchanged.

# Changes in NavAlm 5.7.0

- Add Lunars immediately before Chrono in the native workbench, with raw limb
  distance, Near as the new-observation default, AP and original watch epoch.
- Recalculate full topocentric parallax/refraction/limb geometry while solving
  UTC minus watch. Synthetic altitudes never become position observations.
- Give each real altitude its own watch date/time and correction settings.
  Optionally fit position/time with two measured altitudes, retain alternative
  branches, and apply constant DR/current motion between shot epochs.
- Preserve raw inputs in `.lunar` profiles; export a detailed calculation audit,
  angle residuals and formal time uncertainty. Share the solver with the console.
- Prepare a reviewed lunar comparison in Chrono without automatically logging it.
  Starting manual/Chrono correction is applied once; derived UTC stays separate.
- Validate model limits and unsupported/underdetermined inputs; add independent
  Horizons geometry, forward/inverse and native callback checks.
- Correct stale engine-detail text after switching from Classic back to Precise.
- See LUNARS.md for workflow and model limits. Web lunar controls and annual
  lunar-distance pages are not included in this version.

# Changes in NavAlm 5.6.1

- Add a native Chrono scatter plot of watch-minus-UTC error over reference time,
  with a fitted drift line, excluded points and a selected-point highlight.
- Click a plot point to select its comparison row. Selecting an older row shows
  its series separately, without mixing clock resets into the current fit.
- Edit a comparison's reference/watch timestamps, source and note in the entry
  fields; Save changes retains its clock, series and exclusion state. Invalid
  edits leave the original comparison intact. Cancel edit discards field changes.
- Delete a selected comparison after confirmation, or retain it with Exclude.
  Plot/model updates and edits/deletions persist in the existing log format.
- Add focused native scatter/editing/deletion checks with synthetic comparisons.

# Changes in NavAlm 5.6.0

- Use NavAlm capitalization in the native workbench and detached window titles.
- Add a native Chrono tab before Annual book, with named watches/clocks and a
  persistent comparison log, manual WWV/other UTC references and computer UTC capture.
- Fit watch-minus-UTC offset and linear drift in seconds/day. Show measurement
  span and residual scatter; one comparison supports offset only.
- Preserve old comparisons across clock resets/new series, exclude/restore entries,
  and export the full comparison history to CSV.
- Optionally convert entered watch time to UTC before sight reduction. Saved sights
  retain their corrected UTC, original watch reading and applied correction;
  reopening them or changing the clock model does not apply a second correction.
- Provide separate watch date/time fields and a Use derived correction checkbox
  on Sight reduction; show watch time, correction and UTC on the worked sheet.
- Almanac and Planetarium handoffs retain UTC without watch correction. Chrono
  defaults off; enabling it for new manual sights leaves watch time blank.
- Add a CMake sanitizer option and native Altair/Arcturus IE stress regression. The reported
  5.5.0 crash was not reproduced in the instrumented build; no crash fix is claimed.
  See CHRONO.md for operation and model limits.

# Changes in NAVALM 5.5.0

- Restored a dedicated native Defaults tab and expanded browser Defaults with DR,
  eye height/dip, index error/arc, horizon/waterline, limb, atmosphere, reduction
  method and vessel/current motion. New users start with Sea horizon.
- Load saved DR into Sight, Almanac and Planetarium at startup. Add explicit
  saved/current sight DR controls, with per-page edits and UTC preserved.
- Add Almanac-to-Sight handoff for bodies/stars, retaining fractional UTC, DR,
  correction defaults and reduction method, with blank Hs and no automatic save.
- Add native sky zoom (buttons, wheel and +/−), drag panning, Centre selected and
  All sky/0. Views reach 4.5×, roughly 5% of the original sky area, and survive
  detach, full-screen and reattachment.
- Add Bowditch short-horizon dip using eye height and distance to the waterline,
  with standard terrestrial refraction. It replaces ordinary dip. Persist the
  distance through native/browser/CLI defaults, saved sights and HTTP reductions.
- Retain FLTK 1.3.8/X11 compatibility and use three-part versions from 5.5.0.
  See DEFAULTS.md for behavior, units and the short-horizon formula source.

# Changes in NAVALM 5.4.1

- Fixed native desktop builds with Slackware 15.0 FLTK 1.3.8 by isolating X11's
  `None` macro and preferring system FLTK on Linux over stale local libraries.
  No SlackBuild or system package patch is needed.
- Preserved macOS's private FLTK preference and explicit `FLTK_CONFIG` overrides.
- Added Linux build and native callback coverage for system FLTK 1.3.8 alongside
  the pinned FLTK 1.4.5 configuration.

# Changes in NAVALM 5.4

- Released the portable Windows x64 ZIP with updated instructions and checksums.
  The user reported successful Windows testing of 5.4 on 28 October 2026.
- Added Ubuntu CI to build the CLI, web interface, book generator and FLTK app,
  exercise shared calculations and HTTP endpoints, and run native GUI callbacks
  under a virtual X11 display. All checks passed on Ubuntu 24.04 on 28 October
  2026. See LINUX.md for build and validation details.
- Added independent constellation-line, constellation-name and supporting-star
  toggles in both planetariums. Offline XEphem figures cover all 88 constellations;
  712 supporting stars complete the shapes without changing the 58-star sight
  catalogue or planner. Navigation-star details now show constellation membership.
- Fixed dark FLTK planet labels by restoring the object colour before drawing text.
- Added a detachable, resizable FLTK sky window with synchronized controls,
  full-screen/F11 and Esc to leave full screen, reattachment, and sight handoff.
  Browser Expand sky / Full screen controls and SVG exports use the same layers.
- Extended shared-engine, horizon-clipping, real HTTP, browser and native callback
  checks. The astronomy calculations, CLI and web entry points remain available.

# Changes in NAVALM 5.3

- Added the Sun, Moon, Mercury, Venus, Mars, Jupiter and Saturn to the native
  and browser planetarium, with distinct symbols, coordinates, persistent body
  labels and handoff to the matching sight form. Solar-system bodies are shown
  independently of the star filters; suggested star sets remain star-only.
  Positions use the existing almanac's geocentric geometric Hc convention.

# Changes in NAVALM 5.2

- Added a per-sight **Reduce at DR (no whole-degree LHA)** checkbox in the
  native and browser interfaces, plus CLI `--at-dr` / `--ho229` switches. Direct
  spherical reduction preserves full DR latitude/longitude and fractional LHA;
  Hc and intercept still round to 0.1 arcminute/NM. Saved observations retain
  their method, and fixes/plots use each sight's corresponding AP or DR.
  Existing observations and unchecked forms retain the HO 229 workflow.
- Added Planetarium before Annual book in the FLTK and browser interfaces:
  a 58-star sky chart, UTC/DR and altitude/magnitude filters, three/four-star
  bearing-spread planning, next morning/evening Sun -8 degree times, and a
  selected-star handoff to a new sight. The browser also exports sky SVGs.
  Shared C tests cover both astronomy engines, coordinate conversion, polar
  cases and selection; HTTP and browser tests cover input and error handling.
- Unified application, browser, macOS and Windows version labels at 5.2
  (numeric platform metadata 5.2.0).
- Added Annual book as the final browser tab, with selectable sections,
  PDF/LaTeX output, shading, background progress, home-folder exports and downloads.
- Rewrote Ageton guidance in plain language with traditional t, K, K~L, Hc
  and elevated-pole Z rules, explicit x/c-side lookups, and a pencil form with
  seven writing boxes per logarithm, vertically stacked pencil arithmetic and
  companion lookups beside their angles. Plain table-angle labels distinguish
  the initial lookup from final K/Z, with an explicit t >90 exception and example.
  The section is now 26 pages. Separate
  STOP/CAUTION checks cover singular and sensitive lookups; independent tests
  execute the printed rules and target danger-zone boundaries.
- Combined rear GHA increments and v/d corrections on one page per elapsed
  minute, including a seconds-adjustment table and a worked GHA example. Rate
  magnitudes remain 0.0–30.5 in 0.1 arcminute/hour steps; correction components
  print to 0.1 arcminute, with explicit half-up rounding.
- Made exact half-step GHA increment rounding deterministic, avoiding binary
  floating-point ties that could round some printed entries downward.
- Extended optional row shading to increments, rate/altitude corrections and
  compact Ageton tables, using the same checkbox and gray level.
- Moved Annual book to the final desktop tab and increased optional hourly-row
  shading slightly to 8% gray.
- Added optional alternating light-gray hourly-row shading to the annual book,
  selectable by checkbox or `--shade-rows`, for both PDF and LaTeX exports.
- Added a selectable annual PDF practice-book builder in a new FLTK Annual book
  tab and separate `navalm-book` command, preserving existing CLI/web entry points.
- Added optional standalone LaTeX source export with Latin Modern fonts and the
  same compact page geometry. Compile separately with TeX; direct PDF export
  continues to need no TeX installation.
- Added hourly three-day spreads, navigational stars, Greenwich events,
  increments/rates, correction components and an optional calculator guide.
- Added an independently generated compact Ageton variant: half-minute rows,
  1,000,000 log scale, sign/branch worksheet and worked checks in 26 pages.
- Put refraction/dip/parallax corrections at the front and minute/second
  Increments and Corrections at the back with a worked GHA example. Separate
  day and hour columns remove slash-prefixed hours.
- Typeset aligned numeric columns with larger tabular figures and measured prose
  wrapping. Altitude correction components share one page; minute pages keep all
  elapsed-time lookups together. Added month/section bookmarks and an index.
- Native generation reserves the shared engine, shows progress/cancellation and
  installs the completed PDF atomically. It requires no external TeX installation.

This is not a complete standard Nautical Almanac. Actual NAO Concise tables,
complete combined Moon limb corrections and other official-book sections remain
unfinished. See ANNUAL.md for conventions, numerical audit and validation limits.

# Changes in NAVALM 5.0

Released 21 October 2026.

- Added a native FLTK workbench with almanac and hourly tables, worked sight
  reductions, saved-sight editing, stationary/running fixes, and engine setup.
  The CLI, ncurses terminal interface and `-d` browser interface remain available
  and share the existing C astronomy and sight-reduction engines.
- Matched the browser's universal plotting sheet in the native view: assumed
  positions, intercept arrows, LOPs, running advances, grid, compass rose and
  enlarged cocked hat. Added detachable/reattachable plotting, anchored zoom,
  pan, Fit, layer visibility and opacity controls.
- Added transparent SVG and geographic GeoJSON vector exports for chart overlays.
- Added an offline Natural Earth land/coastline underlay, a cancellable world-map
  downloader, WGS84 land-shapefile loading and OpenCPN coastline import. This
  provides geographic context; it does not display chart depths, hazards or ENC
  symbols, and it is not a complete OpenCPN chart catalogue/downloader.
- Native DR and Hs fields display degrees SPACE decimal minutes, with decimal
  degrees also accepted. New DR fields remain blank without saved defaults;
  explicitly entered latitude 0, longitude 0 is still valid.
- Invalid stored inputs, below-horizon reductions and parallel/no-solution LOPs
  return recoverable errors. Correcting the inputs allows another calculation.
- Fixed a Windows coastline-rendering overflow: broad map views could exceed
  FLTK's 20-contour buffer. The replacement fill preserves islands and holes
  without that buffer. Added local Windows diagnostic logging.
- Added a portable Windows 10/11 x64 executable with FLTK/C++ support linked
  statically and the JPL DE440s ephemeris and world map embedded. First launch
  shows progress while extracting bundled data; no download is required.
  Windows system DLLs are still used. Keep `.local/` beside the executable to
  preserve saved sights and settings when updating or moving the program.

Validation: shared core, input, stationary/running fix, map, web/native vector
parity, CLI and live web API checks passed on macOS. Native callbacks, map
installation/cancellation, OpenCPN import and plotting were exercised on macOS;
map/input regressions also passed AddressSanitizer and UndefinedBehaviorSanitizer.
The Windows x64 PE, system-DLL imports and exact embedded data were inspected.
The user subsequently retested the updated Windows release and reported that it
seemed fine. That user runtime evidence supplements the cross-build checks; the
Windows download remains unsigned.

# Changes in NAVALM 4.2

- Added a universal plotting sheet to browser fixes, showing each sight's
  assumed position, intercept, azimuth, perpendicular LOP, running-fix
  advance, and a magnified cocked hat for three nonparallel lines.
- Fixed duplicate displayed sight rows after editing: superseded list
  requests can no longer append their rows to a newer refresh. Saving an
  edit starts only one list refresh. Stored records were not duplicated.
- Plot geometry uses the fix solver's longitude scale, adaptive grid
  intervals near the poles, and the inset's actual magnification.
- Added `make check-plot` and `make check-list` regression checks.
- `v4.1a` preserves the plotting-sheet source before the display fix.

# Changes in NAVALM 4.1

- ICE F7-style paper-fix almanac in the browser and terminal: GHA, Dec,
  Hc, Zn, refraction, semidiameter, parallax in altitude, and correction sum.
- Uses the exact DR from Setup and current UTC time, with editable date
  and time and a Now control. Shows the selected body, a supplementary
  Sun when Hc is at least −12°, and GHA Aries.
- Standard-atmosphere correction estimates follow ICE's lower-limb
  conventions for Sun/Moon. Dip and index error remain separate.
- Existing detailed almanac data remains available; P toggles the
  terminal view. Sight-reduction calculations and astronomy engines are
  unchanged.
- Added `make check-paper` with the supplied 1988 ICE Sun/Aries example,
  Moon and star checks, horizon limits, and invalid inputs. The example
  matches at displayed precision except ΔT: 56.2 s versus ICE's 56.1 s.

# Changes in NAVALM 4.0p

The precision branch. NAVALM now carries two astronomy engines and lets
you choose between them at run time.

- **New precise engine:** NOVAS C3.1, from the U.S. Naval Observatory,
  reading JPL's DE440s planetary and lunar ephemeris. NOVAS supplies the
  IAU 2000A nutation, IAU 2006 precession, light-time iteration,
  aberration and gravitational deflection; DE440s supplies the positions
  as the Chebyshev polynomials JPL published.
- **The XEphem engine is still here** and still selectable, as
  `--engine classic`. It needs no data file and has no date limit, so it
  remains the fallback outside 1849-2150 and on installations that cannot
  carry 30 MB of coefficients.
- `--engine precise | classic` and `--ephemeris PATH` work with any
  command. `-v` reports the active engine, the ephemeris file it opened
  and the dates it covers.
- **New `tools/mkde440`:** repacks JPL's SPK kernel into the flat file
  NAVALM reads, copying the coefficients verbatim. `make ephem-fetch`
  downloads de440s.bsp; `make ephem` repacks it. Neither file is in the
  repository.
- **New `make classic-only`:** builds without NOVAS or the ephemeris at
  all, for targets that cannot carry the data file.
- **New `tools/engine_diff.py`:** runs both engines over the same dates
  and reports the differences in arcminutes.
- Missing or out-of-range ephemeris data is now reported with a message
  naming the span and the way out, instead of exiting silently.
- The two engines agree to about 0.01 arcminute, so printed tables are
  essentially unchanged. The precise engine was checked against Skyfield
  (0.0005 arcsecond worst case, 1900-2149) and its repacked coefficients
  against jplephem (0.24 mm). USNO's own checkout program, built from the
  vendored NOVAS sources, reproduces the USNO reference output digit for
  digit. See VALIDATION.md.
- Licensing is unchanged: NAVALM stays MIT. NOVAS is public-domain USNO
  work and DE440s is public-domain JPL data; neither imposes conditions.
  Both are credited in THIRD_PARTY_NOTICES.md.

# Changes in NAVALM 3.3c

- Publication review: AIR declination now repeats the hemisphere when it
  changes across the equator, and changes to `air_daily.inc` trigger a rebuild.
- Every stored sight now has an edit button. In the web interface the
  Sights list carries "edit" beside "delete"; it opens the sight on the
  Sight tab with every field filled in, including the ones that normally
  come from Setup, so changing one thing (sea to artificial horizon, say)
  no longer means retyping the shot. Saving updates that sight in place
  rather than adding another, and Cancel edit backs out.
- The Sight tab gained a "This sight's settings" block holding index error
  and arc, horizon, height of eye and units, temperature, pressure, DR,
  and course/speed/set/drift. It starts from the Setup defaults and
  belongs to that sight alone; editing it never changes Setup. It is
  collapsed for a new sight and open while editing.
- The terminal interface gained the same thing: E on the LOPs screen opens
  that LOP in the sight screen, titled "editing LOP n", where S updates it
  in place instead of saving a new one.
- The active-DR line on the Sight tab now shows the sight's own DR when it
  has one, and says whether it came from the sight or from Setup.

# Changes in NAVALM 3.2c

- Right ascension is now shown as degrees, minutes and seconds
  (DDD MM SS.s) instead of decimal degrees, in the CLI one-body and star
  lookups, in the terminal interface almanac screen, and in the web
  almanac lookup.
- The terminal interface and the web almanac lookup now show RA at all;
  previously only the CLI printed it. /api/almanac gained an "ra" field
  in decimal degrees for anything driving the server directly.

# Changes in NAVALM 3.1c

- The web AIR table is now laid out like the printed Air Almanac daily
  pages: separate GREENWICH A.M. and P.M. pages at ten-minute steps, Sun
  and Aries GHA to 0.1', planets and Moon to 1', declination degrees and
  the hemisphere repeated on the hour and whenever they change, an
  unchanged value shown as a dot, and a page heading of the form
  "(DAY 001) GREENWICH A. M. 2026 JANUARY 1 (THURSDAY)".
- Planet columns follow the printed rule: a planet closer than 20 degrees
  of elongation is omitted and the "TOO CLOSE TO THE SUN FOR OBSERVATION"
  note appears. Where all four navigational planets qualify, all four are
  shown, with a note that the printed pages carry three.
- Column headings carry the planet magnitude, as the printed pages do.
- Both daily tables now open on the Almanac tab. Neither button opens a
  new tab by itself; each rendered table ends with an explicit link to a
  printable standalone page, and that link is the only thing that opens a
  new tab.
- New endpoint GET /daily/air?y=&mo=&d= returns the printable Air Almanac
  page; /daily/naval is unchanged.
- Single-body lookups return to degrees and hundredths of a minute
  (DDD MM.mm) in the terminal interface, in the CLI one-body output, and
  in the web Almanac lookup. Printed-style daily tables stay at tenths,
  matching the almanac pages themselves.
- NavAlmanac gained elongation and magnitude fields to support the planet
  selection above.

# Changes in NAVALM 3.0c

- Replace the NAV89/NAV48/NAV50-derived astronomy engine and its lunar,
  planetary, and star data with XEphem's libastro and SKY2000-derived
  navigation-star records.
- Use the MIT license for current NAVALM contributions; preserve
  XEphem's MIT license and original source credits.
- Add an explicit informational-use warning, no-warranty disclaimer,
  acceptance language, and assumption of risk and liability, subject to
  applicable law.
- Update both READMEs, source licensing references, browser and terminal
  notices, and the provenance and third-party documentation.
- Correct Atria to Alpha Trianguli Australis and Suhail to Lambda Velorum
  after finding ambiguous common-name matches in the uploaded catalog.
- Preserve the 3.0c version designation of the supplied source.
- Remove compiled objects from the published source tree.

Earlier versions and the v2.8g release retain their historical
provenance and applicable permissions; this license transition is not
retroactive. See PROVENANCE.md. Validation is recorded in VALIDATION.md.
