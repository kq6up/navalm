#!/usr/bin/env python3
"""Compare exported Moon table cells against the approved standalone proof.

Requires pdfplumber. Accepts one or more native or compiled-LaTeX book PDFs.
The reference CSV is frozen from the independently generated, reviewed proof;
it is not regenerated from the C++ implementation under test.
"""
import csv
import sys
from pathlib import Path

import pdfplumber

root=Path(__file__).resolve().parents[1]
with (root/'tests/data/moon-corrections-proof.csv').open(newline='') as stream:
    cells=list(csv.DictReader(stream))
assert len(cells)==1476
if len(sys.argv)<2:
    raise SystemExit('Usage: python3 tools/check-moon-pdf.py native.pdf [compiled-latex.pdf ...]')
for name in sys.argv[1:]:
    with pdfplumber.open(name) as pdf:
        pages=[]
        for pg in pdf.pages:
            text=pg.extract_text() or ''
            if 'MOON ALTITUDE CORRECTIONS' in text and 'FIRST CORRECTION' in text:
                pages.append(pg)
        assert len(pages)==2, f'{name}: expected both Moon table pages'
        for cell in cells:
            pg=pages[int(cell['page'])-1]
            x,y=float(cell['x']),float(cell['y'])
            chars=[c for c in pg.chars if abs((c['x0']+c['x1'])/2-x)<10
                   and -.5<c['bottom']-y<3]
            chars.sort(key=lambda c:c['x0'])
            actual=''.join(c['text'] for c in chars)
            assert actual==cell['value'], f'{name}: cell {cell}: found {actual!r}'
        for pg in pages:
            for c in pg.chars:
                assert c['x0']>=19.5 and c['x1']<=484.5 and c['top']>=18 and c['bottom']<=701, c
        print(f'{name}: all 1,476 reviewed Moon entries match; table margins checked')
