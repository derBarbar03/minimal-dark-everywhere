#!/usr/bin/env python3
"""Baut die Minimal-Dark-Themes für Firefox als .xpi.

Aufruf:
  python build.py                         alle Farben, normal und OLED
  python build.py --farbe "#ff6a00" --name Eigen
                                          ein Theme mit eigener Akzentfarbe

Die fertigen Dateien landen in ../xpi.
"""

import argparse
import json
import zipfile
from pathlib import Path

HIER = Path(__file__).resolve().parent
ZIEL = HIER.parent / "xpi"
VERSION = "1.0.0"

# Akzentfarben aus der Windows-Palette. Orange ist der Standard.
FARBEN = {
    "Orange": "#ca5010",
    "Rot": "#e81123",
    "Pink": "#e3008c",
    "Lila": "#8764b8",
    "Blau": "#0078d4",
    "Cyan": "#0099bc",
    "Gruen": "#10893e",
    "Gold": "#ffb900",
}

ANZEIGE = {"Gruen": "Grün"}

STUFEN = {
    "normal": {
        "bg": "#121212", "bar": "#191919", "surface": "#1e1e1e",
        "border": "#262626", "card": "#141414", "deep": "#101010",
    },
    "oled": {
        "bg": "#000000", "bar": "#080808", "surface": "#141414",
        "border": "#181818", "card": "#080808", "deep": "#000000",
    },
}

TEXT = "#dcdcdc"
TEXT_EINGABE = "#dfe3e6"
TEXT_WEICH = "#b9bec4"
TEXT_LEISE = "#8b929a"
TEXT_LESEZEICHEN = "#8b929a"
HOVER_HELL = "#2e2e2f"


def rgba(hexfarbe: str, deckkraft: float) -> str:
    h = hexfarbe.lstrip("#")
    r, g, b = int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16)
    return f"rgba({r}, {g}, {b}, {deckkraft})"


def farben(akzent: str, s: dict) -> dict:
    """Ordnet die Minimal-Dark-Rollen den Theme-Schlüsseln von Firefox zu."""
    return {
        # Kopfleiste mit Tabs
        "frame": s["bar"],
        "frame_inactive": s["deep"],
        "tab_background_text": TEXT_WEICH,
        "tab_selected": s["bg"],
        "tab_text": akzent,
        "tab_line": akzent,
        "tab_loading": akzent,
        "tab_background_separator": s["border"],
        # Navigationsleiste
        "toolbar": s["bg"],
        # Gilt auch für die Lesezeichen: bookmark_text ist in Firefox nur ein
        # anderer Name für toolbar_text. Ordner-Icons folgen "icons".
        "toolbar_text": TEXT_LESEZEICHEN,
        "icons": TEXT_LEISE,
        "icons_attention": akzent,
        "toolbar_top_separator": s["border"],
        "toolbar_bottom_separator": s["border"],
        "toolbar_vertical_separator": s["border"],
        "button_background_hover": s["surface"],
        "button_background_active": HOVER_HELL,
        # Adressleiste
        "toolbar_field": s["border"],
        "toolbar_field_text": TEXT_EINGABE,
        "toolbar_field_border": s["border"],
        "toolbar_field_focus": s["bar"],
        "toolbar_field_text_focus": TEXT_EINGABE,
        "toolbar_field_border_focus": akzent,
        "toolbar_field_highlight": rgba(akzent, 0.4),
        "toolbar_field_highlight_text": "#ffffff",
        # Menüs, Panels, Vorschläge der Adressleiste
        "popup": s["border"],
        "popup_text": TEXT,
        "popup_border": s["bg"],
        "popup_highlight": s["bg"],
        "popup_highlight_text": akzent,
        # Seitenleiste
        "sidebar": s["bg"],
        "sidebar_text": TEXT,
        "sidebar_border": s["border"],
        "sidebar_highlight": s["bar"],
        "sidebar_highlight_text": akzent,
        # Neuer Tab
        "ntp_background": s["bg"],
        "ntp_card_background": s["card"],
        "ntp_text": TEXT,
    }


def manifest(name: str, schluessel: str, akzent: str, stufe: str) -> dict:
    titel = "Minimal Dark" + (" OLED" if stufe == "oled" else "") + f" · {name}"
    kennung = f"minimal-dark-{'oled-' if stufe == 'oled' else ''}{schluessel.lower()}"
    return {
        "manifest_version": 2,
        "name": titel,
        "version": VERSION,
        "description": "Flach, fast schwarz, 1-px-Linien und eine Akzentfarbe. "
                       "Nach dem Steam-Theme Minimal Dark von SaiyajinK.",
        "browser_specific_settings": {
            "gecko": {
                "id": f"{kennung}@minimal-dark-firefox",
                "strict_min_version": "140.0",
                "data_collection_permissions": {"required": ["none"]},
            }
        },
        "theme": {
            "colors": farben(akzent, STUFEN[stufe]),
            "properties": {
                "color_scheme": "dark",
                "content_color_scheme": "dark",
            },
        },
    }


def baue(name: str, schluessel: str, akzent: str, stufe: str) -> Path:
    m = manifest(name, schluessel, akzent, stufe)
    datei = ZIEL / (m["browser_specific_settings"]["gecko"]["id"].split("@")[0] + ".xpi")
    with zipfile.ZipFile(datei, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("manifest.json", json.dumps(m, ensure_ascii=False, indent=2) + "\n")
    return datei


def main() -> None:
    p = argparse.ArgumentParser(description="Baut Minimal-Dark-Themes für Firefox.")
    p.add_argument("--farbe", help="eigene Akzentfarbe, z. B. #ff6a00")
    p.add_argument("--name", default="Eigen", help="Name für die eigene Farbe")
    args = p.parse_args()

    ZIEL.mkdir(exist_ok=True)
    if args.farbe:
        farbe = args.farbe if args.farbe.startswith("#") else "#" + args.farbe
        if len(farbe) != 7:
            raise SystemExit("Farbe bitte als #rrggbb angeben")
        auswahl = {args.name: farbe}
    else:
        auswahl = FARBEN

    for schluessel, akzent in auswahl.items():
        name = ANZEIGE.get(schluessel, schluessel)
        for stufe in STUFEN:
            print(baue(name, schluessel, akzent, stufe).name)


if __name__ == "__main__":
    main()
