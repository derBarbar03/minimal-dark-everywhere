# CLAUDE.md · Minimal Dark Everywhere

Dieses Repo bringt das Design **Minimal Dark** in möglichst viele Programme. Vorbild ist das Steam-Theme
[Minimal Dark von SaiyajinK](https://github.com/SaiyajinK/Minimal-Dark-for-Steam), Version 6.8.5, wie es in
Steam mit [Millennium](https://steambrew.app) aussieht. Jede App soll sich neben dem Steam-Client des Nutzers
anfühlen wie aus einem Guss. Der Nutzer prüft das wörtlich: Er legt Screenshots neben Steam und meldet jede
Abweichung.

Diese Datei gilt für jede Oberfläche in diesem Repo, auch für jede neue App.

## Zuerst

1. **Skill laden**: `/anthropic-skills:minimal-dark-design`, bevor du eine Zeile Oberfläche schreibst. Er hat
   alle Werte, fertigen Code für CSS, egui, Firefox, Qt und andere und die volle Prüfliste. Diese Datei fasst
   ihn zusammen und ergänzt, was in diesem Repo mit dem Nutzer am echten Programm gelernt wurde.
2. **Bestehendes ansehen**: `firefox/` und `discord/` sind die ausgereiftesten Umsetzungen. Von dort Variablen,
   Muster und Icons übernehmen, statt neu zu erfinden.
3. **Konflikte**: Die neuere Nutzerentscheidung gilt. Die bekannten stehen unten unter "Nutzerentscheidungen".

Rangfolge der Werte: **Nutzerwunsch** vor **gemessen** am Steam-Client vor **Theme-CSS** vor **abgeleitet**.
Zeigt eine Vorlage einen Zustand nicht, die Zustandsgrammatik unten nehmen und sagen, dass es keine Vorlage gab.

## Der Look in einem Satz

Fast schwarze Flächen in wenigen Stufen, Kästen mit 1-px-Linien und 5 px Ecken statt Schatten, 3 px Abstand
zwischen Kästen, graue Linien-Icons, und eine Akzentfarbe, die erst bei Hover, Fokus oder Auswahl auftaucht,
dann aber an Rahmen und Text zugleich.

## Farben

Immer als Variablen an einer Stelle, mit diesen Namen wie in `firefox/chrome/md-farben.css` und oben in
`discord/minimal-dark.theme.css`:

| Variable | Wert | Einsatz |
|---|---|---|
| `--md-bg` | `#121212` | Hintergrund, Inhalt, Seitenleiste, Dialoge, alle Kästen in Ruhe, Hover von Menüeinträgen |
| `--md-bar` | `#191919` | Kopf- und Titelleiste, aktiver Navigationspunkt, Eingabe mit Fokus |
| `--md-surface` | `#1e1e1e` | Hover von Knöpfen und Kästen, Listen-Hover, Kante links an Menüeinträgen |
| `--md-border` | `#262626` | Rahmen, Trennlinien, Eingabefelder, Menüfläche, Scroll-Griff |
| `--md-hover` | `#2e2e2f` | Eingabe bei Hover, Fläche der Hauptaktion, Rahmen der Fensterknöpfe, deaktivierte Icons |
| `--md-menu-border` | `#121212` | Rahmen um Menüs und Trennlinien darin, **gemessen** |
| `--md-card`, `--md-card-hover` | `#141414`, `#181818` | Karten und Kacheln |
| `--md-deep` | `#0c0c0c` | Vertiefungen, selten |
| `--md-text` | `#dcdcdc` | Fließtext, Menüeinträge |
| `--md-text-input` | `#dfe3e6` | Text in Eingabefeldern, Gewicht 300 |
| `--md-text-strong` | `#ffffff` | Tabellenkopf, gedrückte Textschaltflächen, X des Schließen-Knopfs bei Hover |
| `--md-text-soft` | `#b9bec4` | nicht aktive Navigation in Seitenleisten |
| `--md-text-muted`, `--md-icon` | `#8b929a` | inaktive Reiter, Icons in Ruhe, Lesezeichen, Nebeninfos, Platzhalter |
| `--md-icon-disabled` | `#2e2e2f` | deaktivierte Icons, Kasten bleibt voll sichtbar |
| `--md-running` | `#06e39d` | läuft, online, verbunden, Starten |
| `--md-progress` | `#21d083` | Fortschritt, Erfolg |
| `--md-blue` | `#2699ff` | Laden, Aktualisieren, Information |
| `--md-red` | `#f12446` | Stoppen, Fehler, stumm, Schließen bei Hover |
| `--md-yellow` | `#ffc82c` | Hinweise, Warnungen |

Abgeleitete Werte, Namen wie in `discord/minimal-dark.theme.css`:

```css
--md-radius: 5px;                 /* 0px "Square" · 5px Standard · 10px "More rounded" */
--md-box: 32px;                   /* Kästen in Leisten */
--md-gap: 3px;                    /* Abstand zwischen Kästen */
--md-ease: .25s ease-out;
--md-transition: color var(--md-ease), background-color var(--md-ease), border-color var(--md-ease), outline-color var(--md-ease), box-shadow var(--md-ease);
--md-press: inset 0 0 8px #000000c2;
--md-accent-tint: color-mix(in srgb, var(--md-accent) 22%, var(--md-bg));
--md-fade: linear-gradient(90deg, var(--md-surface) 0%, var(--md-surface) 50%, transparent 100%);
--md-close-hover: #721e2c;        /* Rot zu 42 % über #191919, gemessen */
--md-font: "Motiva Sans", "Segoe UI", system-ui, sans-serif;
```

**Akzent** `--md-accent`: Standard Orange `#ca5010`, die Farbe des Nutzers. Jede App bietet dieselben Presets
an, genau eine Zeile aktiv: Orange `#ca5010`, Rot `#e81123`, Pink `#e3008c`, Lila `#8764b8`, Blau `#0078d4`,
Cyan `#0099bc`, Grün `#10893e`, Gold `#ffb900`, dazu die Windows-Farbe. Native Windows-Apps lesen sie aus
`HKCU\Software\Microsoft\Windows\DWM`, Wert `AccentColor`, Format 0xAABBGGRR. In CSS heißt sie `AccentColor`;
ob Firefox und Discord dort wirklich die Windows-Farbe liefern, ist ungetestet und so zu kennzeichnen.

**Weiß sparsam**: Auf `#121212` und `#191919` wirkt `#dcdcdc` fast weiß. Navigation, Lesezeichen, Reiter und
Nebenschrift sind `#8b929a`. Der Nutzer fand `#dcdcdc` und `#c5c7c8` dort zu hell.

**OLED-Variante** als auskommentierter Block in jeder App: `--md-bg #000000`, `--md-bar #080808`,
`--md-surface #141414`, `--md-border #181818`, `--md-card #080808`, `--md-card-hover #101010`,
`--md-menu-border #000000`, `--md-deep #000000`.

## Zustände

Fast jedes bedienbare Element folgt dieser Grammatik:

| Zustand | Fläche | Rahmen 1 px | Text | Icon |
|---|---|---|---|---|
| Ruhe | `#121212` | `#262626` | `#dcdcdc` | `#8b929a` |
| Hover | `#1e1e1e` oder `#191919` | Akzent | Akzent | Akzent |
| Gedrückt | wie Hover plus `--md-press` | Akzent | weiß | Akzent |
| Ausgewählt | `#191919` | Akzent | Akzent | Akzent |
| Deaktiviert | wie Ruhe | `#262626` | `#8b929a` zu 45 % | `#2e2e2f` |

- **Icons werden nie weiß**, weder bei Hover noch beim Drücken. Einzige Ausnahme: das X des Schließen-Knopfs
  auf roter Fläche.
- **Übergang 0,25 s ease-out** bei jedem Wechsel.
- **Kein Aufblitzen**: Animierte Farben auch in Ruhe setzen, also `border: 1px solid transparent` statt
  `border: none`. Sonst läuft der Rahmen von der Textfarbe los und blitzt hell auf.
- **Nichts springt**: Hover und Fokus ändern weder Größe noch Lage. Eingabefelder wachsen beim Klick nicht.
  Was nur bei Hover erscheint, etwa ein X am Reiter, wird durchsichtig statt entfernt.
- **Keine Akzentflächen**. Ausnahmen: Hauptaktion bei Hover und gedrückte Segment-Schalter.

## Form und Maße

- **Ecken**: eine Variable `--md-radius`, Standard 5 px, auch an Reitern und Tabs. Eckige Tabs hat der Nutzer
  abgelehnt. Fortschrittsbalken immer 2 px.
- **Schatten**: keine. Nicht auf Flächen, nicht unter Menüs, Popups, Dialogen, Tooltips oder aufgeklappten
  Listen. Nur der innere Schatten beim Drücken. Schatten-Variablen der App ausdrücklich auf `none` setzen.
- **Leisten**: Kopf- und Werkzeugleisten 40 px hoch. Darin 32-px-Kästen mit 3 px Abstand, alle auf einer Höhe,
  oben und unten 4 px Luft.
- **Verläufe**: nur in Listenzeilen. Hover und Auswahl einer Zeile: `--md-fade`, also `#1e1e1e` voll bis zur
  Hälfte, dann nach rechts durchsichtig.
- **Icons**: einfarbige Linien-Icons mit `currentColor`, als SVG oder Maske. 16 px mit 2-px-Linien in
  Werkzeugknöpfen, 12 px mit 1-px-Linien in Fensterknöpfen. Pfeile für Zurück und Vor: Schaft 2 px, Spitze
  1,6 px, die SVGs stehen in `discord/minimal-dark.theme.css` und `firefox/chrome/userChrome.css`.
- **Fremde Bilder** wie Favicons, Erweiterungs-Icons, Emojis, Sprites und Avatare behalten Farbe und Fläche.
- **Schrift**: Motiva Sans, sonst Segoe UI, sonst Systemschrift. Motiva Sans gehört Valve, nie mitliefern.
  Titel 20 bis 22 px, Abschnittstitel 15 px, Text 13 bis 14 px, Reiter und Menüeinträge 14 px, Kopfleiste
  12 bis 13 px, Listenzeilen 12 px, Nebeninfos 11 px.

## Komponenten

- **Schaltfläche**: `#121212`, Rahmen `#262626`. Hover `#1e1e1e`, Rahmen und Text im Akzent. Gedrückt Text
  weiß plus innerer Schatten.
- **Hauptaktion**: Fläche `#2e2e2f`, kein Rahmen, Text und Icon in der Statusfarbe: Grün zum Starten oder
  Beitreten, Blau zum Laden, Rot zum Stoppen, sonst Akzent. Bei Hover füllt sich die Fläche, Text wird weiß.
- **Icon-Knopf**: 32 × 32 px, `#121212`, Rahmen `#262626`, Icon 16 px grau. Hover `#1e1e1e`, Rahmen und Icon
  im Akzent. Alle Knöpfe einer Leiste im selben Kasten, auch solche mit fremden Icons. Deaktiviert: Icon
  `#2e2e2f`, Kasten bleibt sichtbar.
- **Fensterknöpfe**: 32-px-Kästen, Rahmen `#2e2e2f`, 3 px Abstand, 4 px zum rechten Rand, Icons 12 px aus
  1-px-Linien in `#8b929a`. Schließen bei Hover: Fläche `#721e2c`, Rahmen `#f12446`, X weiß mit 1,6 px.
  **Schließen trifft die Fensterecke**: Die Trefferfläche reicht bis zum oberen und rechten Rand.
- **Eingabefeld**: Fläche `#262626`, Rahmen durchsichtig. Hover `#2e2e2f`, Fokus `#191919`, beide mit vollem
  Akzentrahmen rundum. Icons im Feld wie Lupe oder Stern immer im Akzent.
- **Suchfeld aufgeklappt**: Feld und Liste eine Fläche `#1e1e1e` mit einem durchgehenden Akzentrahmen. Die
  Liste ist genau so breit wie das Feld, nichts springt, kein Schatten.
- **Reiter**: Kästen 32 px, `#121212`, Rahmen `#262626`, Text und Icon `#8b929a`, 10 px Innenabstand je Seite.
  Aktiv: Rahmen bleibt grau, Text im Akzent, darunter eine 1-px-Akzentlinie. Hover: Rahmen und Text im Akzent.
- **Reiter mit X** wie Browser-Tabs: X nur bei Hover sichtbar. Die Linie des aktiven Reiters hat feste Länge,
  mittig mit 12 px Abstand zu beiden Seiten, 2 px über der unteren Kante, unter dem X.
- **Menü, Kontextmenü, Tooltip**: Fläche `#262626`, Rahmen `#121212`, kein Schatten, Tooltips ohne Pfeil.
  Einträge 27 px, Text 14 px, 1-px-Kante links in `#1e1e1e`. Hover: Fläche `#121212`, Text, Icon und Kante im
  Akzent. Gefährliche Einträge rot. Öffnen: von links aufdecken, 420 ms, `cubic-bezier(.2,.8,.2,1)`.
- **Navigationspunkt** in Seitenleisten: Kasten mit Rahmen `#262626`, Text `#b9bec4`, 4 px Abstand. Hover:
  Rahmen und Text im Akzent, **ohne Einrücken**. Aktiv: Fläche `#191919`, Rahmen und Text im Akzent, rückt 6 px
  ein. Gedrückt: Text weiß.
- **Listenzeile**: 12 px, `#dcdcdc`, vorhandene Einträge `#d6cab7`. Hover mit `--md-fade` und Text im Akzent.
  Ausgewählt im Akzent. Läuft gerade: Kante links in `#06e39d`.
- **Linkleiste**: Text 12 px `#8b929a`, Ordner-Icons im Akzent, Favicons in eigenen Farben.
- **Karte**: `#141414`, Rahmen `#262626`. Hover `#181818`, Rahmen und Titel im Akzent.
- **Dialog**: `#121212`, Rahmen `#262626`, 20 px Innenabstand, Titel im Akzent.
- **Meldung**: `#121212`, oben eine 1-px-Linie im Akzent, sonst ohne Rahmen.
- **Checkbox und Schalter**: Rahmen und Haken im Akzent, Fläche bleibt durchsichtig, keine großen Akzentflächen.
- **Scrollbalken**: 12 px, Spur durchsichtig, Griff `#262626` mit 2 px durchsichtigem Rand. Hover im Akzent,
  beim Ziehen Rand 1 px.

## Layout

Fenster mit eigener Titelleiste:

```
┌──────────────────────────────────────────────────────────────────┐
│ #191919  [▢][▣ Reiter ][ Reiter ][+]              [—][▢][✕]     │  40 px
├──────────────────────────────────────────────────────────────────┤
│ #121212  [←][→][↻]  [ Adressfeld #262626 ]        [↓][◎][≡]     │  40 px
├──────────────────────────────────────────────────────────────────┤
│ Inhalt #121212                                                   │
```

App mit Seitenleiste: Seitenleiste etwa 200 px in `#121212` mit 1-px-Linie rechts, oben der App-Name im
Akzent, darunter die Navigationspunkte. Seitentitel oben links im Akzent. Spalten sind flach und nur durch
1-px-Linien `#262626` getrennt, keine abgerundeten Panels. Kopfzeilen nebeneinanderliegender Spalten sind gleich
hoch, damit ihre Linien auf einer Pixelzeile liegen.

## Texte in der Oberfläche

Kurz wie in einem normalen Programm: "eBay gesperrt" statt eines Satzes. Keine Klammern, Zusatzinfos mit " · "
oder in eigener Zeile. Keine Emojis, Links dürfen mit "->" enden. Gleichartiges zusammenfassen, nichts doppelt.
Deutsch mit Dezimalkomma und Tausenderpunkt, Einheiten als Suffix am Feld.

## Erkenntnisse aus dem Repo

Alles hier ist beim Theming von Steam, Explorer, Firefox und Discord wirklich passiert.

**Fremde Programme umgestalten**

- **Farben über die Variablen der App, Formen über Klassen.** Farben überstehen so Updates, Formen brechen,
  wenn Klassennamen wechseln. In der README sagen, was dann wegfällt und wie man nachzieht.
- **Klassennamen wechseln.** Steam: In Quick CSS alten und neuen Namen nebeneinander, weil Millennium Quick CSS
  nicht umschreibt. Discord: Hashes der Form `name_AbC123`, nachziehen mit
  [Update-Classes](https://github.com/SyndiShanX/Update-Classes).
- **Hover-Variablen der App auf den Akzent setzen**, nie auf Weiß, sonst werden Icons weiß.
- **Variable wirkt nicht**: Komponenten setzen Variablen auf `:host` oder einem Element dazwischen neu. Den Wert
  am Element selbst setzen, nicht auf `:root`.
- **Icons bleiben weiß**, obwohl der Knopf grau ist: Innere Hüllen oder Lottie-Animationen pinnen die Farbe.
  Allen Nachfahren `color: inherit` geben, bei Lottie zusätzlich `--__lottieIconColor: currentColor`.
- **Spezifität**: Eine allgemeine Regel weiter unten, etwa für die Hauptaktion, gewinnt bei gleicher
  Spezifität. Regeln für eine bestimmte Stelle müssen spezifischer sein.
- **Allgemeine Knopfregeln eingrenzen**: Eine Regel für "alle Knöpfe in der Titelleiste" traf jeden Teil der
  Tabs. Tabs, Plus und Fensterknöpfe immer ausnehmen, mit `:not(:has(button))` nur die innersten Knöpfe treffen.
- **Hüllen um Knöpfe** mit eigenem Innenabstand zerstören die 3 px. Hüllen auf `padding: 0; margin: 0;
  width: auto` setzen und den Abstand per `gap` am Container.
- **Eigene Icons zeichnen**, wenn das der App dünner oder kleiner ist. Das echte Element ausblenden und das
  Icon als `::before` mit Maske und `background-color: currentColor`.
- **Windows und Linux zeichnen Icons verschieden**, etwa `list-style-image` gegen `background-image`. Eigene
  Icons deshalb als Maske, dann sehen beide gleich aus.
- **Zusammengehörige Knöpfe** wie Mikrofon und sein Menüpfeil: ein Kasten ohne Lücke, innere Ecken 0,
  `margin-left: -1px` für eine gemeinsame Linie, bei Hover `z-index: 1`, damit der Akzentrahmen ganz sichtbar ist.
- **Menüs nur beim Aufdecken beschneiden**: `clip-path` in einer Animation mit `backwards`, nicht dauerhaft.
  Sonst verschwinden Untermenüs.
- **Felder, die beim Öffnen wachsen**, etwa die Adressleiste in Firefox Nova um 8 px: die Variablen dafür auf 0.
- **Rahmen über Feld und Liste**: Ragt die Fläche des Felds in die Liste, den Rahmen aufteilen: oben, links und
  rechts am Feld, links, rechts und unten an der Liste.

**Schließen-Knopf bis in die Ecke**

`border-radius` beschneidet auch die Trefferfläche, und Randabstand nimmt die Ecke weg. Deshalb: Der Knopf
selbst reicht bis an den Rand, hat `border-radius: 0` und keine eigene Fläche. Der sichtbare 32-px-Kasten ist
ein `::before` an der gewohnten Stelle, das X ein `::after` darüber, beide mit `z-index` und
`pointer-events: none`. Das echte Icon bleibt mit `opacity: 0` für das Layout stehen. Unter Windows lag der
Kasten sonst über dem Icon. Ohne Pseudo-Elemente wie in Steam: Innenabstand nach oben und rechts plus gleich
großer negativer Außenabstand, Beispiel in `steam/minimal-dark-quickcss.css`.

**Native Windows-Oberflächen**

- Der Explorer Styler erreicht nur XAML. Die Seitenleiste des Explorers ist kein XAML und braucht einen
  Windhawk-Mod, der beim Zeichnen eingreift.
- Fensterknöpfe zeichnet `dwm.exe` für alle Fenster. Das Bild ist höchstens 6 px kleiner als der Knopf: Bei
  30-px-Knöpfen normaler Fenster ist der Kasten 24 px, im Explorer mit 40-px-Knöpfen 32 px.
- Mods in `dwm.exe` wirken systemweit, auch im Editor. Tabellen, die sich Daten zu Fenstern oder Bildern
  merken, brauchen eine Obergrenze mit Verdrängen des ältesten Eintrags, sonst teilen sich neue Fenster einen
  Platz und bekommen falsche Maße.

## Nutzerentscheidungen

Diese Punkte hat der Nutzer ausdrücklich so gewollt, sie gelten vor Skill und Theme-CSS:

- Menürahmen `#121212`, nicht `#393939` wie im Theme-CSS.
- Kein Schatten an Menüs, Popups, Dialogen.
- Navigationspunkte rücken bei Hover nicht ein, nur der aktive rückt 6 px ein. In Steam behebt das der
  Quick-CSS-Block, in Discord gilt es so.
- Eingabefelder mit vollem Akzentrahmen statt nur einer Kante links.
- Tabs mit 5 px Ecken, Leiste `#191919`, Tabs `#121212`, der aktive mit grauem Rahmen und Text plus Linie im
  Akzent, X nur bei Hover.
- Alle Icons in Titel- und Werkzeugleisten als Kästen, grau in Ruhe, Akzent bei Hover.
- Icons in Eingabefeldern und Ordner-Icons von Lesezeichen immer im Akzent.
- Statusanzeigen wie Stream- oder Sprach-Badge: graue Fläche `#2e2e2f`, Icon in Läuft-Grün.
- Server-, App- oder Spiel-Icons ohne Akzentrahmen, Auswahl nur über eine Leiste links im Akzent.
- Gruppenköpfe ohne Verlauf. Kategorien mit grauem Text und einer Akzentlinie so breit wie der Name.
- Datumslinien im Akzent, nur die Linie für Ungelesenes rot.
- Wird nur Verhalten repariert, etwa eine Klickfläche, bleibt das Aussehen Pixel für Pixel gleich.

## Arbeitsweise mit dem Nutzer

- Er testet unter Windows im echten Programm und schickt Screenshots. Screenshots messen, nicht schätzen:
  `convert bild.png -format %c histogram:info:- | sort -rn | head` für Farben, `convert bild.png txt:-` für
  Pixel und Maße. Gemessene Werte exakt übernehmen und in der Antwort nennen.
- Bei fremden Programmen mit DOM, etwa Discord: früh nach dem echten DOM fragen, er kann DevTools öffnen.
  Drei blinde Versuche nach geratenen Klassen sind einmal gescheitert.
- `raw.githubusercontent.com` cached etwa 5 Minuten. Online-Themes zeigen eine Änderung erst danach.
- Ungetestetes als ungetestet kennzeichnen, in README und Antwort.
- Er merged Pull Requests selbst.

## Aufbau des Repos

| Ordner | Programm | Womit |
|---|---|---|
| `steam/` | Steam | Quick-CSS-Block für Millennium über dem Original-Theme |
| `explorer/` | Windows-11-Explorer | Explorer-Styler-Config und zwei Windhawk-Mods |
| `firefox/` | Firefox | `userChrome.css`, `userContent.css`, `md-farben.css`, 16 Theme-XPIs über `themes/build.py` |
| `discord/` | Discord | Theme für Vencord und BetterDiscord, Online-Link auf `main` |

Eine neue App bekommt:

- einen eigenen Ordner mit kleingeschriebenem Namen und eine `README.md` darin
- oben in der Theme-Datei die Einstellungen: Akzent mit allen Presets, `--md-radius`, Schrift, OLED-Block,
  oder eine eigene Datei dafür wie `md-farben.css`
- eine Zeile in der Projekttabelle der Haupt-`README.md`

Die README einer App, auf Deutsch, nach dem Muster der vorhandenen: kurz, was sie ändert, als Tabelle
"Stelle · Aussehen", dann Installieren in nummerierten Schritten, dann "Farbe, Ecken, OLED", dann Hinweise
oder Grenzen und was getestet ist. Vorbild nennen: Design nach Minimal Dark for Steam von SaiyajinK. Bei
Forks Autor und Lizenz des Originals nennen.

Commits auf Deutsch im Muster `App: was sich ändert`, etwa `Discord: Suchleiste mit Akzentrahmen bei Hover`.
Kommentare im Code auf Deutsch und mit Nummern-Abschnitten wie in `discord/minimal-dark.theme.css`.

## Bekannte Abweichungen

Stand 30.12.2026, noch nicht nachgezogen:

- `firefox/chrome/md-farben.css` hat `--md-menu-border: #393939` statt `#121212`.
- `firefox/chrome/userContent.css` gibt der Seitenleiste zum Anpassen auf der Neuer-Tab-Seite
  `--md-popup-shadow`.
- Senkrechte Tabs in Firefox rücken bei Hover 2 px ein.
- Explorer-Fensterknöpfe: Im Editor war Minimieren 24 px und höher als Maximieren und Schließen mit 32 px.
  Version 0.5.2 soll das beheben, ungetestet.

## Prüfen vor dem Abgeben

1. Alle Rahmen 1 px in `#262626`, Fensterknöpfe `#2e2e2f`, Menüs `#121212`, überall dieselbe Eckenrundung?
2. Hover färbt Rahmen, Text und Icon im Akzent, kein Icon wird weiß? Genau ein Punkt oder Reiter aktiv?
3. Keine Schatten, keine Akzentflächen, Verläufe nur in Listenzeilen?
4. Eingabefelder `#262626` mit vollem Akzentrahmen bei Hover und Fokus? Aufgeklappte Liste bündig, ohne Sprung?
5. Leisten 40 px, Kästen 32 px mit 3 px Abstand und auf einer Höhe?
6. Nichts blitzt hell auf, nichts springt beim Hovern oder Öffnen?
7. Schließen-Knopf per Klick in die rechte obere Ecke erreichbar?
8. Texte kurz, ohne Klammern und Emojis?
9. Akzent, Ecken und OLED an einer Stelle umstellbar und in der README erklärt?
10. Liegt ein Steam-Screenshot vor: Farben und Maße nachgemessen?

Wenn sich die Oberfläche rendern lässt, Screenshots machen, auch von Hover, Fokus, offenen Menüs und
deaktivierten Knöpfen.
