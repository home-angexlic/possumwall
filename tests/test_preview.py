#!/usr/bin/env python3
"""Verify Kitty previews use native high-resolution graphics and the image stays wallpaper-only."""
from pathlib import Path
src=(Path(__file__).resolve().parents[1] / "src/main.c").read_text()
assert 'execlp("kitten","kitten","icat"' in src
assert '"--transfer-mode=stream"' in src
assert '"--use-window-size",window' in src
assert '"--place",place' in src
assert '"--scale-up=no"' in src
assert 'ws.ws_xpixel' in src and 'ws.ws_ypixel' in src
assert 'execlp("chafa","chafa","--format=symbols"' in src
assert 'execlp("opossumwm-wallpaper"' in src
assert 'possumwall-colors' not in src
print("Kitty native image renderer and wallpaper-only apply path verified")
