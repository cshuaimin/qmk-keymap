# QMK keymap

My [QMK](https://qmk.fm) keymap for a 5×6 Dactyl Manuform and a 4×6 Dilemma with
a trackpad.

Both keyboards use the same keymap,
[`cshuaimin.c`](users/cshuaimin/cshuaimin.c). The pictures show
the Dactyl. The Dilemma has fewer thumb keys and no keys below the bottom row.

Letters are in the [Gallium](https://github.com/GalileoBlues/Gallium) layout,
with home row mods: <kbd>Shift</kbd>, <kbd>GUI</kbd>, <kbd>Alt</kbd> and
<kbd>Ctrl</kbd> from the pinky to the index finger. The home row
<kbd>Shift</kbd> is mostly for shortcuts. For capitals in normal typing I use
the one-shot <kbd>Shift</kbd> on the right thumb.

![Gallium layer: letters, numbers and home row mods](docs/layers/gallium.svg)

The number row is `4 3 2 1 9 | 0 5 6 7 8`. Small digits are used more often
([Benford's law](https://en.wikipedia.org/wiki/Benford%27s_law)), so they go
under the stronger fingers.

I don't split the digits into odd and even like Programmer Dvorak does. When I
switch tabs I often press neighbouring digits one after another, like tab 1 then
tab 2. With 1–4 on the left hand and 5–8 on the right, those presses stay on
one hand.

## Layers

### SYM

Hold <kbd>Enter</kbd> for symbols and Fn keys.

![SYM layer: symbols and Fn keys](docs/layers/sym.svg)

The symbols are adapted from [getreuer's symbol
layer](https://getreuer.info/posts/keyboards/symbol-layer/index.html#my-symbol-layer). The
Fn keys are in the same order as the number row.

### NAV

Hold <kbd>Space</kbd> for arrows, text selection and clipboard.

![NAV layer: arrows, selection and clipboard](docs/layers/nav.svg)

- Copy, paste and cut send <kbd>Ctrl</kbd>+<kbd>Insert</kbd>,
  <kbd>Shift</kbd>+<kbd>Insert</kbd> and <kbd>Shift</kbd>+<kbd>Delete</kbd>,
  which work in both terminals and GUI apps. Hold them for <kbd>Ctrl</kbd>,
  <kbd>Alt</kbd> and <kbd>GUI</kbd>, the same as the home row mods, so
  <kbd>Ctrl</kbd>+arrows still work.
- [Select Word](https://getreuer.info/posts/keyboards/select-word) keys under
  the arrows select by word or by line.
- <kbd>GUI</kbd>+<kbd>V</kbd> opens the clipboard history.

### WIN

Hold <kbd>Backspace</kbd> to switch windows and tabs and take screenshots. It
also types common IP addresses and a Markdown code fence.

![WIN layer: window switching, screenshots and macros](docs/layers/win.svg)

- <kbd>Alt</kbd>+<kbd>Tab</kbd> and <kbd>Ctrl</kbd>+<kbd>Tab</kbd> keep
  <kbd>Alt</kbd> or <kbd>Ctrl</kbd> held while <kbd>Backspace</kbd> is held. Tap
  the key again to go through more windows or tabs.
- <kbd>Alt</kbd>+<kbd>Tab</kbd> uses the right <kbd>Alt</kbd>, because some apps
  open their menu on a lone left <kbd>Alt</kbd> tap.
- <kbd>NLB</kbd> and <kbd>NLA</kbd> open a new line below or above, like `o`
  and `O` in Vim. They work wherever the cursor is in the line.

### MOUSE

Turns on when I touch the Dilemma's trackpad.

![MOUSE layer: three mouse buttons](docs/layers/mouse.svg)

### GAME

WASD without home row mods. The top right key of NAV turns it on and off.

![GAME layer: WASD cluster](docs/layers/game.svg)

WASD moves one column to the right. My curved keyboard sets each column at a
depth that fits its finger, so shifting my hand one column left feels wrong. Tap
the <kbd>Shift</kbd> under the pinky to switch between weapons 1 and 2.

## Features

- Home row mods with [Chordal Hold and Permissive
  Hold](https://docs.qmk.fm/tap_hold), so fast typing rarely triggers them.
- Clipboard, window switching and screenshots are all on the left half, so I
  can use them while my right hand is on the mouse. The left <kbd>Ctrl</kbd>,
  <kbd>Alt</kbd> and <kbd>GUI</kbd> use [Speculative
  Hold](https://docs.qmk.fm/tap_hold#speculative-hold) and work right away, for
  <kbd>Ctrl</kbd>+click (open a link in a new tab) or <kbd>Alt</kbd>+drag
  (select link text).
- Adds a space between Chinese and English when I switch the input method.
- [Sentence Case](https://getreuer.info/posts/keyboards/sentence-case) capitalizes
  the first letter of a sentence.
- [Select Word](https://getreuer.info/posts/keyboards/select-word) selects by word
  or line.
- Caps Word types one word in capitals.
- [SOCD Cleaner](https://getreuer.info/posts/keyboards/socd-cleaner) for WASD in
  games.
- On the Dilemma, hold <kbd>Space</kbd> to scroll with the trackpad.
- The Dilemma's encoders switch desktops and change volume or brightness.

## Build

This is an [external userspace](https://docs.qmk.fm/newbs_external_userspace). QMK
can't find keyboards there, so link them into `qmk_firmware`:

```bash
git clone --recurse-submodules https://github.com/qmk/qmk_firmware.git
git clone https://github.com/cshuaimin/qmk-keymap.git
git clone https://github.com/getreuer/qmk-modules.git qmk-keymap/modules/getreuer

ln -s "$(realpath qmk-keymap/keyboards/dactyl)" qmk_firmware/keyboards/dactyl
ln -s "$(realpath qmk-keymap/keyboards/dilemma)" qmk_firmware/keyboards/dilemma

qmk config user.qmk_home="$(realpath qmk_firmware)"
qmk config user.overlay_dir="$(realpath qmk-keymap)"

qmk compile -kb dactyl -km cshuaimin
qmk compile -kb dilemma -km cshuaimin
```

After changing the keymap, redraw the diagrams in its comments with
[qmk.nvim](https://github.com/codethread/qmk.nvim)'s `:QMKFormat`, and the
pictures with `python3 docs/draw.py`.
