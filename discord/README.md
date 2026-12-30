# Minimal Dark für Discord

Discord im Stil von Minimal Dark, dem Steam-Theme von SaiyajinK: fast schwarze Flächen, Spalten durch 1-px-Linien getrennt, Kästen mit 5 px Ecken, graue Icons und eine Akzentfarbe, die erst bei Hover, Fokus oder Auswahl auftaucht. Gebaut für [Vencord](https://vencord.dev), läuft auch mit BetterDiscord.

## Was das Theme ändert

| Stelle | Aussehen |
|---|---|
| Titelleiste | `#191919`, 40 px hoch. Zurück, Vor, Lupe, alle Icons rechts und die Fensterknöpfe als 32-px-Kästen mit 3 px Abstand wie in Steam, Pfeile wie im Firefox-Theme, Schließen bei Hover rot und bis in die Fensterecke klickbar |
| Spalten | Alles `#121212`, getrennt durch Linien `#262626` statt abgerundeter Panels |
| Serverliste | Icons als Kästen mit 5 px Ecken, Auswahl nur über die Leiste links im Akzent. Stream- und Sprach-Badge grau mit Icon in Läuft-Grün `#06e39d` |
| Kanäle, DMs, Mitglieder | Zeilen wie die Spieleliste: grau, ungelesen hell, Hover mit Ausblend-Verlauf und Text im Akzent, Auswahl im Akzent. Kategorien ohne eigene Fläche, unter dem Namen eine Linie im Akzent |
| Kopfzeile | 48 px wie der Servername links, beide Linien auf einer Höhe. Icons rechts als 32-px-Kästen, Suchfeld grau mit Lupe im Akzent |
| Tabs | Wie im Firefox-Theme: Leiste `#191919`, Tabs als Kästen `#121212`, X nur bei Hover. Der offene Tab hat Text und Linie im Akzent |
| Chat | Eingabe `#262626`, 40 px hoch, mit vollem Akzentrahmen bei Hover und Fokus, Icons darin als Kästen, Leiste für neue Nachrichten grau mit Schrift im Akzent, Erwähnungen mit Kante im Akzent, Einbettungen als Karten, Reaktionen als Kästen |
| Menüs, Tooltips | Wie das Steam-Menü: Fläche `#262626`, Rahmen `#121212`, Einträge mit Kante links, Hover im Akzent, kein Schatten |
| Schaltflächen | Hauptaktion `#2e2e2f` mit Text im Akzent, bei Hover gefüllt. Sonst Kasten mit Akzentrahmen bei Hover |
| Einstellungen | Navigation als Kästen wie die Einstellungs-Tabs in Steam, Hover ohne Springen, der aktive Eintrag rückt ein |
| Schalter, Checkboxen | Rahmen und Haken im Akzent, keine großen Akzentflächen |

## Installieren mit Vencord

**Online, aktualisiert sich selbst:**

1. Discord öffnen, **Einstellungen** → **Vencord** → **Themes** → Reiter **Online Themes**.
2. Diese Adresse in das Feld eintragen, eine Adresse pro Zeile:
   ```
   https://raw.githubusercontent.com/derBarbar03/minimal-dark-everywhere/main/discord/minimal-dark.theme.css
   ```

**Lokal:**

1. **Einstellungen** → **Vencord** → **Themes** → Reiter **Local Themes** → **Open Themes Folder**.
2. `minimal-dark.theme.css` in den Ordner kopieren.
3. In der Liste den Haken bei **Minimal Dark** setzen.

Mit BetterDiscord die Datei in den Themes-Ordner legen und das Theme einschalten.

## Farbe, Ecken, OLED

Lokal direkt oben in `minimal-dark.theme.css` ändern. Beim Online-Theme stattdessen in Vencord unter **Themes** → **Local Themes** → **Edit QuickCSS** eintragen, zum Beispiel:

```css
:root {
  --md-accent: #0078d4 !important;   /* Akzent, Standard Orange #ca5010 */
  --md-radius: 0px !important;       /* Ecken: 0px eckig, 5px Standard, 10px runder */
}
```

- **Akzent:** Zur Wahl stehen in der Datei Orange, Rot, Pink, Lila, Blau, Cyan, Grün und Gold. `AccentColor` übernimmt die Windows-Farbe, falls Discord sie liefert. Das ist nicht geprüft.
- **Schrift:** Motiva Sans wie in Steam, wenn sie installiert ist, sonst Segoe UI. Ändern über `--md-font`.
- **OLED:** Den auskommentierten Block unter den Einstellungen einkommentieren. Beim Online-Theme die Zeilen in QuickCSS kopieren und jeweils `!important` anhängen.

## Hinweise

- Die Farben laufen über Discords eigene Variablen und überstehen Discord-Updates. Formen, Rahmen und Kästen brauchen Discords Klassennamen. Die stammen vom Dezember 2026 und haben die Form `name_AbC123`.
- Ändert Discord die Klassennamen, bleiben die Farben, aber Kästen und Rahmen fallen weg. Nachziehen lässt sich das mit [Update-Classes](https://github.com/SyndiShanX/Update-Classes) und der dort gepflegten Liste.
- Die Fensterknöpfe gibt es nur in der Desktop-App unter Windows mit Discords eigener Titelleiste.
- Profile mit eigenem Nitro-Design behalten ihre Farben.
