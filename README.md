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

The list and preview appear side by side. When launched in Kitty, possumwall now uses Kitty's native `kitten icat` renderer for higher-resolution, lossless inline image previews without upscaling small source images. It uses the actual terminal pixel dimensions when available and places the preview directly in the right pane; Chafa remains a fallback for older setups. Other terminals display Chafa's full-color block-symbol previews. Maximize the Kitty window for a larger preview. Wallpaper quality on your desktop is determined by the source image resolution, not by the terminal preview. Without Chafa, browsing still works. Applying runs `opossumwm-wallpaper`, which uses Swaybg to display the image on all monitors. The menu uses the alternate screen and clears Kitty graphics on exit.

**No Pywal, palette generation, or changes to Kitty, Waybar, Rofi, or opossumWM config are performed.** Wallpaper choice and desktop appearance remain independent.

## Build from source

Run `make` and `sudo make install`. Only a C compiler is required to build; Chafa and the wallpaper command run as separate processes.

## Upgrading from a color-changing release

**Before upgrading the old possumwall package**, run `possumwall setup remove` once if available. That older command removes its generated Waybar styles and managed theme imports. The new wallpaper-only release no longer includes that command or the palette helper.

If you already upgraded, remove any manually added imports of `~/.cache/possumwall/kitty.conf`, `~/.cache/possumwall/rofi.rasi`, or `~/.cache/opossumwm/colors-kitty.conf` from your application configuration and restart the applications. See [opossumWM's wallpaper guide](https://github.com/home-angexlic/opossumWM/blob/main/docs/wallpaper.md) for additional cleanup steps.
