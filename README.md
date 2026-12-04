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

## Optional app colors

Install Pywal from the AUR (`yay -S python-pywal`), then apply a wallpaper in possumwall. On the first successful apply, possumwall connects **only colors** for Kitty, Waybar, and Rofi automatically. No separate setup command is needed.

This adds managed color rules to each supported app config. It does not change fonts, layout, spacing, shortcuts, or other settings. If you have no Waybar or Rofi user config, setup creates a small color-only file. New Kitty/Rofi windows read the colors; possumwall colors Waybar's workspace buttons, modules, borders, tooltips, and menus, then asks Waybar to reload after applying a wallpaper. Existing Kitty windows keep their current colors until reopened. To undo the rules at any time:

```sh
possumwall setup remove
```

To keep Pywal installed but stop automatic colors, launch the picker with `OPOSSUMWM_PYWAL=0 possumwall`. Otherwise, a later wallpaper change enables colors again.

Arch's package removal hook runs the same cleanup for users who enabled it when `pacman -R possumwall` removes the package. Existing app settings are preserved. Package installation never edits your home directory. If you use a custom `XDG_CONFIG_HOME`, run `possumwall setup remove` before uninstalling because the package hook only discovers standard `~/.config` accounts.
