# Annual practice almanac

The **Annual book** tab builds a PDF for a chosen Gregorian year with independently
selectable Sun/Moon, planets, stars, Greenwich events, increments, altitude
corrections (including combined Moon limb tables), a calculator reduction guide and compact Ageton tables.
The calculator guide and Ageton can be included together, independently, or omitted.

This is an unfinished practice edition, not a substitute for the official
Nautical Almanac. Actual NAO Concise lookup tables,
Polaris corrections, eclipses, star charts and standard-time maps
are not implemented. The calculator guide is explicitly labelled as NAVALM's
own formulas. Use the official publication and authorized charts for navigation;
see [SAFETY.md](SAFETY.md).

## Build and use

```sh
make desktop                 # existing FLTK workbench, now with Annual book tab
make navalm-book             # separate command-line PDF builder, no FLTK required
./navalm-book --year 2027 --output NAVALM-2027-practice.pdf
./navalm-book --ageton-only --output Ageton-practice.pdf
./navalm-book --help
make check-book
```

The CMake targets are `navalm-desktop`, `navalm-book` and `annual-book-check`.
The browser interface also has an **Annual book** tab at the end of its tabs:

```sh
make                         # builds navalm and the companion navalm-book
./navalm -d
```

Choose a year, sections, row shading and PDF or LaTeX source, then select
**Generate book**. Each export is saved in a new private folder under the home
directory of the user running the server, for example
`~/NAVALM-2026-Ab12Cd/NAVALM-2026.pdf`. The page shows progress, the full saved
path, and a download link. Existing books are preserved. The link serves the
latest completed export in the current server session; older files remain on
disk. Reloading the page reconnects to the current job. With a remote browser,
the saved folder is on the server; **Download** also copies the file to the
browser's normal download location.

Keep `navalm-book` beside `navalm` when moving the web installation. The server
executes that companion directly, with no shell, in a separate process so sight
calculations remain responsive. It uses the server's `--engine` and
`--ephemeris` settings. PDF generation needs no TeX installation; LaTeX output
is editable source to compile separately. Only one book can run at a time.

`make check-web-book` exercises real HTTP generation and downloads with an
isolated home directory, including error recovery and concurrent almanac use.
It requires Python 3 and the usual `ephem/de440s.nav` file.

The original `navalm` CLI, terminal and `-d` web interfaces retain their existing
entry points. Annual generation calls the shared C astronomy engine; it does not
replace its calculations. The desktop reserves that engine and disables other
calculation controls while the export worker runs. Progress and cancellation are
available. A complete PDF is written to an adjacent temporary file and then
replaces the destination; calculation errors and cancellation preserve an existing
file. The output directory must already exist and be writable.

`--engine precise|classic` and `--ephemeris FILE` select the CLI builder's engine.
The precise engine must cover the entire year and the following January 1.
Years 1600–2200 are accepted, with Classic available outside the installed JPL
coverage. Standalone Ageton books do not need ephemeris data.

## Optional LaTeX export

The desktop also offers **Export LaTeX source…**. It uses the selected year and
sections, the same calculated data and page geometry, and Latin Modern fonts.
The result is a standalone editable `.tex` file; NAVALM does not run a compiler.
The direct PDF option remains self-contained.

```sh
./navalm-book --year 2027 --format latex --output main.tex
pdflatex -interaction=nonstopmode -halt-on-error main.tex
pdflatex -interaction=nonstopmode -halt-on-error main.tex
```

Compile twice for bookmarks. A TeX distribution must provide `fontenc`, `lmodern`,
`xcolor`, `geometry` and `hyperref` (normally included in TeX Live/MiKTeX). The source uses
positioned text and rules to preserve the compact tables; it is not a separate
flowing-table redesign. Font sizes, labels and the preamble are editable, but
regenerating overwrites source edits. Latin Modern advances are measured for
wrapping and column alignment; no font programs are bundled with NAVALM.

