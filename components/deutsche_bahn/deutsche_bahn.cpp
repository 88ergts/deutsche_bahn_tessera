#include "deutsche_bahn.h"
#include <algorithm>
#include <string>
#include <vector>

namespace esphome::deutsche_bahn {
using tessera::Font;
namespace ui = tessera::ui;

struct Connection {
  std::string line, direction, platform;
  uint32_t departure = 0, real = 0;
};

class ConnectionsTile : public tessera::Tile {
 public:
  explicit ConnectionsTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    width_ = c.width;
    height_ = c.height;

    auto origin = c.options["origin"];
    if (origin.is<JsonObjectConst>()) {
      origin_ = origin["value"] | "";
      origin_label_ = origin["label"] | "";
    } else {
      origin_ = origin | "";
      origin_label_ = origin_;
    }

    auto destination = c.options["destination"];
    if (destination.is<JsonObjectConst>()) {
      destination_ = destination["value"] | "";
      destination_label_ = destination["label"] | "";
    } else {
      destination_ = destination | "";
      destination_label_ = destination_;
    }

    count_ = c.options["count"] | 8;
    future_hours_ = c.options["future_hours"] | 6;

    // Scale typography with the tile's negotiated grid footprint.
    // Font sizes are fixed by the screen; choose the largest sensible
    // pair for the available columns and rows.
    const bool large_tile = c.columns >= 6 && c.rows >= 5;
    const bool medium_tile = c.columns >= 4 && c.rows >= 3;
    const Font data_font = large_tile ? Font::VALUE
                           : medium_tile ? Font::HEADLINE
                                         : Font::TITLE;
    const Font header_font = large_tile ? Font::TITLE
                             : medium_tile ? Font::BODY_LARGE
                                           : Font::BODY;

    const int route_h = ui::line_height(data_font) + ui::px(8);
    const int header_h = ui::line_height(header_font) + ui::px(6);
    row_h_ = ui::line_height(data_font) + ui::px(8);
    const int note_h = ui::line_height(Font::BODY);
    const int table_y = route_h + header_h;
    const int available = std::max(1, (height_ - table_y - note_h) / row_h_);
    rows_.resize(std::min(count_, available));

    // Four columns with a visible gap between the train badge and platform.
    const int badge_w = std::max(ui::px(42), width_ * 23 / 100);
    const int column_gap = ui::px(8);
    const int platform_w = std::max(ui::px(34), width_ * 14 / 100);
    const int time_w = std::max(ui::px(50), width_ * 24 / 100);
    col_x_[0] = 0;
    col_x_[1] = badge_w + column_gap;
    col_x_[2] = col_x_[1] + platform_w;
    col_x_[3] = width_ - time_w;
    col_w_[0] = badge_w;
    col_w_[1] = platform_w - ui::px(3);
    col_w_[2] = col_x_[3] - col_x_[2] - ui::px(3);
    col_w_[3] = time_w;

    // Keep the ASCII route separator between separately measured station labels.
    const std::string arrow = "->";
    const int icon_width = std::max(ui::px(18), ui::text_width(arrow, data_font));
    const int route_gap = ui::px(5);
    const int route_text_space = std::max(2, width_ - icon_width - 2 * route_gap);
    const int start_text_width = std::max(1, ui::text_width(origin_label_, data_font));
    const int destination_text_width = std::max(1, ui::text_width(destination_label_, data_font));
    const int requested_text_width = start_text_width + destination_text_width;
    const int start_width = std::max(1, route_text_space * start_text_width / requested_text_width);
    const int destination_width = std::max(1, route_text_space - start_width);

    route_start_ = ui::label(c.parent, data_font, theme::INK);
    ui::set_text(route_start_, origin_label_);
    lv_obj_set_size(route_start_, start_width, route_h);
    lv_obj_set_pos(route_start_, 0, 0);

