# Fassungen der Schnittstelle

Hier geht es um die Sprache, also `dsa_script 1.0`. Die Version des einzelnen Abenteuers ist etwas anderes: [Neue Version, alte Spielstände](spielstaende.md).

Jedes Abenteuer sagt, womit es arbeitet:

```
dsa_script 1.0
```

Die Zeile muss in `start.abt` stehen und gilt für alle Dateien des Abenteuers. Andere Dateien dürfen sie wiederholen. Nennt eine davon eine andere Fassung, lädt das Spiel das Abenteuer nicht. Fehlt sie oder kennt das Spiel die Fassung nicht, lädt es das Abenteuer nicht und sagt warum.

## Was zugesagt ist

| Änderung | Neue Fassung | Alte Abenteuer |
|---|---|---|
| neuer Befehl, Merker oder neues Ereignis | 1.1 | laufen unverändert. Sie sehen das Neue nicht, deshalb stören auch gleiche eigene Namen nicht |
| neuer fester Name (`gegenstand.…`) | keine | laufen unverändert |
| Befehl fällt weg, heißt anders, braucht andere Angaben oder tut etwas anderes | 2.0 | laufen unverändert, solange das Spiel 1.x noch anbietet |
| Fehler behoben | keine | verhalten sich richtig statt falsch |

Zugesagt sind [befehle.md](befehle.md), [namen.md](namen.md), [ereignisse.md](ereignisse.md) und die Sprache selbst ([sprache.md](sprache.md)). Die 1.0 ist seit 16.12.2026 festgeschrieben: `Nativ/abenteuer/schnittstelle_1.0.txt`. Was dort steht, ändert sich nicht mehr, Neues kommt als 1.1.

## 1.1, noch offen

1.1 ist begonnen und noch nicht festgeschrieben: Was hier steht, kann sich bis dahin ändern. Ein Abenteuer, das es nutzt, schreibt `dsa_script 1.1`.

| Neu | Wofür |
|---|---|
| `springe(feld, blick)` | stellt die Gruppe auf ein Feld des Dungeons, auch auf einer anderen Ebene. So lassen sich Räume auf eigene Ebenen legen und durch das Skript verbinden, etwa eine Drehzelle, deren Tür je nach Stellung in einen anderen Gang führt. `versetze` bleibt auf derselben Ebene |
| `bilder` als Block im Dungeon | wählt den Satz der Wände nach Merkern, etwa je Ebene: `zurück "holz"`, `"marmor"` oder `"stein"`. Ändert sich die Antwort, lädt das Spiel die Wände sofort neu |
| `ressourcen.name`, `icon`, `karte` | `ressourcen.json` gibt Dateien nur Namen (`"pistole": "bilder/pistole.png"`), das Skript nutzt sie bei `bild`, `gesicht`, `icon` im Gegenstand, `karte` und `bilder` im Dungeon, siehe [Bilder](bilder.md#eigene-bilder-und-porträts). Die alte Form mit Gruppen gilt weiter |
| `bilder marmor ressourcen.wand` im Dungeon | eigene Wandbilder als PNG aus einem Ordner (`wand_00.png` …), siehe [Wandbilder](bilder-technik.md#wandbilder-der-dungeons). Wählt der Block `bilder` einen anderen Satz, gelten dafür die Bilder des Spiels |
| `kürzel` | Kürzel des Abenteuers. Jeder eigene Gegenstand heißt damit auch `gegenstände.<kürzel>.<name>` |
| `kennt` | Gegenstand eines anderen Abenteuers, mit eigenem `benutzbar` und `bei gegenstand_benutzt`. Siehe [Gegenstände über Abenteuer hinweg](gegenstaende-figuren.md#gegenstände-über-abenteuer-hinweg) |
| `texte.name`, `sprache`, `sprache_jetzt` | Texte aus `texte_de.json`, Übersetzungen in `texte_en.json` usw., siehe [Texte und Sprachen](texte.md) |
| `namen.name` | Namen aus `namen.json`, im Skript und in den JSON-Dateien, ebenso `"texte.name"` in den JSON-Dateien, siehe [Texte und Sprachen](texte.md#namenjson) |
| ausgeschriebene Eigenschaften | `eigenschaften.gewandtheit` neben `eigenschaften.ge` usw. Gilt auch in 1.0, neue feste Namen stören niemanden |
| HELDEN ÜBERNEHMEN | `abenteuer_ende` legt die Gruppe ab, ein anderes Abenteuer nimmt sie beim Start auf, mit Steckbriefen der eigenen Gegenstände |

Nicht an die Fassung gebunden, gilt also auch in 1.0: eigene Gegenstände in `inhalt` und eigene Gegenstandsbilder in `ressourcen.json`.

Feste Felder wie `feld(1, 3, 4)` rechnet die Übersetzung gleich aus. Darum weiß die Prüfung, wohin ein `springe` führt, und meldet die Felder dort nicht als unerreichbar.