For Fedora missing-package or missing-font errors, see the
[LaTeX dependency troubleshooting in the README](README.md#fedora-latex-pdf-dependencies).
The reported Fedora package set there is for the daily-table export; annual-book
LaTeX also needs the packages listed above. The built-in PDF exporter does not
need any of these TeX packages.

The revised 2027 LaTeX comparison was compiled with pdfLaTeX.
The complete current export has 361 pages, with embedded fonts in compiled LaTeX.
Representative page styles were rendered for visual inspection. Both export
formats are covered by generator and native-worker checks.

## Page design and conventions

The built-in PDF writer produces vector text and rules on 7 × 10 inch pages.
It requires no TeX installation, browser, PDF printer or downloaded fonts on the
user's machine. Standard PDF Times fonts provide tabular digits; prose wraps by
measured font advances, rather than a fixed character count. Text is checked
against printable margins. PDF viewers supply their standard font equivalents.

Three-day daily spreads follow the familiar division of Aries/planets/stars
and Sun/Moon/events, with separate day and UTC-hour columns. Columns expand
when neighbouring sections are omitted. The **Alternate row shading** checkbox
adds a subtle 8% gray background to every other row in Aries/planet, Sun/Moon,
increments, hourly-rate corrections, dip, refraction, Moon limb and compact Ageton
tables, in either export format. Hourly shading starts afresh each day; reference
shading starts afresh in each table block. Bands stay within each table, leaving
instructions and worksheets clear. Leave it unchecked for plain white pages; the CLI equivalent
is `--shade-rows`. Refraction and dip are at the
front; the minute/second **Increments and Corrections** tables are at the back,
with a worked GHA example.
One combined page per elapsed minute puts GHA increments (all 60 seconds),
v/d corrections and a small seconds-adjustment table together. The 60-page
section retains rate magnitudes 0.0–30.5 arcminutes/hour in **0.1 steps**.
Read the whole-minute correction beside the rate, add the seconds component
(interpolating the small table in rate and seconds), round the sum to 0.1
arcminute, then apply the original v/d sign. For declination, omit the GHA
increment. Correction components print to **0.1 arcminute** with half-up rounding.
Rounding the components separately can affect the last digit; before final
rounding, the component rounding and seconds interpolation can together differ
from the unrounded calculation by up to 0.1 arcminute.
The seconds table includes 60s as an interpolation endpoint, not another minute.
The unrounded correction is rate * (60 * minute + seconds) / 3600. GHA increments
also use explicit half-up rounding so exact half-step entries are consistent.
The dip and refraction components share one front page. Three combined Moon
correction pages follow the increments/corrections section at the back.
A complete 2027 preview is
**361 pages**: 2 introductory, 244 daily, 60 increments/corrections, 1 front reference,
3 Moon corrections, 1 calculator guide, 49 Ageton, and 1 section index. PDF bookmarks identify months
and reference sections. Leap years and the final partial daily group are handled.

* UTC whole-hour apparent geocentric coordinates, rounded to 0.1 arcminute.
  DUT1 is assumed zero; future Earth rotation and leap seconds are uncertain.
* Degrees SPACE decimal minutes, with N/S repeated on every declination.
  East longitude is positive; LHA = GHA + east longitude, modulo 360.
* Signed hourly v relative to 15 degrees/hour for Sun/planets and 14 degrees
  19 minutes/hour for Moon. Signed d is the change in north-positive declination.
* Planet v/d use 12–13 UTC. Planet SHA uses middle-date noon; Greenwich transit
  is interpolated from hourly GHA. Star SHA/declination use middle-date 00 UTC.
* Event times use Greenwich longitude, sea level, 34 arcminutes of refraction,
  and the body's HP/SD; twilight is at solar center altitudes −6/−12 degrees.
  Hourly ephemerides are interpolated in the crossing search. These are approximate
  Greenwich times, not a general longitude-adjustment algorithm. `--` means no
  crossing in that UTC day.
* Front altitude tables supply individual dip/refraction components. The back
  Moon section combines limb corrections, including topocentric SD augmentation.

## Combined Moon altitude corrections

The **Dip, refraction and Moon limb tables** selection includes the front reference
and the three-page Moon section. The two table pages cover apparent limb altitude
0 through 89 degrees 50 minutes in 10-arcminute rows. Read the first correction
by altitude, then the second by HP in the same five-degree column. HP rows run
54.0–61.5 arcminutes in 0.3-arcminute steps, with separate L/U columns. Interpolate
the first correction in altitude and the second in HP. Add both entries to Ha;
for the upper limb, then subtract 30.0 arcminutes. Do not add SD/parallax again.
The third page gives instructions, stacked pencil examples and model assumptions.

These are independently computed tables in the familiar lookup format, not an
exact official facsimile. Apparent-limb refraction uses the updated Bennett form
`1.002 / tan(Ha + 7.32 / (Ha + 4.32))` in arcminutes (angles in degrees), at
1010 hPa and 10 C. The combined geometry is
`60 asin((0.9982 cos(Ha - R/60) +/- 0.2724) sin(HP/60)) - R` in arcminutes,
where inverse sine returns degrees and +/- means lower/upper limb. This treats
the limb as a tangent to a circular Moon and includes SD augmentation with
parallax. The mean terrestrial radius factor does not model observer-specific
latitude/azimuth spheroid effects. Nonstandard refraction corrections stay separate.

The approved proof was checked against [2024 Bowditch, Vol. II, Appendix E,
pages xxxiv–xxxv](https://thenauticalalmanac.com/2024_Bowditch-_American_Practical_Navigator/Volume_2/10_Volume_2_Appendices/Appendices.pdf):
all 1,476 regenerated entries differ by at most 0.1 arcminute per component.
`make check-book` independently forward-observes a geocentric Moon vector for
1,627,102 valid cases, covering both limbs. On that grid the printed/interpolated
total differs from the unrounded model by at most 0.2607 arcminute. This sampled
bound excludes atmospheric uncertainty and full spheroid effects. Rendering and
cell comparisons against the approved PDF check both export formats.
The reviewed values are preserved in `tests/data/moon-corrections-proof.csv`;
`python3 tools/check-moon-pdf.py native.pdf compiled-latex.pdf` checks all exported
cells against that fixture (requires `pdfplumber`).

## Ageton tables and pencil reduction

The optional section occupies **49 pages**: an eight-step notebook algorithm,
a blank pencil form, two full worked reductions and 45 table pages. A standalone
booklet adds two introduction pages and a section index (**52 pages total**).

Each table page contains two full degrees, with entries at **0.5 arcminute**
intervals. Acute angles use the degree heading at the top and minutes at the
left. Obtuse angles use the supplementary degree heading below and minutes at
the right. Corner arrows show the reading direction. Add the side minutes to
the column minutes. **A stays A and B stays B** at either edge; angles above
45 degrees no longer require the opposite-letter complementary lookup.

The scale is **100,000**, matching the supplied direct-heading table example:

```
A(x) = -100,000 log10(abs(sin x))
B(x) = -100,000 log10(abs(cos x))
```

Entries are rounded integers; **do not mix them with the million-scale tables
in NavAlm 6.1.4 or earlier**. The form retains seven writing boxes for every
logarithm, with operands/results stacked for pencil arithmetic and companion
B lookups beside R and Hc. Prepared inputs are assumed: correct Hs to Ho and
prepare declination/LHA before reducing the sight.

Use traditional **t, K, K~L, Hc and Z**. Record the magnitude of t and its E/W
name separately. K has declination's N/S name: read it from the top if t is
acute and directly from the bottom if t is obtuse. For K~L, subtract the smaller
magnitude from the larger for matching N/S names; add for contrary names.
K~L is nonnegative and below 90 degrees for an above-horizon body.

Read Z from the top only if K and L have the same name and K exceeds L;
otherwise read it from the bottom. Z is from the elevated pole, north at north
latitude and south at south latitude. Zn is clockwise from true north. The
form's 15,051 threshold chooses a steadier A or B inverse; it does not change
the A/B column names. The northeast example uses an obtuse K read from the
bottom. The southwest example uses contrary K/L names and Z read from the
bottom. Both follow the blank form's eight steps and show the symbolic equation,
numerical substitution and lookup edge. They also work as notebook exercises.

Avoid K from **87 degrees 30 minutes through 92 degrees 30 minutes**. Use
another method for t = 0/90/180, declination below 0.5 minute, R above 87,
Hc outside 5-85, K~L at least 90, or a required INF/negative log. Cross-check
lookups within 3 degrees of 0/90/180. Half-minute grid spacing is not a bound
on final altitude error. Interpolation removes most grid-spacing error, but
rounded logarithms still limit accuracy.

`make check-book` compares calculations using the printed, rounded integers
against independent spherical trigonometry. Seed 2112027; 200,000 cases per
solar-range and full-sky domain, each repeated with nearest-row and interpolated
lookups. Solar-range: latitude +/-70, declination +/-30; full-sky: latitude and
declination +/-89; both use LHA 0-360. The B-alternative worksheet audit sampled
maximum Hc errors of **1.329 minutes nearest** and **0.947 minute interpolated**;
interpolated median errors were 0.022-0.027 minute and 99th percentiles about
0.25 minute. Maximum Zn errors were 13.012 minutes nearest and 5.961 minutes
interpolated. The audit deliberately includes caution cases and reports them
separately. These are sample results, not universal guarantees.

An all-A notebook path is audited separately: outside the caution angles and
K warning band its sampled maximum Hc errors were 3.513 minutes nearest and
1.673 minutes interpolated. The documented B alternatives improve that rounding
sensitivity. A further 6,336 boundary cases include 1,876 usable reductions and
4,460 stops; sampled maxima were 0.921 minute Hc and 4.172 minutes Zn. A required
printed INF remains a stop even if software could evaluate a limiting value.

## Validation status and source conventions

The macOS native export worker and control restoration, core reductions,
and the existing desktop checks were exercised. Generator cancellation and atomic
file replacement passed automated checks. Whole-year and leap-year PDFs
were generated; representative page styles were rendered and visually checked,
and printable text bounds were checked across the full preview. The Windows
cross-build is a compilation check, not proof that this new feature runs on Windows.
The 5.2 release includes this practice-book generator; it remains incomplete
compared with the official Nautical Almanac.

The familiar three-day organization was studied from the [1981 USCG examination
reference](https://www.dco.uscg.mil/Portals/9/NMC/pdfs/examinations/10_1981_nautical_almanac.pdf)
and a [public mirror](https://lapware.org/files/forDownload/nmc-10-1981-nautical-almanac.pdf).
[USNO's current description](https://aa.usno.navy.mil/publications/na) identifies
the official publication's contents. Its [history](https://aa.usno.navy.mil/publications/na_history)
places introduction of NAO Concise tables in 1989, so the 1981 reference does not
establish the modern concise section. [Ageton's divided-triangle functions](https://www.siranah.de/html/sail040u.htm)
provided mathematical background. Tables, instructions and worksheet here are
independently generated; no scanned pages or publisher explanatory text are embedded.
