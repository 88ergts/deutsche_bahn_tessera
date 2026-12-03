# Deutsche Bahn Departures for Tessera

A Tessera plugin that displays upcoming German public-transport connections between a configurable origin and destination.

## Features

- Selected route title at the top of the tile.
- Plain-text **`->`** separator between the selected origin and destination.
- Tile can grow up to 8x8 cells, including a full 8x8 display.
- Typography adapts to the selected tile size.
- Look-ahead window is configurable from 1 to 24 hours (default: 6).
- Shows only the next departure time at the selected origin for the selected destination.
- The route search can include up to two changes, but transfer details are neither sent to the tile nor displayed.

- Searchable origin and destination station selection in the Tessera app.
- Refreshes timetable data every 60 seconds.

## Installation

1. Copy this folder to `/config/tessera-plugins/deutsche_bahn/` in Home Assistant.
2. Reload local plugins in Tessera and build the plugin.
3. Add the **Connections** tile in Layout.
4. Select origin and destination stations using the search fields.

## Data note

EFA returns a journey as an ordered list of legs. The plugin uses only the first leg's planned or estimated departure time at the selected origin. Later legs, transfer details, platforms, and destination-arrival data are ignored.

## Privacy

The selected origin and destination stop IDs are sent to `www.efa.de` using EFA's global-ID input format. No credentials or API key are used.

## Icon implementation

The route title uses the ASCII text `->` between separate origin and destination labels, so it does not depend on an icon font.

The look-ahead option checks the next EFA departure against the screen clock. Station searches cap EFA results at 20. Connection requests ask for one journey with up to two changes, exclude nearby assigned stops, and disable coordinate sequences, path descriptions and maps. The tile receives only the first leg's departure time, keeping the response well below Tessera's 64 KB fetch-response cap.

## Limitations

EFA may omit realtime data for an individual departure. The external API may change.

## License

MIT
