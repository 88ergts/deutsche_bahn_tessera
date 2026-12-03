# Deutsche Bahn Abfahrten für Tessera

Das Plugin zeigt bis zu fünf Verbindungen aus der Home-Assistant-Integration [DB Info](https://github.com/EiS94/db_info) an. Jede Tessera-Kachel wählt ihren eigenen Routen-Sensor. Du kannst daher mehrere verschiedene DB-Info-Routen in getrennten Kacheln anzeigen.

Die Darstellung orientiert sich an der DB Info Card: kompakte Zeilen, farbige Zug-Kennzeichnungen, Gleis, Dauer, Umstiege und die aktuelle Abfahrtszeit. Bei Verspätung zeigt die Kachel die prognostizierte Zeit und die Abweichung. Das Layout skaliert bis 8×8 und zeigt abhängig von der Kachelgröße mehrere Abfahrten derselben Route. Jede Kachel kann zugleich eine andere Route verwenden.

## Datenquelle vorbereiten

DB Info stellt je Route fünf Sensoren bereit, deren Attribute Namen mit Leerzeichen enthalten. Tessera kann aus Sicherheits- und Größenlimits nur ausdrücklich benannte, normalisierte Entitätsattribute lesen. Deshalb erzeugt diese Vorlage je DB-Info-Route einen kleinen Template-Sensor mit gleichnamigen Listen für die fünf Verbindungen.

1. Installiere und richte die DB Info-Integration ein. Sie erzeugt fünf Sensoren je Route, normalerweise mit Endungen `_verbindung_1` bis `_verbindung_5`.
2. Kopiere [`home_assistant/db_info_route_template.yaml`](home_assistant/db_info_route_template.yaml) in deine Home-Assistant-Konfiguration.
3. Ersetze die fünf Beispiel-Entity-IDs durch die IDs der Sensoren einer Route. Benenne den Template-Sensor passend zur Route. Erstelle einen solchen Template-Sensor pro Route, die du auf Tessera anzeigen möchtest.
4. Lade die Template-Entitäten in Home Assistant neu.

## Tessera

1. Kopiere diesen Ordner nach `/config/tessera-plugins/deutsche_bahn/`.
2. Installiere bzw. baue das Plugin in Tessera neu.
3. Füge pro Route eine **Verbindungen**-Kachel hinzu.
4. Wähle im Kachel-Inspektor den passenden Template-Sensor **DB Info Tessera – …** aus. Jede Kachel kann einen anderen Route-Sensor verwenden.
5. Stelle Zahl der Abfahrten und den Zeitraum in die Zukunft für jede Kachel separat ein.

Tessera liest nur die normalisierten Attribute des ausgewählten Template-Sensors. Es fragt selbst keine externe Fahrplan-API ab und benötigt keinen DB-API-Schlüssel.

## Template-Sensor

Die mitgelieferte YAML-Datei enthält ein vollständiges Beispiel. Sie baut `lines`, `departure_times`, `real_times`, `platforms`, `durations`, `transfers`, `problems` und `sources` aus den fünf DB-Info-Sensoren. Details der Route werden nicht als große JSON-Blöcke an Tessera gesendet.

## Lizenz

MIT
