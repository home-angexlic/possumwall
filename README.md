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

After a successful wallpaper change with Pywal colors available, possumwall adds one `include` line to your user `kitty.conf`. New Kitty windows then read the generated colors automatically. The line is added only once; remove it from `~/.config/kitty/kitty.conf` to opt out. Package installation itself does not edit your home directory.
