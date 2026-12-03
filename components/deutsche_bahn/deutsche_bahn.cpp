#include "deutsche_bahn.h"
#include <algorithm>
#include <string>

namespace esphome::deutsche_bahn {
using tessera::Font;
namespace ui = tessera::ui;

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
    future_hours_ = c.options["future_hours"] | 6;

    const bool large_tile = c.columns >= 6 && c.rows >= 5;
    const bool medium_tile = c.columns >= 4 && c.rows >= 3;
    const Font route_font = large_tile ? Font::TITLE : Font::BODY_LARGE;
    const Font time_font = large_tile ? Font::VALUE
                          : medium_tile ? Font::HEADLINE
                                        : Font::TITLE;
    const int route_h = ui::line_height(route_font) + ui::px(8);
    const int time_h = ui::line_height(time_font) + ui::px(8);
    const int note_h = ui::line_height(Font::BODY);

    const std::string arrow = "->";
    const int icon_width = std::max(ui::px(18), ui::text_width(arrow, route_font));
    const int route_gap = ui::px(5);
    const int route_text_space = std::max(2, width_ - icon_width - 2 * route_gap);
    const int start_text_width = std::max(1, ui::text_width(origin_label_, route_font));
    const int destination_text_width = std::max(1, ui::text_width(destination_label_, route_font));
    const int requested_text_width = start_text_width + destination_text_width;
    const int start_width = std::max(1, route_text_space * start_text_width / requested_text_width);
    const int destination_width = std::max(1, route_text_space - start_width);

    route_start_ = ui::label(c.parent, route_font, theme::INK);
    ui::set_text(route_start_, origin_label_);
    lv_obj_set_size(route_start_, start_width, route_h);
    lv_obj_set_pos(route_start_, 0, 0);

    route_icon_ = ui::label(c.parent, route_font, theme::INK);
    ui::set_text(route_icon_, arrow);
    lv_obj_set_size(route_icon_, icon_width, route_h);
    lv_obj_set_pos(route_icon_, start_width + route_gap, 0);

    route_destination_ = ui::label(c.parent, route_font, theme::INK);
    ui::set_text(route_destination_, destination_label_);
    lv_obj_set_size(route_destination_, destination_width, route_h);
    lv_obj_set_pos(route_destination_, start_width + route_gap + icon_width + route_gap, 0);

    departure_ = ui::label(c.parent, time_font, theme::INK);
    lv_obj_set_size(departure_, width_, time_h);
    lv_obj_set_style_text_align(departure_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(departure_, 0, route_h + std::max(0, (height_ - route_h - note_h - time_h) / 2));

    note_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_size(note_, width_, note_h);
    lv_obj_set_pos(note_, 0, height_ - note_h);
  }

  void on_state(JsonObjectConst data) override {
    const char *incoming_wait = data["wait"] | "";
    if (incoming_wait[0] && std::string(incoming_wait) == "failed" && has_departure_) {
      stale_ = true;
      wait_ = incoming_wait;
      return;
    }

    has_departure_ = false;
    for (JsonObjectConst item : data["items"].as<JsonArrayConst>()) {
      departure_time_ = item["departure"] | 0u;
      real_time_ = item["real"] | 0u;
      has_departure_ = departure_time_ != 0;
      if (has_departure_) break;
    }
    stale_ = data["stale"] | false;
    wait_ = incoming_wait;
  }

  void on_tick(uint32_t now) override {
    const uint32_t horizon_end = now ? now + static_cast<uint32_t>(future_hours_) * 3600u : UINT32_MAX;
    const bool current = has_departure_ && departure_time_ + 60 >= now && departure_time_ <= horizon_end;
    const char *why = origin_.empty() || destination_.empty() ? "configure"
                    : !current && !wait_.empty() ? (wait_ == "failed" ? "failed" : "waiting")
                    : !current ? "none" : nullptr;

    ui::set_text(departure_, current ? tessera::clock_text(real_time_ ? real_time_ : departure_time_) : "");
    ui::set_text(note_, why ? plugin_->text(why)
                            : (stale_ ? plugin_->text("stale") : ""));
  }

  void on_theme() override {
    if (departure_) ui::set_color(departure_, theme::INK);
    if (note_) ui::set_color(note_, theme::MUTED);
    if (route_icon_) ui::set_color(route_icon_, theme::INK);
    if (route_start_) ui::set_color(route_start_, theme::INK);
    if (route_destination_) ui::set_color(route_destination_, theme::INK);
  }

 private:
  const tessera::Plugin *plugin_;
  int width_ = 0, height_ = 0, future_hours_ = 6;
  std::string origin_, destination_, origin_label_, destination_label_, wait_;
  uint32_t departure_time_ = 0, real_time_ = 0;
  bool has_departure_ = false, stale_ = false;
  lv_obj_t *route_start_{};
  lv_obj_t *route_icon_{};
  lv_obj_t *route_destination_{};
  lv_obj_t *departure_{};
  lv_obj_t *note_{};
};

void DeutscheBahn::setup() {
  add_tile("connections", [this]() { return new ConnectionsTile(this); });
}
}  // namespace esphome::deutsche_bahn
