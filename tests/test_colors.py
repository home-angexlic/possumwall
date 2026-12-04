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
    original = ('@define-color background #1B1028;\n@define-color green #9BE564;\n'
                '@define-color purple #A86BFF;\n#clock { color: @green; border: 1px solid @purple; padding: 5px; }\n')
    style.write_text(original + 'window#waybar { background-color: #111111; } /* possumwall managed colors */\n')
    environment = {**os.environ, 'HOME': directory, 'XDG_CONFIG_HOME': str(config)}
    subprocess.run([helper, 'colors'], env=environment, check=True, stdout=subprocess.DEVNULL)
    generated = home / '.cache/possumwall/waybar.css'
    css = generated.read_text()
    assert style.read_text() == original
    assert '@define-color background #111111;' in css
    assert '@define-color green #024080;' in css
    assert '@define-color purple #044080;' in css
    assert 'padding: 5px' in css and 'border: 1px solid @purple' in css
    palette['special']['background'] = '#333333'
    (home / '.cache/wal/colors.json').write_text(json.dumps(palette))
    subprocess.run([helper, 'colors'], env=environment, check=True, stdout=subprocess.DEVNULL)
    assert '#333333' in generated.read_text()
    assert style.read_text() == original
    subprocess.run([helper, 'remove'], env=environment, check=True, stdout=subprocess.DEVNULL)
    assert style.read_text() == original
    assert not generated.exists()
print('palette generation, update, and cleanup passed')
