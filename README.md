# possumwall

A small C terminal wallpaper picker for opossumWM. Browse images, see a terminal preview with Chafa, search by filename, and press Enter to apply the selected wallpaper and Pywal palette.

## Install on Arch Linux

Install opossumWM 0.7.0-36 or later, then:

```sh
sudo pacman -S --needed base-devel chafa swaybg
git clone https://github.com/home-angexlic/possumwall.git
cd possumwall/packaging/arch
makepkg -si
```

## Use

Inside opossumWM, run `possumwall` to browse `~/Pictures`, or `possumwall ~/Pictures/Wallpapers` for another folder. Use **j/k** or arrow keys to browse, **/** to search, **r** to pick a random image, **Enter** to apply, and **q** to quit. The list and preview appear side by side. Chafa uses Kitty graphics for sharp image previews in Kitty. Other terminals receive a full-color block-symbol preview; text cells limit image detail. Without Chafa, browsing still works. Applying runs `opossumwm-wallpaper`, which uses Swaybg. Pywal colors are optional; install `python-pywal` from the AUR if you want them.

This version applies one image to all monitors. Per-monitor assignment and Kitty graphics previews are planned; the preview uses Kitty graphics when available and Chafa color symbols elsewhere. Walt itself requires Hyprland and is not used.

The menu uses the terminal alternate screen and clears Kitty graphics when you quit or apply an image.

## Build from source

Run `make` and `sudo make install`. Only a C compiler is required to build; Chafa and the wallpaper command run as separate processes.

## Optional wallpaper colors

Install Pywal from the AUR (`yay -S python-pywal`), then choose a wallpaper in possumwall. The picker generates Pywal's 16-color palette and updates opossumWM border and background colors. It also generates a Waybar stylesheet in `~/.cache/possumwall/waybar.css` and starts Waybar with that stylesheet. Your `~/.config/waybar/style.css` and opossumWM `config.toml` stay intact. If an earlier possumwall release added lines to your Waybar, Kitty, or Rofi config, the next wallpaper apply removes those old managed lines.

For a custom Waybar theme, possumwall copies its CSS into the generated stylesheet and replaces known color definitions such as `background`, `surface`, `raised`, `text`, `muted`, `green`, and `purple` with Pywal colors. It preserves dimensions, fonts, and layout. Symbolic icons and font glyphs inherit colors; image files in the tray retain their own artwork. If your theme uses other named colors, add their names to the mapping in `tools/possumwall-colors`.

Kitty and Rofi palettes are generated at `~/.cache/possumwall/kitty.conf` and `~/.cache/possumwall/rofi.rasi`. To use them without possumwall changing your app configs, add `include ~/.cache/possumwall/kitty.conf` to Kitty and `@import "~/.cache/possumwall/rofi.rasi"` to Rofi yourself. Remove those imports to return to your original colors.

Run `possumwall setup remove` to remove generated colors and clean up old managed config edits. To disable Pywal for a wallpaper change, use `OPOSSUMWM_PYWAL=0 possumwall`.
