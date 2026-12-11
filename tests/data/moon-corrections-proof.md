# Approved Moon table fixture

`moon-corrections-proof.csv` freezes all 1,476 table entries from the standalone
proof reviewed and approved on 10 December 2026. Values were independently
generated in Python before porting the tables to `navbook.cpp`; they are not
extracted from publisher tables or regenerated from the implementation under test.
Coordinates are baselines in points from the top of a 504 x 720 point page.
Pages 1 and 2 mean the low/high Moon table pages, independent of book pagination.

The proof used apparent-limb Bennett refraction (1.002, 7.32, 4.32), a mean
terrestrial radius factor of 0.9982 and lunar radius factor of 0.2724. Its
independent forward-vector audit and reference comparison are documented in
[ANNUAL.md](../../ANNUAL.md#combined-moon-altitude-corrections).

The audit separately read the Moon tables in the [2024 Bowditch Vol. II
appendices](https://thenauticalalmanac.com/2024_Bowditch-_American_Practical_Navigator/Volume_2/10_Volume_2_Appendices/Appendices.pdf),
PDF pages 35-36, printed Nautical Almanac pages xxxiv-xxxv. Each independently
generated component differs by at most 0.1 arcminute from that reference.

Check exported native and compiled-LaTeX PDFs with:

```sh
python3 tools/check-moon-pdf.py native.pdf compiled-latex.pdf
```

This optional artifact check requires `pdfplumber`; the C++ `make check-book`
numerical audit has no Python/PDF-library dependency. The fixture deliberately
retains the approved values, so changing the table model requires reviewing
and updating the fixture explicitly.
