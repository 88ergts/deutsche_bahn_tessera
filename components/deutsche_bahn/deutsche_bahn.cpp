#include "deutsche_bahn.h"
#include <algorithm>
#include <string>
#include <vector>

namespace esphome::deutsche_bahn {
using tessera::Font;
namespace ui = tessera::ui;

struct Connection {
  std::string line, platform, duration, problem, source;
  uint32_t departure = 0, real = 0;
  int transfers = 0;
};

class ConnectionsTile : public tessera::Tile {
 public:
  explicit ConnectionsTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    width_ = c.width;
    height_ = c.height;
    count_ = c.options["count"] | 5;
    future_hours_ = c.options["future_hours"] | 6;
    walk_minutes_ = c.options["walk_minutes"] | 0;
    compact_ = c.columns < 4 || c.rows < 3;

    const bool large = c.columns >= 6 && c.rows >= 5;
    title_font_ = large ? Font::TITLE : Font::BODY_LARGE;
    data_font_ = large ? Font::VALUE : (compact_ ? Font::TITLE : Font::HEADLINE);
    header_font_ = large ? Font::BODY_LARGE : Font::BODY;
    title_h_ = ui::line_height(title_font_) + ui::px(5);
    header_h_ = compact_ ? 0 : ui::line_height(header_font_) + ui::px(5);
    row_h_ = compact_ ? std::max(ui::line_height(Font::TITLE), ui::line_height(Font::BODY_LARGE)) + ui::px(12)
                      : ui::line_height(data_font_) + ui::px(10);
    note_h_ = ui::line_height(Font::BODY);

    title_ = ui::label(c.parent, title_font_, theme::INK);
    ui::set_text(title_, "DB Info");
    lv_obj_set_size(title_, width_, title_h_);
    lv_obj_set_pos(title_, 0, 0);

    const int table_y = title_h_;
    if (!compact_) {
      const char *headers[4] = {plugin_->text("column_line"), plugin_->text("column_platform"),
                                plugin_->text("column_details"), plugin_->text("column_time")};
      for (int i = 0; i < 4; ++i) {
        header_[i] = ui::label(c.parent, header_font_, theme::MUTED);
        ui::set_text(header_[i], headers[i]);
      }

      col_x_[0] = 0;
      col_w_[0] = std::max(ui::px(48), width_ * 42 / 100);
      col_x_[1] = col_w_[0] + ui::px(5);
      col_w_[1] = std::max(ui::px(30), width_ * 13 / 100);
      col_x_[2] = col_x_[1] + col_w_[1] + ui::px(5);
      col_w_[2] = std::max(ui::px(40), width_ * 15 / 100);
      col_x_[3] = col_x_[2] + col_w_[2] + ui::px(5);
      col_w_[3] = std::max(1, width_ - col_x_[3]);
      for (int i = 0; i < 4; ++i) {
        lv_obj_set_size(header_[i], col_w_[i], header_h_);
        lv_obj_set_pos(header_[i], col_x_[i], table_y);
      }
      lv_obj_set_style_text_align(header_[3], LV_TEXT_ALIGN_RIGHT, 0);
    }

    const int rows_y = table_y + header_h_;
    const int available_h = std::max(0, height_ - rows_y - note_h_);
    const int available_rows = compact_ ? std::min(1, available_h / std::max(1, row_h_))
                                        : available_h / std::max(1, row_h_);
    rows_.resize(std::min(std::max(0, count_), available_rows));

