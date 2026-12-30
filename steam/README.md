# Steam

Ergänzung für das Steam-Theme [Minimal Dark von SaiyajinK](https://github.com/SaiyajinK/Minimal-Dark-for-Steam),
das über [Millennium von Steambrew](https://steambrew.app) läuft
([Quellcode](https://github.com/SteamClientHomebrew/Millennium)).

`minimal-dark-quickcss.css` ändert das Theme nicht, sondern legt sich darüber:

| Stelle | Was der Block macht |
|---|---|
| Schließen-Knopf oben rechts | Klickbereich reicht bis in die Fensterecke, Aussehen bleibt gleich |
| Reiter in der Topbar (Store, Library, Community, Profil) | Text und Icon springen beim Hover nicht mehr nach oben |
| Seitenleisten in den Einstellungen (Steam und Millennium) | Der Eintrag unter der Maus wird nicht größer, rückt nicht ein und schiebt die anderen nicht nach unten |

## Einspielen

1. In Steam die Millennium-Einstellungen öffnen, *Quick CSS* wählen.
2. Den Inhalt von `minimal-dark-quickcss.css` einfügen und speichern.

Quick CSS bleibt bei Theme-Updates erhalten.

## Hinweise

- Millennium schreibt die Klassennamen in Theme-Dateien auf Steams aktuelle Namen um, Quick CSS aber nicht.
  Deshalb steht in jeder Regel der alte und der neue Klassenname. Ändert Steam seine Klassennamen erneut,
  greift der Block nicht mehr, das Theme selbst aber weiter.
- Die Werte sind mit den Standardeinstellungen des Themes gemessen (Version 6.8.5). Wer bei der Topbar
  Schriftgröße oder Icons umstellt, bekommt eventuell andere Werte.
