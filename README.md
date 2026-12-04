# Deutsche Bahn Abfahrten für Tessera

Das Plugin zeigt bis zu fünf Abfahrten aus der Home-Assistant-Integration [DB Info](https://github.com/EiS94/db_info) in einer Tessera-Kachel an. Jede Kachel ist an genau ein DB-Info-Gerät gebunden. Die fünf Sensoren „Verbindung 1“ bis „Verbindung 5“ dieses Geräts werden automatisch den fünf Verbindungsfeldern zugeordnet. Damit lassen sich mehrere Routen in getrennten Kacheln anzeigen.

Das Layout orientiert sich an der DB Info Card: farbige Zug-Kennzeichnungen, Gleis, Dauer, Umstiege und Abfahrtszeit. Das Layout skaliert bis 8×8. Die Zugspalte nutzt mehr Breite als die Dauer-/Umstiegsspalte. Lange Zugnamen laufen innerhalb der farbigen Kennzeichnung als Laufschrift; kurze Namen bleiben zentriert stehen. Die Uhrzeit zeigt, wenn verfügbar, die Echtzeit-Abfahrt: grün bei pünktlich oder früher, gelb bis einschließlich fünf Minuten Verspätung, rot bei mehr als fünf Minuten. Anzahl der Abfahrten, Vorschauzeitraum und Gehzeit zum Bahnhof lassen sich je Kachel einstellen. Die Gehzeit blendet Züge aus, deren tatsächliche (oder ersatzweise geplante) Abfahrt vor dem Ende des Fußwegs liegt. Tessera stellt Zahlenoptionen als Minus/Wert/Plus-Regler dar.

## Kompatibilität

Die Geräteauswahl verwendet Tessera-Manifest-API 0.26 (`from_device`). Diese Funktion ist in Tessera ab API 0.26 enthalten. Tessera 0.4.112 verwendet API 0.29 und unterstützt sie daher.

DB Info liefert einige Attribute mit Leerzeichen und Großbuchstaben, etwa „Departure Time“ und „Name“. Tessera kann Attribute nur über normalisierte Namen wie `departure_time` und `line` anfordern. Die mitgelieferte Datei `home_assistant/db_info_sensor_aliases/sensor.py` ergänzt solche Aliase, bewahrt aber die ursprünglichen DB-Info-Attribute. Ohne diese Ergänzung kann Tessera zwar die Sensoren auswählen, aber nicht alle Tabellenwerte lesen.

## DB Info vorbereiten

1. Installiere und richte die DB Info-Integration ein. Pro Route legt sie ein Gerät mit fünf Sensoren „Verbindung 1“ bis „Verbindung 5“ an.
2. Sichere die vorhandene Datei `custom_components/db_info/sensor.py`.
3. Ersetze sie durch die mitgelieferte `home_assistant/db_info_sensor_aliases/sensor.py`.
4. Starte Home Assistant neu. Prüfe bei einem Sensor der Route, dass neben den bisherigen Attributen auch `route`, `line`, `departure_time`, `actual_departure_time`, `departure_platform`, `duration`, `transfers`, `problems` und `source` vorhanden sind.

## Tessera einrichten

1. Kopiere den Ordner `deutsche_bahn` nach `/config/tessera-plugins/deutsche_bahn/`.
2. Installiere oder baue das Plugin mit Tessera neu.
3. Füge eine **Verbindungen**-Kachel hinzu.
4. Wähle im Feld **DB-Info-Gerät auswählen** das Gerät der Route, zum Beispiel **Home -> Essen Hbf**. Tessera setzt daraufhin die fünf Sensoren Verbindung 1 bis Verbindung 5 ein. Du musst keinen einzelnen Verbindungssensor als Gerät auswählen.
5. Stelle Zahl der Abfahrten und den Zeitraum in die Zukunft für diese Kachel ein.
6. Wiederhole die Schritte für jede weitere Route. Jede Kachel erhält das passende DB-Info-Gerät.

Das Plugin fragt keine externe Fahrplan-API ab und benötigt keinen zusätzlichen API-Schlüssel. Die Verbindungssensoren und ihre Werte kommen aus DB Info.

## Lizenz

MIT
