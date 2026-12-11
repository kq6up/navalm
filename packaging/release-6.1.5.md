Draft release notes: 6.1.5 is not yet tagged or published. The approved Moon
table proof still needs integration and validation in both book export formats;
update these notes to describe the finished implementation before publishing.

NavAlm 6.1.5 updates the Ageton book section with the reviewed direct-heading tables and pencil form.

The tables use **100,000-scale logarithms**, half-minute rows, two full degrees per page, top-left/bottom-right corner arrows and optional shading. A/B column names remain unchanged at either edge, including above 45 degrees. Do not mix entries with the million-scale tables from earlier NavAlm editions.

The form records t as a magnitude with an E/W name and reads K/Z directly from the selected edge. Two complete northeast/southwest examples show the same eight steps as the blank form, with symbolic equations and numerical substitutions for notebook use.

The section has 49 pages (52 in the standalone booklet with introductions/index). PDF and LaTeX exports share the implementation across desktop, web and CLI. The numerical audit and documented accuracy figures now use the new scale; interpolation improves row-spacing error but cannot remove integer-log rounding.