    route_icon_ = ui::label(c.parent, data_font, theme::INK);
    ui::set_text(route_icon_, arrow);
    lv_obj_set_size(route_icon_, icon_width, route_h);
    lv_obj_set_pos(route_icon_, start_width + route_gap, 0);

    route_destination_ = ui::label(c.parent, data_font, theme::INK);
    ui::set_text(route_destination_, destination_label_);
    lv_obj_set_size(route_destination_, destination_width, route_h);
    lv_obj_set_pos(route_destination_, start_width + route_gap + icon_width + route_gap, 0);

    const char *headers[4] = {
      plugin_->text("column_line"), plugin_->text("column_platform"),
      plugin_->text("column_direction"), plugin_->text("column_time")
    };
    for (int i = 0; i < 4; ++i) {
      header_[i] = ui::label(c.parent, header_font, theme::MUTED);
      ui::set_text(header_[i], headers[i]);
      lv_obj_set_size(header_[i], std::max(1, col_w_[i]), header_h);
      lv_obj_set_pos(header_[i], col_x_[i], route_h);
      if (i == 3) lv_obj_set_style_text_align(header_[i], LV_TEXT_ALIGN_RIGHT, 0);
    }

    for (size_t i = 0; i < rows_.size(); ++i) {
      Row r;
      // Restore the colored train badge from v0.2.0, now inside column one.
      r.badge = ui::block(c.parent, theme::ACCENT);
      r.cells[0] = ui::label(r.badge, data_font, theme::ON_ACCENT);
      lv_obj_set_size(r.badge, std::max(1, col_w_[0]), row_h_ - ui::px(2));
      lv_obj_set_pos(r.badge, col_x_[0], table_y + static_cast<int>(i) * row_h_);
      lv_obj_center(r.cells[0]);

      for (int col = 1; col < 4; ++col) {
        r.cells[col] = ui::label(c.parent, data_font, theme::INK);
        lv_obj_set_size(r.cells[col], std::max(1, col_w_[col]), row_h_);
        lv_obj_set_pos(r.cells[col], col_x_[col], table_y + static_cast<int>(i) * row_h_);
        if (col == 3) lv_obj_set_style_text_align(r.cells[col], LV_TEXT_ALIGN_RIGHT, 0);
      }
      // A subtle separator below each departure row.
      r.separator = lv_obj_create(c.parent);
      lv_obj_remove_style_all(r.separator);
      lv_obj_set_style_bg_color(r.separator, ui::color(theme::MUTED), 0);
      lv_obj_set_style_bg_opa(r.separator, LV_OPA_40, 0);
      lv_obj_set_style_border_width(r.separator, 0, 0);
      lv_obj_set_style_radius(r.separator, 0, 0);
      lv_obj_set_size(r.separator, width_, ui::px(1));
      lv_obj_set_pos(r.separator, 0, table_y + static_cast<int>(i + 1) * row_h_ - ui::px(1));
      rows_[i] = r;
    }

    note_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_size(note_, width_, note_h);
    lv_obj_set_pos(note_, 0, height_ - note_h);
  }

  void on_state(JsonObjectConst data) override {
    const char *incoming_wait = data["wait"] | "";
    // Keep the last good answer if this refresh failed. Tessera reports
    // transient fetch failures per origin/destination URL; don't blank a
    // working timetable that is already on this tile.
    if (incoming_wait[0] && std::string(incoming_wait) == "failed" && !connections_.empty()) {
      stale_ = true;
      wait_ = incoming_wait;
      return;
    }

    connections_.clear();
    for (JsonObjectConst item : data["items"].as<JsonArrayConst>()) {
      Connection c;
      const char *line_keys[] = {"line0", "line1", "line2", "line3", "line4"};
      for (const char *key : line_keys) {
        const char *part = item[key] | "";
        if (!part[0]) continue;
        if (!c.line.empty()) c.line += "+";
        c.line += part;
      }
      c.direction = destination_label_;
      c.platform = item["platform"] | "";
      c.departure = item["departure"] | 0u;
      c.real = item["real"] | 0u;
      if (c.departure && !c.line.empty()) connections_.push_back(std::move(c));
    }
    std::sort(connections_.begin(), connections_.end(),
              [](const Connection &a, const Connection &b) {
                return a.departure < b.departure;
              });
    stale_ = data["stale"] | false;
    wait_ = incoming_wait;
  }

