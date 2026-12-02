# Deutsche Bahn Departures for Tessera

A Tessera plugin that displays upcoming German public-transport connections between a configurable origin and destination.

## Features

- Configurable departure and destination stops.
- Upcoming connections with line, first-leg destination, departure time, estimated real-time departure (when EFA supplies it), delay and platform.
- Refreshes the timetable every 60 seconds.
- Supports direct connections (`Maximum changes = 0`) or connections with transfers.

## Important implementation note

Tessera's manifest fetch currently performs HTTPS **GET** requests and maps JSON responses. The DB Navigator mobile endpoint used as the primary source by the `EiS94/db_info` Home Assistant integration is a **POST** endpoint (`app.services-bahn.de/mob/angebote/fahrplan`) and therefore cannot be called directly by a normal Tessera manifest fetch.

This plugin consequently queries the EFA rapidJSON journey-planner endpoint (`www.efa.de`), which is also used as a fallback source by `db_info`. It provides German-wide public-transport journey data and real-time fields where available, but it is **not guaranteed to return exactly the same results as the DB Navigator app**. The first public-transport leg of each journey is shown in this initial version; full leg-by-leg connection details and DB Navigator parity require a small proxy/backend that can issue the DB API POST request.

## Installation

1. Copy this folder to `/config/tessera-plugins/deutsche_bahn/` in Home Assistant, next to the `esphome` folder.
2. In Tessera, open the screen's **Plugins** tab and add/build the local plugin.
3. Add the **Connections** tile in Layout.
4. Set **Abfahrtsort** and **Zielort** to station names such as `Essen Hbf` and `Düsseldorf Hbf`.

You can also put this repository in a Git repository and add its URL through Tessera's Plugins → Add with a link.

## Privacy

The configured origin and destination stop names are sent to `www.efa.de` to retrieve timetable data. No credentials or API key are used. The plugin does not communicate with Home Assistant entities or any other host.

## Limitations of version 0.1.0

- Stop names are free text; there is no station autocomplete in this first version.
- Only the first leg of each journey is represented in the compact tile.
- Delay and platform information depend on what the EFA endpoint returns for the selected trip.
- The API endpoint and its response schema are external dependencies and can change.

## License

MIT
