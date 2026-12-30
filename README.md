# dwell

**A dwm desktop you can live in.** Click the wifi icon and you are choosing a network.
Scroll on the speaker and it gets louder. The bar behind it, sbar, is one shell script
that sleeps until something changes.

![A dark rocky beach, the launcher open, and the now-playing card under the bar](img/hero.png)

dwm, dmenu, sbar and the menus around them, in one repo, because they were built for
each other. C and POSIX sh. One theme file.

## Twenty seconds of it

![Clicking the note opens a card with the cover; right-clicks show values; the speaker scrolls; the wifi menu opens at once and fills in; the launcher starts a timer in the bar](img/demo.gif)

1. Left click on the note: what is playing, with the cover.
2. Right click on wifi and volume: icons turn into values. Scroll: louder.
3. Left click on wifi: the menu is there **at once**, and networks drop in as the scan finds them.
4. `Alt+p`, `tim`, `25:00`: a countdown in the bar.

## What is different

**sbar waits instead of asking.** Most status bars run a pile of commands every second.
sbar holds one quiet listener per subsystem (`pactl subscribe`, `iw event`, `ip monitor`,
`playerctl -F`, `bluetoothctl`, inotify) and redraws a block when its listener speaks.
On my laptop the bar it replaced started 103 processes a second and used 14% of a core.
sbar starts about 2 and uses 0.4%. Temperature, memory and wifi strength send no events:
those it reads every ten seconds.

**Every block is a button.** sbar puts an invisible byte in front of each block. The
patched dwm strips the bytes, remembers where each block is, and hands a click back:
`sbar click BLOCK BUTTON`. On a dwm without the patch sbar notices and leaves the bytes out.

```
pactl subscribe ─┐                                 ┌─> bar, drawn by dwm
iw event ────────┼─> fifo ─> sbar ─> sb-volume ────┘        │ click
playerctl -F ────┘             ^                            v
                               └──────────────── sbar click 14 1
```

**dmenu opens before it has anything to show.** With `-S` it maps the window first,
then adds each line as it arrives and grows to fit. What you typed and what you
selected stay put. A bluetooth scan takes thirty seconds; you wait for none of them.

**The cheat sheet writes itself.** `Alt+?` reads the key bindings out of the `config.h`
you built. Search it, press Enter, and it presses the keys for you.

![The key list, searchable, read from config.h](img/keys.png)

## The bar

| Block | Left | Middle | Right | Scroll |
|---|---|---|---|---|
| logo | launcher | all keys | power menu | |
| music | card with cover | play, pause | title | previous, next |
| stats | htop | the hungriest processes | temperature, memory | |
| bluetooth | devices | battery, codec | how many | |
| wifi | networks | signal, band, speed | name | |
| volume | choose the output | mute | percent | 1% |
| battery | power profile | details | percent | |
| clock | calendar | | today's reminders | |

Shift and a left click switches the wifi or bluetooth radio, and picks the player on
the note. Ethernet, mail, torrents, keyboard layout, timer, pomodoro and flags
appear only when there is something to say. A block whose tool you do not have stays hidden.

Your own script can join in: `flag set NAME` shows a state in the bar, and
`sbar refresh BLOCK` redraws one.

A new block is a script `sb-NAME` that prints a line and reads `$BLOCK_BUTTON`. Put its
name in `blocks` at the top of `sbar`, and in the `case` of `render`.

## The menus

`Alt+p` opens a launcher that is a directory: every file in `~/.local/bin/palette` is an
entry, and the ones you use most move up. It holds wifi, bluetooth, clipboard history (text
and pictures), emoji, passwords from `pass`, timers and programs.

![dwm with three terminals and the wifi menu on top](img/wifi.png)

## Install

    git clone https://github.com/crodorg/dwell && cd dwell
    make
    make scripts        # as you: into ~/.local/bin; a file of yours that differs is kept
    make install        # as root: dwm and dmenu, to /usr/local

Then in `~/.xinitrc`:

    export PATH="$HOME/.local/bin:$PATH"
    dunst &
    cliphist-watch &
    sbar &
    exec dwm

**Needs:** `XDG_RUNTIME_DIR` set (elogind and systemd do it), Xlib, Xft and Xinerama to build, `xsetroot`, `xprop` and a
[Nerd Font](https://www.nerdfonts.com) (FiraCode by default).

**Uses, if there:** `wpctl` and `pactl`, `playerctl`, `iwd` (wifi; not NetworkManager),
`bluetoothctl`, `acpi` and `acpid`, `powerprofilesctl`, `brightnessctl`, `sensors`, `dunst`,
`inotifywait`, `xclip`, `xdotool`, `clipnotify`, `nsxiv`, `qrencode`, `tmux`, `jq`, `perl`, `curl`,
`mpv` (rings the timer), `pass`, `remind`, `mbsync`, `transmission` with
[tw](https://github.com/crodorg/tw), and `slock` and `doas` for the power menu.
`contrib/dunstrc` has the rules for the volume popup, the music card and do not disturb.

The colors and fonts are in `theme.h`. The keys are in `dwm/config.def.h`; the terminal is
`st`, and `Alt` is the main key. After an edit: `rm d*/config.h`, `make`, `make scripts`,
and `make install` as root.

**Two things to know.** `cliphist-watch` writes what you copy to `~/.local/share`, readable
only by you, and not encrypted: the last 100 texts and 30 pictures. It skips a clip that a
password manager marks as private; leave it out of `.xinitrc` if that is not enough. And
`iwctl` takes a new wifi passphrase as an argument, so other users of the machine can see
it for a moment while you connect.

Used every day on Void Linux, on a laptop and on a desktop with two monitors. Not tried elsewhere.

## Credits

[dwm](https://dwm.suckless.org) and [dmenu](https://tools.suckless.org/dmenu/) are by
the suckless people, and most of the code in those two directories is theirs. On top:
[pertag](https://dwm.suckless.org/patches/pertag/) for dwm;
[center](https://tools.suckless.org/dmenu/patches/center/),
[border](https://tools.suckless.org/dmenu/patches/border/),
[numbers](https://tools.suckless.org/dmenu/patches/numbers/) and
[mouse-support](https://tools.suckless.org/dmenu/patches/mouse-support/) for dmenu.
Ours: the clickable status, the centered clock, `-S`.

The wallpaper is from [dharmx/walls](https://github.com/dharmx/walls) and is not in this repo.

MIT; see `LICENSE`, `dwm/LICENSE` and `dmenu/LICENSE`. The pictures are staged: the
networks, the band and the torrents do not exist.
