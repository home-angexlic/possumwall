#!/usr/bin/env python3
import json
import os
from pathlib import Path
import subprocess
import tempfile

helper = Path(__file__).resolve().parents[1] / 'tools/possumwall-colors'
with tempfile.TemporaryDirectory() as directory:
    home = Path(directory)
    config = home / '.config'
    cache = home / '.cache/opossumwm'
    cache.mkdir(parents=True)
    (home / '.cache/wal').mkdir()
    palette = {'special': {'background': '#111111', 'foreground': '#eeeeee'},
               'colors': {f'color{i}': f'#{i:02x}4080' for i in range(16)}}
    (home / '.cache/wal/colors.json').write_text(json.dumps(palette))
    for name in ('colors-kitty.conf', 'colors-rofi.rasi', 'colors-waybar.css'):
        (cache / name).write_text('palette\n')
    (config / 'waybar').mkdir(parents=True)
    style = config / 'waybar/style.css'
    style.write_text('window#waybar { padding: 5px; background: #222222; }\n')
    environment = {**os.environ, 'HOME': directory, 'XDG_CONFIG_HOME': str(config)}
    for _ in range(2):
        subprocess.run([helper, 'colors'], env=environment, check=True, stdout=subprocess.DEVNULL)
    css = style.read_text()
    assert 'padding: 5px' in css
    assert css.count('possumwall managed colors') == 9
    assert '#workspaces button.active' in css
    assert '#clock, #pulseaudio' in css
    assert 'tooltip, menu' in css
    assert 'border-color: #044080' in css
    palette['special']['background'] = '#333333'
    (home / '.cache/wal/colors.json').write_text(json.dumps(palette))
    subprocess.run([helper, 'colors'], env=environment, check=True, stdout=subprocess.DEVNULL)
    assert '#333333' in style.read_text() and '#111111' not in style.read_text()
    subprocess.run([helper, 'remove'], env=environment, check=True, stdout=subprocess.DEVNULL)
    assert style.read_text() == 'window#waybar { padding: 5px; background: #222222; }\n'
print('color setup, update, and removal passed')
