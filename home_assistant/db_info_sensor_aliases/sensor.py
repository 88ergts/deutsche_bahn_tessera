"""DB Info connection sensors with additional Tessera-compatible aliases.

Replace the matching sensor.py in custom_components/db_info with this file.
It preserves the original DB Info attributes and adds normalized aliases.
"""

from __future__ import annotations

import json

from homeassistant.helpers.entity import Entity
from homeassistant.helpers.update_coordinator import CoordinatorEntity

from .const import DEFAULT_MAX_CONNECTIONS
from .entity import build_device_info


async def async_setup_entry(hass, entry, async_add_entities):
    coordinator = entry.runtime_data
    sensors = [DBTrainSensor(coordinator, entry, i) for i in range(DEFAULT_MAX_CONNECTIONS)]
    async_add_entities(sensors, True)


class DBTrainSensor(CoordinatorEntity, Entity):
    _attr_has_entity_name = True

    def __init__(self, coordinator, entry, index):
        super().__init__(coordinator)
        self.entry = entry
        self.index = index
        self._attr_icon = "mdi:train"
        self._attr_device_info = build_device_info(entry)
        self._attr_name = f"Verbindung {index + 1}"
        self._attr_unique_id = f"db_info_{entry.entry_id}_{index + 1}"

    @property
    def state(self):
        journeys = self.coordinator.data or {}
        entries = journeys.get("journeys") or {}
        journey = entries.get(self.index) or entries.get(str(self.index))
        if journey:
            return journey.get("Departure Time Real") or journey.get("Departure Time")
        return None

    @property
    def extra_state_attributes(self):
        journeys = self.coordinator.data or {}
        entries = journeys.get("journeys") or {}
        journey = entries.get(self.index) or entries.get(str(self.index))
        if not journey:
            return {}

        # Keep DB Info's original public attributes unchanged.
        attributes = {
            "Departure": journey.get("Departure"),
            "Arrival": journey.get("Arrival"),
            "Departure Time": journey.get("Departure Time"),
            "Departure Time Real": journey.get("Departure Time Real"),
            "Arrival Time": journey.get("Arrival Time"),
            "Arrival Time Real": journey.get("Arrival Time Real"),
            "Duration": journey.get("Duration"),
            "Name": journey.get("Name"),
            "Transfers": journey.get("Transfers"),
            "Problems": journey.get("Problems"),
            "Details": journey.get("Details"),
            "Source": journey.get("Source"),
        }

        # Tessera can request normalized attribute names. Extract the first
        # leg's platform from DB Info's Details JSON and expose small values.
        details = journey.get("Details")
        if isinstance(details, str):
            try:
                details = json.loads(details)
            except (TypeError, ValueError):
                details = []
        first_leg = next((leg for leg in details or [] if isinstance(leg, dict)), {})
        attributes.update(
            {
                "route": self.entry.title,
                "line": journey.get("Name") or "",
                "departure": journey.get("Departure") or "",
                "arrival": journey.get("Arrival") or "",
                "departure_time": journey.get("Departure Time"),
                "actual_departure_time": journey.get("Departure Time Real"),
                "arrival_time": journey.get("Arrival Time"),
                "duration": journey.get("Duration") or "",
                "departure_platform": first_leg.get("Departure Platform") or "",
                "transfers": journey.get("Transfers") or 0,
                "problems": journey.get("Problems") or "",
                "source": journey.get("Source") or "",
            }
        )
        return attributes
