# Changelog

## 0.4.13
- Simplifies the tile to the route title and the next departure time at the selected origin.
- Requests one best journey while still allowing up to two changes internally; only its first leg's departure time is returned and shown.
- Removes transfer, platform, direction and train-sequence details from the tile data and display.

## 0.4.12
- Requests three journeys and omits EFA's extra interchange legs, which carried no vehicle number and inflated the response.
- Keeps the train-bearing legs of transfer journeys while staying below Tessera's 64 KB cap in the measured Essen West S → Düsseldorf Rath Mitte S request.

## 0.4.11
- Sends selected EFA global stop IDs with `type_origin=any` and `type_destination=any`, as required by the EFA point-ID format.

## 0.4.10
- Prevents oversized EFA journey responses by disabling coordinate sequences, path descriptions and generated maps, which the tile does not use.
- Requests only the selected origin and destination stops, without nearby assigned stops.
- Keeps the four-journey, two-change caps introduced in 0.4.9.

## 0.4.9
- Fixes Tessera's 64 KB fetch-response rejection for broad station searches by capping EFA StopFinder results at 20.
- Reduces the EFA trip request to four journeys and at most two changes, and removes the unrelated individual-transport option to keep responses within Tessera's fetch limit.
- Keeps the future-hours setting and all existing tile rendering and stale-data behavior.

## 0.4.8
- Keeps the last successful departures visible when a later EFA refresh fails, and marks them as stale.
- Shows the service error only when there are no usable departures left on the tile.

## 0.4.7
- Updates the plugin preview references to the new journey fields so the manifest validator accepts them.

## 0.4.6
- Fixes the manifest syntax so Tessera can load the plugin.
- Updates the preview examples to use the complete-journey data format.

## 0.4.5
- Keeps each EFA journey together and shows the train numbers of its successive legs, instead of treating its first leg as the whole connection.
- Shows the selected destination as the direction for each complete journey.
- Limits the selectable number of changes to four so the route display can represent the full sequence.

## 0.4.4
- Replaces the route icon with the plain-text separator `->` between the selected origin and destination.

## 0.4.3
- Places the supported route arrow between separate origin and destination labels.
- Adds a configurable 1–24 hour look-ahead window for displayed departures (default: 6 hours).
- Allows up to 12 fetched connections, with 8 by default, so the look-ahead window can include more departures.

## 0.4.2
- Uses the same readable, tile-scaled font for every departure data field: train number, platform, direction and time.
- Replaces the unsupported route-title arrow character with Tessera's supported `arrow right bold outline` display icon.
- Uses the Tessera plugin API `tessera::ui::icon(uint32_t)` to render icon codepoint `0xF09C2`.

## 0.4.1
- Moved the selected route title to the top of the tile.
- Added spacing between the train badge and platform column.
- Added subtle separators between departure rows.

## 0.4.0
- Allows tile sizes up to 8x8 cells (full 8x8 display grid).
- Scales table typography and row height with the tile's grid footprint.
- Uses the larger fixed screen fonts on larger tiles and smaller fonts on compact tiles.

## 0.3.2
- Increased table header and row text size for better readability.
- Increased row spacing and adjusted column widths for the larger typography.

## 0.3.1
- Restored the colored train-number badge in the first table column.
- Restored the EFA `transportation.name` field for reliable train labels.

## 0.3.0
- Redesigned the connections tile as a four-column departure table.
- Shows line, platform, actual vehicle destination and departure time.
- Uses the EFA transportation destination instead of the journey leg destination.

## 0.2.0
- Added searchable station selection in the Tessera app.
- Uses EFA stop IDs for journey requests.

## 0.1.0
- Initial beta version.