  void on_tick(uint32_t now) override {
    const uint32_t horizon_end = now ? now + static_cast<uint32_t>(future_hours_) * 3600u : UINT32_MAX;
    size_t first_visible = 0;
    while (first_visible < connections_.size() && connections_[first_visible].departure + 60 < now)
      ++first_visible;
    size_t visible_count = 0;
    while (first_visible + visible_count < connections_.size() &&
           connections_[first_visible + visible_count].departure <= horizon_end)
      ++visible_count;

    const char *why = origin_.empty() || destination_.empty() ? "configure"
                    : visible_count == 0 && !wait_.empty() ? (wait_ == "failed" ? "failed" : "waiting")
                    : visible_count == 0 ? "none" : nullptr;

    for (size_t i = 0; i < rows_.size(); ++i) {
      Row &r = rows_[i];
      if (why || i >= visible_count) {
        clear_row(r);
        continue;
      }
      const Connection &c = connections_[first_visible + i];
      std::string time = tessera::clock_text(c.real ? c.real : c.departure);
      if (c.real > c.departure + 60) {
        int delay = static_cast<int>((c.real - c.departure) / 60);
        time += " +" + std::to_string(delay);
      }
      ui::set_text(r.cells[0], c.line);
      lv_obj_set_style_opa(r.badge, LV_OPA_COVER, 0);
      ui::set_text(r.cells[1], c.platform);
      ui::set_text(r.cells[2], c.direction);
      ui::set_text(r.cells[3], time);
    }

    ui::set_text(note_, why ? plugin_->text(why)
                            : (stale_ ? plugin_->text("stale") : ""));
  }

  void on_theme() override {
    for (auto *label : header_) if (label) ui::set_color(label, theme::MUTED);
    for (auto &r : rows_) {
      if (r.badge) lv_obj_set_style_bg_color(r.badge, ui::color(theme::ACCENT), 0);
      if (r.cells[0]) ui::set_color(r.cells[0], theme::ON_ACCENT);
      for (int i = 1; i < 4; ++i) if (r.cells[i]) ui::set_color(r.cells[i], theme::INK);
    }
    if (note_) ui::set_color(note_, theme::MUTED);
    if (route_icon_) ui::set_color(route_icon_, theme::INK);
    if (route_start_) ui::set_color(route_start_, theme::INK);
    if (route_destination_) ui::set_color(route_destination_, theme::INK);
    for (auto &r : rows_) {
      if (r.separator) lv_obj_set_style_bg_color(r.separator, ui::color(theme::MUTED), 0);
    }
  }

 private:
  struct Row { lv_obj_t *badge{}; lv_obj_t *cells[4]{}; lv_obj_t *separator{}; };
  void clear_row(Row &r) {
    for (auto *cell : r.cells) if (cell) ui::set_text(cell, "");
    if (r.badge) lv_obj_set_style_opa(r.badge, LV_OPA_TRANSP, 0);
  }

  const tessera::Plugin *plugin_;
  int width_ = 0, height_ = 0, row_h_ = 0, count_ = 8, future_hours_ = 6;
  int col_x_[4]{}, col_w_[4]{};
  std::string origin_, destination_, origin_label_, destination_label_, wait_;
  bool stale_ = false;
  lv_obj_t *header_[4]{};
  lv_obj_t *route_start_{};
  lv_obj_t *route_icon_{};
  lv_obj_t *route_destination_{};
  std::vector<Row> rows_;
  std::vector<Connection> connections_;
  lv_obj_t *note_{};
};

void DeutscheBahn::setup() {
  add_tile("connections", [this]() { return new ConnectionsTile(this); });
}
}  // namespace esphome::deutsche_bahn
