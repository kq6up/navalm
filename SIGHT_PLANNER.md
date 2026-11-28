# Sight Planner

Print a short set of Sun or Moon sight windows and a matching custom Universal
Plotting Sheet (UPS). Choose one UTC date, one body, an assumed latitude (ALAT),
a reference longitude to centre the windows, and one to four UTC alarm times.
The native **Sight Planner** tab has an on-screen page preview and **Print Sight
Pack** PDF export. The web interface also previews and downloads the PDF.
**Use Almanac inputs** transfers the date, Sun/Moon, position and one sight time;
edit the alarm list to add more sights. The annual book remains a separate tab.

The reference longitude only chooses which LHA range is printed. It does not
supply a route or an assumed position for each sight. Pick your own whole-degree
ALON within the printed LHA window; the UPS leaves its longitude labels blank.
Positive longitude is east; negative is west. Angles accept decimal degrees or
space-separated whole degrees and minutes, for example `-120 15.5`.

## At the boat or practice site

1. Print on US Letter paper at **Actual Size / 100%**, with page fitting disabled.
   Measure the 50 mm printer check. Every page uses **1 NM = 1.5 mm** vertically.
2. Set an alarm for each sight. Take it within 2 minutes 30 seconds of the alarm;
   record the actual UTC. Correct Hs fully to Ho using the appropriate limb,
   index error, horizon, dip, refraction and parallax corrections. The small
   lower-right lookup beside each graph supplies the standard lower-limb
   refraction, SD and parallax correction; see below.
3. Use the printed ALAT and your chosen ALON as the AP. Obtain GHA at the actual
   UTC and form LHA = GHA + east longitude (subtract west), reduced to 0–360°.
   The printed GHA is at the alarm only; it is not a substitute for interpolation.
4. Find that LHA on the graph. The solid blue curve gives Hc against the **left**
   axis. Where additional UTC curves are printed, interpolate them for the actual
   UTC. The dashed amber curve gives Zn against the **right** axis at the alarm.
5. At the same LHA, measure the **vertical** difference between Ho and Hc with
   dividers. Higher Ho means **Toward**; lower Ho means **Away**. The opening
   transfers directly to the UPS latitude scale as NM, without a conversion.
6. On the UPS, plot the AP using the filled-in latitude and your chosen longitude.
   Set longitude minutes on the separate divider ruler and transfer horizontally
   from the appropriate degree meridian. Lay the intercept along Zn, toward or
   away, then draw the LOP perpendicular to Zn. Advance earlier LOPs by the run
   before combining sights taken at different times.

Hc is for the printed ALAT, not your changing DR latitude. Use that ALAT in every
AP for the pack. The UPS highlights ALAT ± 0.5° as a practical daily plotting
band; choose another pack when the voyage leaves it. The circle radius is 60 NM.
Adjacent degree meridians are 60 cos(ALAT) NM apart. The longitude ruler is fixed
at that latitude; it is a local plotting approximation, as with a traditional
UPS. Five-NM ticks are longer and ten-NM ticks longer still. Horizontal-line
longitude ticks are a possible future option; the separate ruler is retained.

## Standard Hs-to-Ho correction lookup

Each sight graph has its own lower-right lookup for **Sun/Moon lower-limb**
sights at **1010 hPa and 10°C**. First apply index correction and the correct
horizon/dip treatment: **Ha = Hs + IC - dip** for a sea-horizon sight. For an
artificial horizon, apply IC before halving the double altitude, with no dip.
The table argument is this **Ha**, not the graph's Hc or the uncorrected Hs.

Interpolate the signed **Add** between the printed Ha entries, then use
**Ho = Ha + Add**. Add includes refraction (negative), lower-limb SD (positive)
and parallax (positive, important for the Moon). The Moon's SD is augmented for
altitude. Totals are rounded once to **0.1 arcminute**; the header also shows SD
at the middle tabulated Ha. Values use the actual alarm's ephemeris and the same
observed-altitude correction engine as Sight Reduction. The table range is
chosen to cover the graph's Ho range, rather than assuming observed Hs equals Hc.

Use the almanac's additional atmosphere corrections for nonstandard pressure or
temperature. Refraction below 5° is uncertain and is flagged. Do not use this
lower-limb lookup for upper-limb, centre or out-of-range sights; use the full
reducer or appropriate almanac tables. The separate UPS has no sight-specific
altitude correction, because it is a plotting sheet rather than a sight graph.

## Time, declination and limits

LHA alone does not uniquely determine declination for the Moon on a date.
Each small window evaluates the selected engine at its alarm and at UTC ±150 s.
When the effect exceeds 0.03 arcminute, three Hc curves are printed: earlier gray,
alarm blue, later green. Interpolate UTC between them. Small effects use the
single alarm curve. This avoids treating the Moon's declination as constant all
day. Zn is labelled **at alarm**; use an exact reduction for a more precise azimuth.

The graph normally spans 1° LHA and 60′ Hc, shrinking its LHA span for steep
curves. Stay inside both its LHA and UTC limits; do not extrapolate. Below-horizon
alarms and undefined/rapidly changing near-zenith azimuths are rejected. The
readable plotting latitude range is 75° S to 75° N. A Sun or Moon pack can span
UTC midnight only as separate dated packs. A one-page UPS-only export is also
available. Engine/ephemeris date limits still apply to sight windows.

The geometry is geocentric computed centre altitude, matching NavAlm's direct
sight reduction conventions. Ho must have the appropriate full corrections.
The PDF is vector output generated directly by NavAlm; no TeX or Python runtime
is required. PDF preview and export share the same drawing geometry.

## Command line

Build `make navalm-book`, then:

```sh
./navalm-book --sight-pack --date 2026-11-28 --body sun \
  --latitude 34 --longitude -120 --times 17:00,18:30,20:30,22:00 \
  --output "$HOME/NavAlm-sight-pack.pdf"

./navalm-book --ups-only --date 2026-11-28 --latitude 34 \
  --output "$HOME/NavAlm-UPS.pdf"
```

For Moon windows, use `--body moon` and suitable above-horizon UTC times.
`--engine precise|classic` and `--ephemeris FILE` are shared with the annual
builder. Planner output is PDF; LaTeX remains an annual-book option.

## Validation

`make check-planner` checks spherical Hc independently, graph and UPS physical
scales, Sun/Moon altitude-correction terms and lookup coverage, UTC interpolation
against ephemeris samples, southern/equatorial/
high-latitude layouts, and invalid inputs. `make check-web-book` exercises actual
HTTP generation, preview/download headers, error recovery and annual-book
compatibility. `./navalm-fltk --planner-self-test` exercises the native panel's
preview/export callbacks. Release CI runs the panel on Mac, Linux FLTK 1.3/1.4
and Windows. These software checks do not measure an individual printer's scale;
always measure the printed check ruler.