    for (size_t i = 0; i < rows_.size(); ++i) {
      Row r;
      const int y = rows_y + static_cast<int>(i) * row_h_;
      if (compact_) {
        r.badge = ui::block(c.parent, theme::ACCENT);
        r.cells[0] = ui::label(r.badge, Font::BODY_LARGE, theme::ON_ACCENT);
        lv_obj_set_size(r.badge, std::max(ui::px(50), width_ * 45 / 100), ui::line_height(Font::BODY_LARGE) + ui::px(6));
        lv_obj_set_pos(r.badge, 0, y);
        lv_obj_set_size(r.cells[0], lv_obj_get_width(r.badge) - ui::px(10), lv_obj_get_height(r.badge));
        lv_label_set_long_mode(r.cells[0], LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_align(r.cells[0], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_center(r.cells[0]);
        r.cells[1] = ui::label(c.parent, Font::BODY, theme::MUTED);
        r.cells[2] = ui::label(c.parent, data_font_, theme::INK);
        r.cells[3] = nullptr;
        lv_obj_set_size(r.cells[1], width_, ui::line_height(Font::BODY));
        lv_obj_set_pos(r.cells[1], 0, y + ui::line_height(Font::BODY_LARGE) + ui::px(5));
        lv_obj_set_size(r.cells[2], width_, ui::line_height(data_font_));
        lv_obj_set_pos(r.cells[2], 0, y + row_h_ - ui::line_height(data_font_));
        lv_obj_set_style_text_align(r.cells[2], LV_TEXT_ALIGN_RIGHT, 0);
      } else {
        r.badge = ui::block(c.parent, theme::ACCENT);
        r.cells[0] = ui::label(r.badge, data_font_, theme::ON_ACCENT);
        lv_obj_set_size(r.badge, col_w_[0], row_h_ - ui::px(2));
        lv_obj_set_pos(r.badge, col_x_[0], y);
        lv_obj_set_size(r.cells[0], col_w_[0] - ui::px(10), row_h_ - ui::px(2));
        lv_label_set_long_mode(r.cells[0], LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_align(r.cells[0], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_center(r.cells[0]);
        for (int col = 1; col < 4; ++col) {
          r.cells[col] = ui::label(c.parent, col == 3 ? data_font_ : Font::BODY_LARGE, theme::INK);
          lv_obj_set_size(r.cells[col], col_w_[col], row_h_);
          lv_obj_set_pos(r.cells[col], col_x_[col], y);
          if (col == 3) lv_obj_set_style_text_align(r.cells[col], LV_TEXT_ALIGN_RIGHT, 0);
        }
      }
      r.separator = lv_obj_create(c.parent);
      lv_obj_remove_style_all(r.separator);
      lv_obj_set_style_bg_color(r.separator, ui::color(theme::MUTED), 0);
      lv_obj_set_style_bg_opa(r.separator, LV_OPA_40, 0);
      lv_obj_set_style_border_width(r.separator, 0, 0);
      lv_obj_set_style_radius(r.separator, 0, 0);
      lv_obj_set_size(r.separator, width_, ui::px(1));
      lv_obj_set_pos(r.separator, 0, y + row_h_ - ui::px(1));
      rows_[i] = r;
    }

    note_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_size(note_, width_, note_h_);
    lv_obj_set_pos(note_, 0, height_ - note_h_);
  }

  void on_state(JsonObjectConst data) override {
    connections_.clear();
    route_name_.clear();
    wait_.clear();
    const JsonObjectConst entities = data["entities"].as<JsonObjectConst>();
    const char *entity_options[5] = {"connection_1", "connection_2", "connection_3", "connection_4", "connection_5"};
    for (size_t i = 0; i < 5; ++i) {
      const JsonObjectConst entity = entities[entity_options[i]].as<JsonObjectConst>();
      if (!entity) continue;
      const JsonObjectConst attributes = entity["attributes"].as<JsonObjectConst>();
      if (!attributes) continue;
      Connection c;
      const char *route = attributes["route"] | "";
      if (route[0]) route_name_ = route;
      if (route_name_.empty()) {
        std::string entity_name = entity["name"] | "";
        const size_t suffix = entity_name.find(" Verbindung ");
        if (suffix != std::string::npos) route_name_ = entity_name.substr(0, suffix);
      }
      c.line = attributes["line"] | "";
      c.departure = attributes["departure_time"] | 0u;
      c.real = attributes["actual_departure_time"] | 0u;
      c.platform = attributes["departure_platform"] | "";
      c.duration = attributes["duration"] | "";
      c.transfers = attributes["transfers"] | 0;
      c.problem = attributes["problems"] | "";
      c.source = attributes["source"] | "";
      if (c.departure) connections_.push_back(std::move(c));
    }
    std::sort(connections_.begin(), connections_.end(), [](const Connection &a, const Connection &b) {
      const uint32_t at = a.real ? a.real : a.departure;
      const uint32_t bt = b.real ? b.real : b.departure;
      return at < bt;
    });
    if (connections_.empty()) wait_ = "not_filled";
  }

  void on_tick(uint32_t now) override {
    ui::set_text(title_, route_name_.empty() ? plugin_->text("select_route") : route_name_);
    const uint32_t earliest_departure = now ? now + static_cast<uint32_t>(walk_minutes_) * 60u : 0u;
    const uint32_t horizon_end = now ? now + static_cast<uint32_t>(future_hours_) * 3600u : UINT32_MAX;
    std::vector<const Connection *> visible;
    for (const auto &c : connections_) {
      const uint32_t at = c.real ? c.real : c.departure;
      if ((earliest_departure && at < earliest_departure) || at > horizon_end) continue;
      visible.push_back(&c);
      if (visible.size() >= static_cast<size_t>(count_)) break;
    }
    const char *why = route_name_.empty() ? "select_route"
                    : visible.empty() && wait_ == "failed" ? "failed"
                    : visible.empty() && !wait_.empty() ? "waiting"
                    : visible.empty() ? "none" : nullptr;

    for (size_t i = 0; i < rows_.size(); ++i) {
      Row &r = rows_[i];
      if (why || i >= visible.size()) {
        clear_row(r);
        continue;
      }
      const Connection &c = *visible[i];
      const bool cancelled = c.problem.find("CANCEL") != std::string::npos;
      const uint32_t actual = c.real ? c.real : c.departure;
      const std::string time = cancelled ? plugin_->text("cancelled") : tessera::clock_text(actual);
      const std::string product = c.line.empty() ? "Bahn" : c.line;
      const std::string detail = detail_text(c, compact_);
      if (compact_) {
        ui::set_text(r.cells[0], product);
        ui::set_text(r.cells[1], detail);
        ui::set_text(r.cells[2], time);
      } else {
        ui::set_text(r.cells[0], product);
        ui::set_text(r.cells[1], c.platform.empty() ? "" : "Gl. " + c.platform);
        ui::set_text(r.cells[2], detail);
        ui::set_text(r.cells[3], time);
      }
      lv_obj_set_style_opa(r.badge, LV_OPA_COVER, 0);
      lv_obj_set_style_bg_color(r.badge, product_color(product), 0);
      const lv_color_t time_color = cancelled ? ui::color(theme::MUTED)
                                  : (!c.real || c.real <= c.departure) ? lv_color_hex(0x4CAF50)
                                  : (c.real - c.departure <= 300u) ? lv_color_hex(0xFFC107)
                                  : lv_color_hex(0xF44336);
      if (!compact_) lv_obj_set_style_text_color(r.cells[3], time_color, 0);
      else lv_obj_set_style_text_color(r.cells[2], time_color, 0);
    }
    ui::set_text(note_, why ? plugin_->text(why) : (visible.front()->source.empty() ? "" : visible.front()->source.c_str()));
  }

  void on_theme() override {
    if (title_) ui::set_color(title_, theme::INK);
    for (auto *label : header_) if (label) ui::set_color(label, theme::MUTED);
    for (auto &r : rows_) {
      for (auto *label : r.cells) if (label) ui::set_color(label, theme::INK);
      if (r.cells[0]) ui::set_color(r.cells[0], theme::ON_ACCENT);
      if (r.separator) lv_obj_set_style_bg_color(r.separator, ui::color(theme::MUTED), 0);
    }
    if (note_) ui::set_color(note_, theme::MUTED);
  }

 private:
  struct Row { lv_obj_t *badge{}; lv_obj_t *cells[4]{}; lv_obj_t *separator{}; };

  static lv_color_t product_color(const std::string &line) {
    if (line.rfind("S", 0) == 0) return lv_color_hex(0x16864A);
    if (line.rfind("U", 0) == 0) return lv_color_hex(0x0878B9);
    if (line.rfind("Tram", 0) == 0 || line.rfind("STR", 0) == 0) return lv_color_hex(0xC65336);
    if (line.rfind("Bus", 0) == 0 || line.rfind("BUS", 0) == 0) return lv_color_hex(0x7652A5);
    return lv_color_hex(0x596675);
  }

  std::string detail_text(const Connection &c, bool include_platform) const {
    std::string text = include_platform && !c.platform.empty() ? "Gl. " + c.platform : "";
    if (!c.duration.empty()) {
      if (!text.empty()) text += " · ";
      text += c.duration;
    }
    if (c.transfers > 0) {
      if (!text.empty()) text += " · ";
      text += std::to_string(c.transfers) + "x";
    }
    if (text.empty() && !c.problem.empty()) text = "!";
    return text;
  }

  void clear_row(Row &r) {
    for (auto *cell : r.cells) if (cell) ui::set_text(cell, "");
    if (r.badge) lv_obj_set_style_opa(r.badge, LV_OPA_TRANSP, 0);
  }

  const tessera::Plugin *plugin_;
  Font title_font_ = Font::TITLE, data_font_ = Font::BODY_LARGE, header_font_ = Font::BODY;
  int width_ = 0, height_ = 0, count_ = 5, future_hours_ = 6, walk_minutes_ = 0;
  int title_h_ = 0, header_h_ = 0, row_h_ = 0, note_h_ = 0;
  int col_x_[4]{}, col_w_[4]{};
  bool compact_ = false;
  std::string route_name_, wait_;
  lv_obj_t *title_{};
  lv_obj_t *header_[4]{};
  lv_obj_t *note_{};
  std::vector<Row> rows_;
  std::vector<Connection> connections_;
};

void DeutscheBahn::setup() {
  add_tile("connections", [this]() { return new ConnectionsTile(this); });
}
}  // namespace esphome::deutsche_bahn
