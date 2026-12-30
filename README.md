# minimal-dark-everywhere

Minimal Dark, das Steam-Theme von SaiyajinK, für weitere Programme.

## Windows 11 Datei-Explorer

Drei Teile für [Windhawk](https://windhawk.net), im Ordner `explorer/`:

| Datei | Was sie macht | Wie einspielen |
|---|---|---|
| `minimal-dark-explorer.yaml` | Reiter, Adressleiste, Befehlsleiste, Menüs und Symbole des Explorers | Mod *Windows 11 File Explorer Styler* installieren, Inhalt in dessen Einstellungen einfügen |
| `minimal-dark-fensterknoepfe.wh.cpp` | Minimieren, Maximieren und Schließen als 32-px-Kästen, läuft in `dwm.exe` | In Windhawk *Neuen Mod erstellen*, Code einfügen, kompilieren, ab- und wieder anmelden |
| `minimal-dark-seitenleiste.wh.cpp` | Seitenleiste: Pfeile und Trennlinien im Akzent, Pins grau, Hover mit Akzentrahmen | In Windhawk *Neuen Mod erstellen*, Code einfügen, kompilieren |

Die Akzentfarbe ist in beiden Mods `#CA5010` und lässt sich in den Einstellungen ändern. Der Explorer
Styler nimmt die Windows-Akzentfarbe.

Der Mod für die Fensterknöpfe ist ein Fork von *Caption Buttons Customizer* von grn15RenS, MIT-Lizenz.
