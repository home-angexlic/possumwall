#!/usr/bin/env python3
"""Check that the picker uses real pixel graphics where available, not invented pixel dimensions."""
from pathlib import Path
src=(Path(__file__).resolve().parents[1] / "src/main.c").read_text()
assert 'preview_native_kitty' in src
assert '"--transfer-mode=stream"' in src
assert '"--place",place' in src
assert 'ws.ws_xpixel' not in src and 'pixel_w=' not in src
assert '"--format=kitty"' in src
assert '"--format=sixels"' in src
assert '"--format=symbols"' in src
assert 'Preview: character art' in src
assert 'execlp("opossumwm-wallpaper"' in src
assert 'possumwall-colors' not in src
print("Native Kitty/Chafa graphics and fallbacks verified")
