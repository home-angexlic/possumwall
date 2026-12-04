#!/usr/bin/env python3
"""Check that the terminal preview passes its actual viewport to Chafa."""
from pathlib import Path
import re

source = (Path(__file__).resolve().parents[1] / 'src/main.c').read_text()
assert '"--format=kitty"' in source
assert '"--view-size",size' in source
assert '"--scale=max"' in source
assert '"--margin-bottom=0"' in source
assert '"--margin-right=0"' in source
assert '"--animate=off"' in source
assert '"--symbols=block,quad,half,braille"' in source
assert source.count('"--view-size",size') == 2, 'both image and text preview must use the true pane geometry'
print('Chafa preview arguments use full pane resolution in both modes')
