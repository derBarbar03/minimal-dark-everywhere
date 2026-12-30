# minimal-dark-everywhere

Minimal Dark für weitere Programme. Vorbild ist das Steam-Theme
[Minimal Dark von SaiyajinK](https://github.com/SaiyajinK/Minimal-Dark-for-Steam), wie es in Steam mit
[Millennium](https://steambrew.app) aussieht. Jedes Programm soll sich neben Steam anfühlen wie aus einem
Guss. Die Werte sind deshalb an Screenshots des Steam-Clients nachgemessen.

## Projekte

| Ordner | Programm | Womit | Anleitung |
|---|---|---|---|
| [`steam/`](steam/) | Steam | Quick-CSS-Block für Millennium, ergänzt das Original-Theme | [steam/README.md](steam/README.md) |
| [`explorer/`](explorer/) | Windows-11-Explorer | Config für den Explorer Styler und zwei Mods für Windhawk | [explorer/README.md](explorer/README.md) |
| [`firefox/`](firefox/) | Firefox | `userChrome.css` und `userContent.css`, dazu 16 Themes | [firefox/README.md](firefox/README.md) |
| [`discord/`](discord/) | Discord | Theme für Vencord und BetterDiscord | [discord/README.md](discord/README.md) |

## Der Look

Fast schwarze Flächen in wenigen Stufen, Kästen mit 1-px-Linien und 5 px Ecken statt Schatten, 3 px
Abstand zwischen Kästen, graue Linien-Icons. Die Akzentfarbe taucht erst bei Hover, Fokus oder Auswahl
auf, dann an Rahmen und Text zugleich.

| Rolle | Farbe |
|---|---|
| Hintergrund | `#121212` |
| Leiste | `#191919` |
| Fläche, Hover | `#1e1e1e` |
| Linie, Rahmen | `#262626` |
| Hover hell, Rahmen der Fensterknöpfe | `#2e2e2f` |
| Text | `#dcdcdc` |
| Text leise, Icons | `#8b929a` |
| Akzent | Windows-Akzentfarbe, sonst `#CA5010` |
| Schließen bei Hover | Fläche `#721e2c`, Rahmen `#f12446` |

Knöpfe, Reiter und Fensterknöpfe sind 32 px hohe Kästen mit 3 px Abstand, alle auf einer Höhe.
Icons werden nie weiß, sondern bei Hover in der Akzentfarbe. Schatten gibt es keine.

Die Akzentfarbe lässt sich in jedem Projekt ändern. Wo, steht in der jeweiligen Anleitung.
