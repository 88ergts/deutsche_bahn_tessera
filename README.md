# Deutsche Bahn Departures for Tessera

A Tessera plugin that displays upcoming German public-transport connections between a configurable origin and destination.

## Features

- Selected route title at the top of the tile.
- Plain-text **`->`** separator between the selected origin and destination.
- Visual gap after the train badge and subtle separators between departures.

- Tile can grow up to 8x8 cells, including a full 8x8 display.
- Typography and row spacing adapt to the selected tile size.
- Look-ahead window is configurable from 1 to 24 hours (default: 6).
- Up to four upcoming connections are requested to stay below Tessera's 64 KB per-fetch response limit; the tile displays as many as fit its available height.

- Searchable origin and destination station selection in the Tessera app.
- Four-column departure table: colored **Zug-Nr.** badge, **Gleis**, **Richtung** (actual destination of the vehicle), **Uhrzeit**. All four values use the same tile-scaled font size.
- Refreshes timetable data every 60 seconds.
- Supports direct connections and journeys with up to two changes. Transfer journeys show the sequence of train numbers (for example `S1+RE42+RB33`) and the selected destination.

## Installation

1. Copy this folder to `/config/tessera-plugins/deutsche_bahn/` in Home Assistant.
2. Reload local plugins in Tessera and build the plugin.
3. Add the **Connections** tile in Layout.
4. Select origin and destination stations using the search fields.

## Data note

EFA returns a journey as an ordered list of legs. The plugin keeps each journey together, reads the departure and platform from its first leg, and displays the vehicle numbers of its successive legs. The direction column shows the selected destination, including for journeys with transfers.

## Privacy

The selected origin and destination stop IDs are sent to `www.efa.de` using EFA's global-ID input format. No credentials or API key are used.

## Icon implementation

The route title uses the ASCII text `->` between separate origin and destination labels, so it does not depend on an icon font.

The look-ahead option filters the returned, time-sorted EFA departures against the screen clock. Station searches cap EFA results at 20. Connection requests ask for at most four journeys with up to two changes, exclude nearby assigned stops, and disable coordinate sequences, path descriptions and maps that the tile does not use. These limits keep EFA replies smaller than Tessera's 64 KB fetch-response cap. The number visible at once also depends on the tile's height.

## Limitations

EFA may omit platform or realtime data for individual departures. The table's readability depends on the available tile size. The external API may change.

## License

MIT
