# Minimal Dark für Firefox

Firefox im Stil von Minimal Dark, dem Steam-Theme von SaiyajinK, abgeglichen mit dem Steam-Client: fast schwarze Flächen, Kästen mit 1-px-Linien und 5 px Ecken, graue Linien-Icons und eine Akzentfarbe, die erst bei Hover, Fokus oder Auswahl auftaucht.

![Vorschau](vorschau.png)

## Inhalt

| Pfad | Zweck |
|---|---|
| `chrome/userChrome.css` | Browser-Oberfläche: Tabs, Leisten, Fensterknöpfe, Adressleiste, Menüs, Panels, Seitenleiste |
| `chrome/userContent.css` | Interne Seiten: Neuer Tab, Einstellungen, Add-ons, about:config usw. |
| `chrome/md-farben.css` | Akzentfarbe, Ecken, OLED, Lesezeichen-Schrift. Die einzige Datei zum Anpassen |
| `user.js` | Schaltet die beiden CSS-Dateien ein |
| `xpi/` | 16 fertige Themes für about:addons: 8 Akzentfarben, je normal und OLED, nicht signiert |
| `themes/build.py` | Baut die Themes neu, auch mit eigener Farbe |

## Zwei Wege

**Voller Look mit userChrome.css.** Tabs als Kästen wie die Reiter in Steam, der aktive mit Text und Linie im Akzent. Alle Knöpfe als 32-px-Kästen mit grauen Icons, Fensterknöpfe wie in Steam, Adressleiste mit vollem Akzentrahmen bei Hover und Fokus, Menüs wie das Steam-Menü ohne Schatten, dazu Einstellungen, Add-ons und Neuer Tab. Braucht keine Signatur.

**Nur ein Theme aus `xpi/`.** Setzt nur Farben: graue Icons, graue Lesezeichen-Schrift, aktiver Tab im Akzent. Firefox' eigene Formen bleiben, also runde Tabs ohne Hover-Rahmen. Kästen, Fensterknöpfe und orange Ordner-Icons gibt es nur mit `userChrome.css`.

Beides zusammen geht. Dann im Theme und in `md-farben.css` dieselbe Farbe wählen.

## Voller Look installieren

1. In Firefox `about:support` öffnen, bei **Profilordner** auf **Ordner öffnen** klicken.
2. Den Ordner `chrome` und die Datei `user.js` in diesen Profilordner kopieren. Gibt es dort schon einen `chrome`-Ordner, die drei CSS-Dateien hineinlegen und eine vorhandene `userChrome.css` vorher sichern.
3. Firefox komplett beenden und neu starten, am sichersten über `about:profiles` → **Normal neu starten**.

Statt `user.js` geht auch: `about:config` öffnen, `toolkit.legacyUserProfileCustomizations.stylesheets` auf `true` setzen.

Wenn nichts passiert: Den Pfad aus `about:support` mit angehängtem `\chrome\` in die Adressleiste eingeben. Dort müssen die drei CSS-Dateien direkt liegen, nicht in einem Unterordner. Unter `AppData\Local` gibt es einen gleichnamigen Ordner, der nur den Cache enthält; richtig ist der unter `AppData\Roaming`.

## Farbe, Ecken, OLED

Alles in `chrome/md-farben.css`, danach Firefox neu starten.

- **Akzent:** Genau eine `--md-accent`-Zeile aktiv lassen. Zur Wahl stehen Orange, Rot, Pink, Lila, Blau, Cyan, Grün, Gold, eine eigene Farbe oder `AccentColor`.
- **Windows-Farbe:** Die Zeile mit `AccentColor` übernimmt die Systemfarbe. Ob Firefox unter Windows dort wirklich die Windows-Akzentfarbe liefert, ist nicht geprüft.
- **Ecken:** `--md-radius` auf `0px` für eckig oder `10px` für runder. Tabs haben einen eigenen Wert, `--md-tab-radius`, Standard `5px` wie im Theme.
- **Lesezeichen-Schrift:** `--md-text-bookmark`, Standard `#8b929a` wie die Reiter in Steam.
- **OLED:** Den Block am Ende der Datei einkommentieren.

## Themes installieren

Normales Firefox installiert nur signierte Add-ons, auch Themes. Es gibt drei Wege:

- **Ausprobieren:** `about:debugging` → **Dieser Firefox** → **Temporäres Add-on laden** → `.xpi` wählen. Verschwindet beim Neustart.
- **Dauerhaft in Firefox ESR, Developer Edition oder Nightly:** In `about:config` `xpinstall.signatures.required` auf `false` setzen, dann in `about:addons` über das Zahnrad **Add-on aus Datei installieren**.
- **Dauerhaft im normalen Firefox:** Die `.xpi` kostenlos auf addons.mozilla.org signieren lassen: Developer Hub → Theme einreichen → **Auf eigene Faust** verteilen → Datei hochladen → signierte Datei herunterladen. Themes werden dort meist automatisch in wenigen Minuten signiert. Das ist eine Erfahrung, keine Zusage von Mozilla. Ist eine Theme-ID schon vergeben, in `themes/build.py` die Endung `@minimal-dark-firefox` ändern und neu bauen.

## Eigene Farbe als Theme

```bash
python themes/build.py --farbe "#ff6a00" --name Eigen
```

Ohne Argumente baut das Skript alle 16 Themes neu. Die Dateien landen in `xpi/`.

## Schrift

Wie Steam nutzt das Theme "Motiva Sans", wenn sie im System installiert ist, sonst Segoe UI. Motiva Sans gehört Valve und liegt deshalb nicht bei.

## Getestet

Firefox 162 unter Linux mit waagerechten und senkrechten Tabs, mit und ohne Theme, dazu Firefox 162.0.2 unter Windows. `userChrome.css` greift auf interne Bausteine von Firefox zu. Nach größeren Firefox-Updates kann einzelnes anders aussehen.

## Grenzen

- Webseiten bleiben unverändert. Wer dunkle Scrollbalken auf allen Seiten will, schaltet den letzten Block in `userContent.css` ein.
- In Einstellungen und Add-ons hat der aktive Navigationspunkt eine Akzentkante links statt eines vollen Akzentrahmens. Firefox kapselt diesen Rahmen.
- Icons von Erweiterungen und Favicons behalten ihre Farben.
- Der einmalige Hinweis "Wichtige Tabs hierher ziehen" bei senkrechten Tabs bleibt lila, bis man ihn schließt.

Design nach [Minimal Dark for Steam](https://github.com/SaiyajinK/Minimal-Dark-for-Steam) von SaiyajinK. Kein Code daraus übernommen.
