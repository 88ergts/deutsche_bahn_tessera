#include "deutsche_bahn.h"
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace esphome::deutsche_bahn {
using tessera::Font;
namespace ui = tessera::ui;

struct Connection {
  std::string line, to, platform, status;
  uint32_t departure = 0, real = 0;
};

class ConnectionsTile : public tessera::Tile {
 public:
  explicit ConnectionsTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    width_ = c.width;
    height_ = c.height;

    // A searchable Tessera choice is stored as {value, label}. Keep the
    // label for the screen and pass the stable EFA stop ID to the journey API.
    // The string fallback keeps tiles saved with the old free-text options usable.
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

    count_ = c.options["count"] | 5;
    row_h_ = std::max(ui::line_height(Font::TITLE), ui::line_height(Font::BODY)) + ui::px(5);
    int available = std::max(1, (height_ - ui::line_height(Font::BODY)) / row_h_);
    rows_.resize(std::min(count_, available));
    for (size_t i = 0; i < rows_.size(); ++i) {
      Row r;
      r.badge = ui::block(c.parent, theme::ACCENT);
      r.line = ui::label(r.badge, Font::TITLE, theme::ON_ACCENT);
      lv_obj_center(r.line);
      r.route = ui::label(c.parent, Font::BODY, theme::INK);
      r.time = ui::label(c.parent, Font::TITLE, theme::INK);
      lv_obj_set_style_text_align(r.time, LV_TEXT_ALIGN_RIGHT, 0);
      rows_[i] = r;
    }
    note_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_size(note_, width_, ui::line_height(Font::BODY));
    lv_obj_set_pos(note_, 0, height_ - ui::line_height(Font::BODY));
  }

  void on_state(JsonObjectConst data) override {
    connections_.clear();
    for (JsonObjectConst item : data["items"].as<JsonArrayConst>()) {
      Connection c;
      c.line = item["line"] | "";
      c.to = item["to"] | "";
      c.platform = item["platform"] | "";
      c.status = item["status"] | "";
      c.departure = item["departure"] | 0u;
      c.real = item["real"] | 0u;
      if (c.departure) connections_.push_back(std::move(c));
    }
    std::sort(connections_.begin(), connections_.end(),
              [](const Connection &a, const Connection &b) {
                return a.departure < b.departure;
              });
    stale_ = data["stale"] | false;
    wait_ = data["wait"] | "";
  }

  void on_tick(uint32_t now) override {
    const char *why = origin_.empty() || destination_.empty() ? "configure"
                    : !wait_.empty() ? (wait_ == "failed" ? "failed" : "waiting")
                    : connections_.empty() ? "none" : nullptr;
    for (size_t i = 0; i < rows_.size(); ++i) {
      Row &r = rows_[i];
      if (why || i >= connections_.size()) {
        place(r, "", "", "");
        continue;
      }
      const Connection &c = connections_[i];
      if (c.departure + 60 < now) {
        place(r, "", "", "");
        continue;
      }
      std::string time = tessera::clock_text(c.real ? c.real : c.departure);
      if (c.real > c.departure + 60) {
        int delay = static_cast<int>((c.real - c.departure) / 60);
        time += " +" + std::to_string(delay);
      }
      std::string route = c.to;
      if (!c.platform.empty()) route += " · Gl. " + c.platform;
      place(r, c.line, route, time);
    }
    const std::string selected_route = origin_label_ + " → " + destination_label_;
    ui::set_text(note_, why ? plugin_->text(why)
                            : (stale_ ? plugin_->text("stale") : selected_route));
  }

  void on_theme() override {
    for (auto &r : rows_) {
      lv_obj_set_style_bg_color(r.badge, ui::color(theme::ACCENT), 0);
      ui::set_color(r.line, theme::ON_ACCENT);
      ui::set_color(r.route, theme::INK);
      ui::set_color(r.time, theme::INK);
    }
    if (note_) ui::set_color(note_, theme::MUTED);
  }

 private:
  struct Row { lv_obj_t *badge{}, *line{}, *route{}, *time{}; };
  void place(Row &r, const std::string &line, const std::string &route,
             const std::string &time) {
    const bool shown = !line.empty();
    lv_obj_set_style_opa(r.badge, shown ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    ui::set_text(r.line, line);
    int y = static_cast<int>(&r - rows_.data()) * row_h_;
    int badge_w = shown ? std::min(width_ / 3, ui::text_width(line, Font::TITLE) + ui::px(10)) : 1;
    lv_obj_set_size(r.badge, badge_w, row_h_ - ui::px(2));
    lv_obj_set_pos(r.badge, 0, y);
    lv_obj_center(r.line);
    int time_w = time.empty() ? 1 : ui::text_width(time, Font::TITLE) + ui::px(4);
    ui::set_text(r.time, time);
    lv_obj_set_size(r.time, time_w, row_h_);
    lv_obj_set_pos(r.time, width_ - time_w, y);
    ui::set_text(r.route, route);
    int x = shown ? badge_w + ui::px(6) : 0;
    lv_obj_set_size(r.route, std::max(1, width_ - x - time_w - ui::px(4)), row_h_);
    lv_obj_set_pos(r.route, x, y);
  }

  const tessera::Plugin *plugin_;
  int width_ = 0, height_ = 0, row_h_ = 0, count_ = 5;
  std::string origin_, destination_, origin_label_, destination_label_, wait_;
  bool stale_ = false;
  std::vector<Row> rows_;
  std::vector<Connection> connections_;
  lv_obj_t *note_{};
};

void DeutscheBahn::setup() {
  add_tile("connections", [this]() { return new ConnectionsTile(this); });
}
}  // namespace esphome::deutsche_bahn
