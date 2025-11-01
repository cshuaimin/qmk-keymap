#!/usr/bin/env python3
"""Draw one SVG per layer from users/cshuaimin/cshuaimin.c.

Usage: python3 docs/draw.py
"""

import re
from html import escape
from math import cos, radians, sin
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SOURCE = ROOT / "users/cshuaimin/cshuaimin.c"
OUT = ROOT / "docs/layers"

# layer: (title, subtitle, light accent, dark accent, keycode that holds it)
LAYERS = {
    "GALLIUM": ("Gallium", "base layer", "#4f5fd9", "#97a3ff", None),
    "SYM": ("Symbols", "hold Enter", "#b45309", "#fbbf4d", "SYM_ENT"),
    "NAV": ("Navigate", "hold Space", "#0b7f73", "#4fd6c4", "NAV_SPC"),
    "WIN": ("Windows", "hold Backspace", "#a835a0", "#f08be6", "BS_WIN"),
    "MOUSE": ("Mouse", "touch the trackpad", "#1d74c4", "#6fbcff", None),
    "GAME": ("Game", "toggle from NAV", "#cf3650", "#ff8b9c", None),
}

# keycode: (legend, hold legend). "|" separates lines.
LABELS = {
    "NAV_SPC": ("Space", "NAV"),
    "SYM_ENT": ("Enter", "SYM"),
    "BS_WIN": ("Bksp", "WIN"),
    "ST_GUN": ("Gun|1 / 2", "Shift"),
    "OS_LSFT": ("Shift|one-shot", ""),
    "CW_TOGG": ("Caps|Word", ""),
    "IME": ("Input|method", ""),
    "LGUI(KC_O)": ("Gui|O", ""),
    "TG(GAME)": ("GAME", ""),
    "QK_BOOT": ("Boot", ""),
    "GT_CUT": ("Cut", "Gui"),
    "AT_PSTE": ("Paste", "Alt"),
    "CT_COPY": ("Copy", "Ctrl"),
    "SELWBAK": ("Select|← word", ""),
    "SELLINE": ("Select|line", ""),
    "SELWORD": ("Select|word →", ""),
    "RM_TOGG": ("RGB|on / off", ""),
    "RM_NEXT": ("RGB|next", ""),
    "OVER": ("Gui|O", ""),
    "ALT_TAB": ("Alt|Tab", ""),
    "CTL_TAB": ("Ctrl|Tab", ""),
    "NLA": ("New line|above", ""),
    "NLB": ("New line|below", ""),
    "HOST": ("127.|0.0.1", ""),
    "GATEWAY": ("192.|168.1.1", ""),
    "DNS": ("8.8.8.8", ""),
    "ZEROS": ("0.0.0.0", ""),
    "NETMASK": ("255.255.|255.0", ""),
    "FENCE": ("Code|fence", ""),
    "MS_BTN1": ("Left|click", ""),
    "MS_BTN2": ("Right|click", ""),
    "MS_BTN3": ("Middle|click", ""),
}

BASIC = {
    "ESC": "Esc", "TAB": "Tab", "SPC": "Space", "BSPC": "Bksp", "DEL": "Del",
    "PSCR": "Print", "HOME": "Home", "END": "End", "PGUP": "PgUp",
    "PGDN": "PgDn", "LEFT": "←", "RIGHT": "→", "RGHT": "→", "UP": "↑",
    "DOWN": "↓", "VOLU": "Vol +", "VOLD": "Vol −", "DOT": ".", "COMM": ",",
    "SLSH": "/", "UNDS": "_", "LBRC": "[", "RBRC": "]", "EXLM": "!", "LT": "<",
    "GT": ">", "MINS": "-", "AMPR": "&", "CIRC": "^", "LCBR": "{", "RCBR": "}",
    "DLR": "$", "TILD": "~", "ASTR": "*", "EQL": "=", "PIPE": "|", "HASH": "#",
    "LPRN": "(", "RPRN": ")", "SCLN": ";", "QUES": "?", "GRV": "`",
    "PLUS": "+", "DQT": '"', "QUOT": "'", "PERC": "%", "AT": "@", "COLN": ":",
    "BSLS": "\\",
}  # fmt: skip

MODS = {"S": "Shift", "C": "Ctrl", "A": "Alt", "G": "Gui"}

