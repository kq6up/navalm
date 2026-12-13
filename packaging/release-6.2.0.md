NavAlm 6.2.0 adds the reviewed **Traditional Universal Plotting Sheet** as an alternative to automatic plotting.

- Fixed 60-NM compass radius with one-degree bearings, minute latitude ticks, three principal parallels/meridians and a correctly scaled curved longitude nomogram.
- Blank Letter/A4 sheets, optional longitude labels, northern/southern latitudes, vector PDF/SVG exports and 20-mm printer calibration marks.
- Thin orange-brown LOPs with open arrowheads; body name and UTC time follow opposite sides of each line.
- Selectable three-sight cocked-hat centroid, with matching numerical coordinates and residuals. Two sights intersect; larger sets retain least squares. Running fixes retain each sight's motion.
- Native UPS settings, web Fix controls, and `navalm-book --traditional-ups` blank exports. The automatic plot, native map overlays, detachment, zoom/pan and geographic exports remain available.

Choose **UPS settings** on the desktop Saved Sights / Fix tab, or **Plotting sheet** on the web Fix tab. Print at Actual size and check both calibration arms. See TRADITIONAL_UPS.md for scale conventions and CLI examples.

The centroid is a plotting convention, not an uncertainty estimate. Nearly parallel triangles are rejected; no least-squares ellipse is shown for a centroid.
