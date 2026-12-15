# Fassungen der Schnittstelle

Hier geht es um die Sprache, also `dsa_script 1.0`. Die Version des einzelnen Abenteuers ist etwas anderes: [Neue Version, alte Spielstände](abenteuer-bauen.md#neue-version-alte-spielstände).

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