PITCH, KEY = 62, 56
HALF = 6 * PITCH
GAP = 174
MARGIN = 28
OMIT = (61, 62)  # The innermost thumb key of each hand is unused.
WIDTH = 2 * HALF + GAP + 2 * MARGIN - (PITCH - KEY)
HEIGHT = 569
STAGGER = [0.5, 0.5, 0.15, 0, 0.15, 0.3]  # Outer to inner column.


def label(keycode):
    """Return (lines, hold legend) for a keycode, or None if it is unused."""
    if keycode in ("_______", "KC_NO"):
        return None
    if keycode in LABELS:
        tap, hold = LABELS[keycode]
        return tap.split("|"), hold
    if m := re.fullmatch(r"([SCAG])T\((.+)\)", keycode):
        return label(m[2])[0], MODS[m[1]]
    if m := re.fullmatch(r"([SCAG])\((.+)\)", keycode):
        return [MODS[m[1]], *label(m[2])[0]], ""
    if m := re.fullmatch(r"KC_([A-Z]|\d|F\d+)", keycode):
        return [m[1]], ""
    name = keycode.removeprefix("KC_")
    if name not in BASIC:
        raise SystemExit(f"No legend for {keycode}; add it to docs/draw.py")
    return [BASIC[name]], ""


def split_args(text):
    """Split on commas that are not inside parentheses."""
    args, depth = [""], 0
    for char in text:
        depth += (char == "(") - (char == ")")
        if char == "," and depth == 0:
            args.append("")
        else:
            args[-1] += char
    return [arg.strip() for arg in args]


def positions():
    """Yield (x, y, angle, height) of each key, in LAYOUT_LR order."""
    left = [(c * PITCH, STAGGER[c] * PITCH) for c in range(6)]
    right_x = HALF + GAP
    for row in range(4):
        for x, y in left:
            yield x, y + row * PITCH, 0, KEY
        for c in range(6):
            yield right_x + c * PITCH, (STAGGER[5 - c] + row) * PITCH, 0, KEY
    for c in (2, 3):
        yield c * PITCH, (STAGGER[c] + 4) * PITCH, 0, KEY
    for c in (2, 3):
        yield right_x + c * PITCH, (STAGGER[5 - c] + 4) * PITCH, 0, KEY
    thumbs = thumb_cluster()
    for row in range(3):
        outer, inner = thumbs[row * 2 : row * 2 + 2]
        yield outer
        yield inner
        for x, y, angle, height in (inner, outer):  # Mirrored.
            yield 2 * HALF + GAP - (PITCH - KEY) - x - KEY, y, -angle, height


def thumb_cluster():
    """Left thumb keys: a 1.5u key, a 1u key next to it and a tilted 2x2 block."""

    def key(cx, cy, angle, height=KEY):
        return cx * PITCH - KEY / 2, cy * PITCH - height / 2, angle, height

    tilt = -27
    a = radians(tilt)
    block = [
        key(
            5.77 + col * 1.04 * cos(a) - row * sin(a),
            6.78 + col * 1.04 * sin(a) + row * cos(a),
            tilt,
        )
        for row in (0, 1)
        for col in (0, 1)
    ]
    return [key(5.05, 5.12, 22, 1.5 * PITCH - 6), key(6.11, 5.28, 22), *block]


def font_size(lines):
    longest = max(map(len, lines))
    if len(lines) == 1 and longest == 1:
        return 21 if lines[0].isalnum() else 24
    if len(lines) == 1 and longest <= 5:
        return 15
    if longest <= 6:
        return 13
    return 11.5 if longest == 7 else 10.5


