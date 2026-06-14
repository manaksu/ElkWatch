#include <pebble.h>

static Window *s_main_window;
static GBitmap *s_bg_bitmap;
static BitmapLayer *s_bg_layer;
static TextLayer *s_time_layer;
static TextLayer *s_day_layer;
static GFont s_time_font;
static GFont s_day_font;

static void update_time(void) {
  time_t temp = time(NULL);
  struct tm *t = localtime(&temp);

  // Time on the sign (respects 12h/24h setting).
  static char s_time_buffer[8];
  strftime(s_time_buffer, sizeof(s_time_buffer),
           clock_is_24h_style() ? "%H:%M" : "%I:%M", t);
  text_layer_set_text(s_time_layer, s_time_buffer);

  // Full day name, upper-cased to match the sign's hand-lettered style.
  static char s_day_buffer[12];
  strftime(s_day_buffer, sizeof(s_day_buffer), "%A", t);
  for (char *p = s_day_buffer; *p; p++) {
    if (*p >= 'a' && *p <= 'z') *p -= 32;
  }
  text_layer_set_text(s_day_layer, s_day_buffer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  // Background: the Elk art with a blank sign in the upper-center.
  s_bg_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_ELK_BG);
  s_bg_layer = bitmap_layer_create(bounds);
  bitmap_layer_set_bitmap(s_bg_layer, s_bg_bitmap);
  layer_add_child(window_layer, bitmap_layer_get_layer(s_bg_layer));

  // Space Grotesk, bundled as font resources.
  s_time_font = fonts_load_custom_font(
      resource_get_handle(RESOURCE_ID_FONT_SPACE_GROTESK_BOLD_38));
  s_day_font = fonts_load_custom_font(
      resource_get_handle(RESOURCE_ID_FONT_SPACE_GROTESK_MEDIUM_22));

  // Time — top line of the sign (sign spans ~y35..102).
  s_time_layer = text_layer_create(GRect(0, 28, bounds.size.w, 46));
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_color(s_time_layer, GColorBlack);
  text_layer_set_font(s_time_layer, s_time_font);
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));

  // Day — bottom line of the sign.
  s_day_layer = text_layer_create(GRect(0, 73, bounds.size.w, 28));
  text_layer_set_background_color(s_day_layer, GColorClear);
  text_layer_set_text_color(s_day_layer, GColorBlack);
  text_layer_set_font(s_day_layer, s_day_font);
  text_layer_set_text_alignment(s_day_layer, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_day_layer));
}

static void main_window_unload(Window *window) {
  text_layer_destroy(s_time_layer);
  text_layer_destroy(s_day_layer);
  fonts_unload_custom_font(s_time_font);
  fonts_unload_custom_font(s_day_font);
  bitmap_layer_destroy(s_bg_layer);
  gbitmap_destroy(s_bg_bitmap);
}

static void init(void) {
  s_main_window = window_create();
  window_set_background_color(s_main_window, GColorBlack);
  window_set_window_handlers(s_main_window, (WindowHandlers){
                                                .load = main_window_load,
                                                .unload = main_window_unload,
                                            });
  window_stack_push(s_main_window, true);

  update_time();
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
