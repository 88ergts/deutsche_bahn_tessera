# Deutsche Bahn Departures for Tessera

A Tessera plugin that displays upcoming German public-transport connections between a configurable origin and destination.

## Features

- Station search/autocomplete in the Tessera tile editor in Home Assistant (not on the ESP display).
- The editor stores the selected EFA stop ID and display label; the trip planner receives the stable stop ID.
- Upcoming connections with line, first-leg destination, departure time, estimated real-time departure (when EFA supplies it), delay and platform.
- Refreshes the timetable every 60 seconds.
- Supports direct connections (`Maximum changes = 0`) or connections with transfers.

## Data source and limitations

The plugin uses the EFA rapidJSON StopFinder (`XML_STOPFINDER_REQUEST`) to search for stations and the EFA rapidJSON journey-planner endpoint (`XML_TRIP_REQUEST2`) for connections. Search requests are initiated by the Tessera editor as the user types. The ESP display does not perform station autocomplete. The plugin displays the first public-transport leg of each journey; full leg-by-leg details are not included.

EFA is an external service. Its endpoint and response schema may change, and real-time fields depend on the data supplied for a journey. This package has not been built against your particular Tessera/Home Assistant installation; verify the plugin build and test a station search after installing it.

## Installation

1. Extract this folder into `/config/tessera-plugins/deutsche_bahn/` in Home Assistant, replacing the existing plugin files.
2. In Tessera, refresh/reload the local plugins and rebuild the plugin if requested.
3. Edit the Connections tile. In **Abfahrtsort** and **Zielort**, type at least two letters and select the correct station from the suggestions.
4. Save the tile and verify that connections load.

## Privacy

The station search terms are sent to `www.efa.de` while typing. The selected EFA stop IDs are sent to the same host to retrieve timetable data. No credentials or API key are used. The plugin does not communicate with Home Assistant entities or any other host.

## License

MIT