def draw_key(pos, keycode, layer, held):
    x, y, angle, height = pos
    legend = label(keycode)
    if held:
        kind, legend = "held", ([layer], "")
    elif legend is None:
        kind = "none"
    elif keycode in ("QK_BOOT", "TG(GAME)"):
        kind = "sys"
    elif legend[1] in LAYERS:
        kind = f"on to-{legend[1]}"  # Use the color of the target layer.
    elif layer != "GALLIUM":
        kind = "on"
    else:
        kind = "key"

    turn = f" rotate({angle} {KEY / 2:g} {height / 2:g})" if angle else ""
    out = [f'<g class="{kind}" transform="translate({x:.1f} {y:.1f}){turn}">']
    out.append(f'<rect width="{KEY}" height="{height:g}" rx="9"/>')
    if legend:
        lines, hold = legend
        size = font_size(lines)
        step = size + 2
        middle = height / 2 - (6 if hold else 0)
        for i, line in enumerate(lines):
            dy = middle + (i - (len(lines) - 1) / 2) * step + size * 0.35
            out.append(
                f'<text x="{KEY / 2:g}" y="{dy:.1f}" font-size="{size:g}">'
                f"{escape(line)}</text>"
            )
        if hold:
            out.append(f'<text class="hold" x="{KEY / 2:g}" y="{height - 8:g}">{hold}</text>')
    out.append("</g>")
    return "".join(out)


def draw_layer(layer, keys, base):
    title, subtitle, light, dark, holder = LAYERS[layer]
    center = WIDTH / 2
    body = "\n".join(
        draw_key(pos, key, layer, holder is not None and base[i] == holder)
        for i, (pos, key) in enumerate(zip(positions(), keys, strict=True))
        if i not in OMIT
    )
    held_layers = [name for name, spec in LAYERS.items() if spec[4]]
    to_light, to_dark = (
        " ".join(f".to-{name} {{ --accent:{LAYERS[name][i]} }}" for name in held_layers)
        for i in (2, 3)
    )
    return f"""<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {WIDTH} {HEIGHT}" role="img">
<title>{title} layer</title>
<style>
svg {{ --bg:#f5f6fa; --line:#e0e3ec; --key:#fff; --edge:#cfd4e1; --text:#232838; --dim:#687087; --accent:{light}; --on-accent:#fff }}
{to_light}
@media (prefers-color-scheme: dark) {{
svg {{ --bg:#161922; --line:#262b38; --key:#232836; --edge:#363d50; --text:#e9ecf5; --dim:#98a1b8; --accent:{dark}; --on-accent:#161922 }}
{to_dark}
}}
text {{ font-family:ui-sans-serif,system-ui,"Segoe UI",Helvetica,Arial,sans-serif; font-weight:500; text-anchor:middle; fill:var(--text) }}
rect {{ fill:var(--key); stroke:var(--edge) }}
.card {{ fill:var(--bg); stroke:var(--line) }}
.none rect {{ fill-opacity:.5; stroke:var(--line) }}
.on rect {{ fill:var(--accent); fill-opacity:.13; stroke:var(--accent); stroke-opacity:.45 }}
.sys rect {{ fill:none; stroke:var(--accent); stroke-dasharray:4 3 }}
.held rect {{ fill:var(--accent); stroke:var(--accent) }}
.held text {{ fill:var(--on-accent); font-weight:700 }}
.hold {{ font-size:11px; font-weight:600; fill:var(--accent) }}
.name {{ font-size:25px; font-weight:750; letter-spacing:.5px; fill:var(--accent) }}
.sub {{ font-size:13px; fill:var(--dim) }}
</style>
<rect class="card" x=".5" y=".5" width="{WIDTH - 1}" height="{HEIGHT - 1}" rx="18"/>
<text class="name" x="{center:g}" y="62">{title}</text>
<text class="sub" x="{center:g}" y="84">{subtitle}</text>
<g transform="translate({MARGIN} {MARGIN})">
{body}
</g>
</svg>
"""


def main():
    source = SOURCE.read_text(encoding="utf-8")
    layers = {
        m[1]: split_args(m[2])
        for m in re.finditer(r"\[(\w+)\] = LAYOUT_LR\((.*?)\n\)", source, re.S)
    }
    if layers.keys() != LAYERS.keys():
        raise SystemExit(f"Layers changed: {', '.join(layers)}; update docs/draw.py")
    for name, keys in layers.items():
        for i in OMIT:
            if label(keys[i]):
                raise SystemExit(f"{name} uses {keys[i]} on a key in OMIT; update docs/draw.py")
    OUT.mkdir(exist_ok=True)
    for name, keys in layers.items():
        path = OUT / f"{name.lower()}.svg"
        path.write_text(draw_layer(name, keys, layers["GALLIUM"]), encoding="utf-8")
        print(path.relative_to(ROOT))


if __name__ == "__main__":
    main()
