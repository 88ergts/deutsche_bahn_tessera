# Deutsche Bahn Departures for Tessera

A Tessera plugin that displays upcoming German public-transport connections between a configurable origin and destination.

## Features

- Selected route title at the top of the tile.
- Supported **arrow right bold outline** display icon between the title and route text.
- Visual gap after the train badge and subtle separators between departures.

- Tile can grow up to 8x8 cells, including a full 8x8 display.
- Typography and row spacing adapt to the selected tile size.

- Searchable origin and destination station selection in the Tessera app.
- Four-column departure table: colored **Zug-Nr.** badge, **Gleis**, **Richtung** (actual destination of the vehicle), **Uhrzeit**. All four values use the same tile-scaled font size.
- Refreshes timetable data every 60 seconds.
- Supports direct connections (`Maximum changes = 0`) or connections with transfers.

## Installation

1. Copy this folder to `/config/tessera-plugins/deutsche_bahn/` in Home Assistant.
2. Reload local plugins in Tessera and build the plugin.
3. Add the **Connections** tile in Layout.
4. Select origin and destination stations using the search fields.

## Data note

The direction is read from `transportation.destination.name`, the destination of the actual public-transport service, rather than the destination of the requested journey. The displayed train identifier uses `transportation.disassembledName` (for example `S3`).

## Privacy

The selected origin and destination stop IDs are sent to `www.efa.de`. No credentials or API key are used.

## Icon implementation

The route title uses Tessera's plugin API helper `tessera::ui::icon(uint32_t)` with the supported icon codepoint `0xF09C2` (`arrow right bold outline`). This draws the icon from the screen's built-in icon font; it does not depend on rendering the unsupported Unicode arrow character `→` in a text font.

## Limitations

EFA may omit platform or realtime data for individual departures. The table's readability depends on the available tile size. The external API may change.

## License

MIT
