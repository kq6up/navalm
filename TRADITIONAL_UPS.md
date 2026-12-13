# Traditional Universal Plotting Sheet

NavAlm 6.2.0 adds a traditional plotting option alongside the existing automatic
plot. The approved layout has a fixed 60-NM compass radius, one-degree principal
parallels, cosine-compressed meridians, individual compass/latitude ticks and a
curved longitude divider scale. It does not enlarge a small cocked hat.

## Desktop

On **Saved sights / Fix**, calculate the selected fix, then open **UPS settings**.
Select traditional mode, enter the whole-degree centre latitude and longitude,
and **Apply to current fix**. Initial coordinates come from the mean of the
selected assumed positions. Latitude is signed (-70 to +70); longitude is signed
(-180 to +180), south/west negative. Choose Letter or A4 and whether to print
longitude labels. Return to automatic mode in the same settings window.

**Preview blank sheet**, **Export blank PDF** and **Export blank SVG** work without
any saved sights. For a plotted sheet, use **Transparent SVG** or **More exports >
Traditional PDF**. GeoJSON remains available under More exports and excludes the
rose, scale and other decorative elements. Native map layers, opacity, detach,
zoom and pan remain available; blank sheets always have a white background.
Settings currently last for the application session.

The **Three LOPs: cocked-hat centroid** checkbox changes the numerical fix as well
as its symbol. Recalculate after changing it. Two LOPs still use their intersection;
four or more still use least squares. A centroid requires every pair of LOPs to
have at least one degree of angular separation (modulo 180 degrees). Running
fixes advance each LOP first. Residuals are recomputed at the centroid; the
least-squares uncertainty ellipse is not applicable and is omitted. The centroid
is a graphical convention, not a guarantee of the true position.

## Web

Run `navalm -d`, open **Fix**, and use the **Plotting sheet** controls. Choose
Traditional UPS and recalculate the selected sights, or enter a centre latitude
and preview a blank sheet. Download PDF or SVG. Blank longitude labels are
controlled separately. Exports use the same C++ geometry and PDF/SVG renderer as
the desktop and CLI. Download buttons use the current controls/selected sights;
recalculate after editing to refresh the on-screen preview.

## Command line: blank sheets

```sh
./navalm-book --traditional-ups --latitude 15 --output ups.pdf
./navalm-book --traditional-ups --latitude -34 --longitude 18 --paper a4 --format svg --output ups.svg
```

Omit longitude for handwritten labels. No date or ephemeris is needed. Existing
Sight Planner `--ups-only` remains its separate custom planning-sheet feature.

## Printing and divider scale

Print at **Actual size / 100%**, not Fit. Both calibration arms must measure
20 mm. Letter and A4 use the same scale: 3.65 PDF points per NM, or
1.28763889 mm/NM. The compass radius is 77.2583 mm (60 NM).

On the nomogram, use the chosen latitude's horizontal row. Measure from a main
reading on the left of zero to the remainder on the striped right strip. Main
20 plus remainder 4 measures the departure for 24 minutes of longitude. The
five striped intervals each represent two longitude minutes. The red row marks
the configured latitude. The physical distance is `(main + remainder) * cos(lat)`
nautical miles at the same scale as the central meridian.

The configured ALAT controls the longitude spacing. Existing solver geometry is
projected consistently from its mean-AP-latitude plane onto that printed ALAT:
this preserves LOP intersections and the numerical fix. The small east-west
rescaling can slightly change printed azimuth angles when ALAT differs from the
solver reference latitude. For manual reductions on the sheet, use its configured
ALAT. Sights outside the fixed plotting area are clipped rather than auto-zoomed;
choose a suitable central degree or use automatic mode for a wider spread.

## Validation and provenance

The layout was reconstructed as vector geometry from the user's supplied
traditional plotting-sheet photograph and reviewed in a separate proof. No
photographic pixels or publisher logo are included. `make check-ups` verifies
360 compass ticks, cosine curves and remainder spacing, both hemispheres,
Letter/A4 output, exact web/CLI export identity, invalid input rejection, a known
triangle centroid, running-fix translation and geographic export isolation.
Existing automatic web/native plotting regression checks remain in place.
