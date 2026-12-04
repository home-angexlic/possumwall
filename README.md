# possumwall

A small C terminal wallpaper picker for opossumWM. Browse images, see a terminal preview with Chafa, search by filename, and press Enter to apply the selected wallpaper. **Changing a wallpaper does not change application or compositor colors.**

## Install on Arch Linux

Install an updated opossumWM with the wallpaper-only `opossumwm-wallpaper` helper first, then:

```sh
sudo pacman -S --needed git base-devel chafa swaybg
git clone https://github.com/home-angexlic/possumwall.git
cd possumwall/packaging/arch
makepkg -si
```

If already cloned, run `git pull --ff-only` from the repository root before rebuilding. The package recipe retrieves the current main branch rather than an outdated bundled archive.

## Use

Inside opossumWM, run `possumwall` to browse `~/Pictures`, or `possumwall ~/Pictures/Wallpapers` for another folder. Use **j/k** or arrow keys to browse, **/** to search, **r** to pick a random image, **Enter** to apply, and **q** to quit.

The list and preview appear side by side. Inside Kitty, possumwall displays previews using native `kitten icat` with accurate dimensions queried from the terminal (instead of assuming a pixel size). If the native command fails, it tries Chafa's Kitty graphics protocol. Ghostty uses Chafa's Kitty graphics protocol; foot uses SIXEL. Other terminals fall back to character art, which is inherently lower-detail. The status line identifies the active renderer. Run the picker directly in Kitty or Ghostty, without tmux/screen, for the sharpest previews. Make the terminal window larger to give previews more room. Without Chafa, browsing still works. Applying runs `opossumwm-wallpaper`, which uses Swaybg to display the image on all monitors. The menu uses the alternate screen and clears Kitty graphics on exit.

**No Pywal, palette generation, or changes to Kitty, Waybar, Rofi, or opossumWM config are performed.** Wallpaper choice and desktop appearance remain independent.

## Build from source

Run `make` and `sudo make install`. Only a C compiler is required to build; Chafa and the wallpaper command run as separate processes.

## Upgrading from a color-changing release

**Before upgrading the old possumwall package**, run `possumwall setup remove` once if available. That older command removes its generated Waybar styles and managed theme imports. The new wallpaper-only release no longer includes that command or the palette helper.

If you already upgraded, remove any manually added imports of `~/.cache/possumwall/kitty.conf`, `~/.cache/possumwall/rofi.rasi`, or `~/.cache/opossumwm/colors-kitty.conf` from your application configuration and restart the applications. See [opossumWM's wallpaper guide](https://github.com/home-angexlic/opossumWM/blob/main/docs/wallpaper.md) for additional cleanup steps.
