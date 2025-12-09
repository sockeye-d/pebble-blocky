#include <pebble.h>

static Window *s_window;
static Layer *s_main_layer;
static TextLayer *s_text_layer;

static tm s_time;

#define NUMBER_TEST_MODE 1

#define DRAW_RECT(m_x, m_y, m_w, m_h) graphics_fill_rect(ctx, (GRect){{position.x + (m_x) * pixel_size.w, position.y + (m_y) * pixel_size.h}, {(m_w) * pixel_size.w, (m_h) * pixel_size.h}}, 0, 0)
#define DRAW_ARC0(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x - 2) * pixel_size.w, position.y + (m_y) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(0), DEG_TO_TRIGANGLE(90))
#define DRAW_ARC1(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x - 2) * pixel_size.w, position.y + (m_y - 2) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(90), DEG_TO_TRIGANGLE(180))
#define DRAW_ARC2(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x) * pixel_size.w, position.y + (m_y - 2) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(180), DEG_TO_TRIGANGLE(270))
#define DRAW_ARC3(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x) * pixel_size.w, position.y + (m_y) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(270), DEG_TO_TRIGANGLE(360))

#define NUMBER(num) static void draw_##num(GContext *ctx, GPoint position, GSize pixel_size)

NUMBER(0) {
  DRAW_ARC3(0, 0);
  DRAW_RECT(2, 0, 6, 2);
  DRAW_ARC0(8, 0);
  DRAW_RECT(8, 2, 2, 6);
  DRAW_ARC1(8, 8);
  DRAW_RECT(2, 8, 6, 2);
  DRAW_ARC2(0, 8);
  DRAW_RECT(0, 2, 2, 6);
}

NUMBER(1) {
  DRAW_RECT(2, 0, 2, 2);
  DRAW_ARC0(4, 0);
  DRAW_RECT(4, 2, 2, 8);
  // DRAW_RECT(0, 8, 10, 2);
}

NUMBER(2) {
  DRAW_RECT(2, 0, 6, 2);
  DRAW_ARC0(8, 0);
  DRAW_RECT(8, 2, 2, 2);
  DRAW_ARC1(8, 4);
  DRAW_RECT(2, 4, 6, 2);
  DRAW_ARC3(0, 4);
  DRAW_RECT(0, 6, 2, 2);
  DRAW_ARC2(0, 8);
  DRAW_RECT(2, 8, 8, 2);
}

NUMBER(3) {
  DRAW_RECT(0, 0, 8, 2);
  DRAW_ARC0(8, 0);
  DRAW_RECT(8, 2, 2, 6);
  DRAW_RECT(2, 4, 6, 2);
  DRAW_ARC1(8, 8);
  DRAW_RECT(0, 8, 8, 2);
}

NUMBER(4) {
  DRAW_RECT(0, 0, 2, 4);
  DRAW_ARC2(0, 4);
  DRAW_RECT(2, 4, 6, 2);
  DRAW_RECT(8, 0, 2, 10);
}

NUMBER(5) {
  DRAW_RECT(2, 0, 6, 2);
  DRAW_ARC3(0, 0);
  DRAW_RECT(0, 2, 2, 2);
  DRAW_ARC2(0, 4);
  DRAW_RECT(2, 4, 6, 2);
  DRAW_ARC0(8, 4);
  DRAW_RECT(8, 6, 2, 2);
  DRAW_ARC1(8, 8);
  DRAW_RECT(0, 8, 8, 2);
}

NUMBER(6) {
  DRAW_RECT(2, 0, 8, 2);
  DRAW_ARC3(0, 0);
  DRAW_RECT(0, 2, 2, 6);
  DRAW_ARC2(0, 8);
  DRAW_RECT(2, 8, 6, 2);
  DRAW_ARC1(8, 8);
  DRAW_RECT(8, 6, 2, 2);
  DRAW_ARC0(8, 4);
  DRAW_RECT(2, 4, 6, 2);
}

NUMBER(7) {
  DRAW_RECT(0, 0, 8, 2);
  DRAW_ARC0(8, 0);
  DRAW_RECT(8, 2, 2, 8);
}

NUMBER(8) {
  draw_0(ctx, position, pixel_size);
  DRAW_RECT(2, 4, 6, 2);
}

NUMBER(9) {
  DRAW_RECT(0, 8, 8, 2);
  DRAW_ARC1(8, 8);
  DRAW_RECT(8, 2, 2, 6);
  DRAW_ARC0(8, 0);
  DRAW_RECT(2, 0, 6, 2);
  DRAW_ARC3(0, 0);
  DRAW_RECT(0, 2, 2, 2);
  DRAW_ARC2(0, 4);
  DRAW_RECT(2, 4, 6, 2);
}

typedef void (*NumberDrawer)(GContext *ctx, GPoint position, GSize pixel_size);

static const NumberDrawer numbers[] = {
	draw_0,
	draw_1,
	draw_2,
	draw_3,
	draw_4,
	draw_5,
	draw_6,
	draw_7,
	draw_8,
	draw_9,
};

static const size_t numbers_length = sizeof(numbers) / sizeof(NumberDrawer);

static char date_string[32];

static void main_layer_time_tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  s_time = *tick_time;
  layer_mark_dirty(s_main_layer);
  strftime(date_string, 32, "%A %B%e", tick_time);
}

static GFont font = NULL;

static void draw_number(GContext *ctx, size_t number, GPoint position, GSize pixel_size) {
  numbers[number % numbers_length](ctx, position, pixel_size);
}

static void layer_update_handler(Layer *layer, GContext *ctx) {
  graphics_context_set_fill_color(ctx, GColorWhite);
  GRect bounds = layer_get_bounds(layer);
  int h = (s_time.tm_hour - 1) % 12 + 1;
  int m = s_time.tm_min;
  const int gap = 0;
  const int PIXEL_SIZE_W = 5;
  const int PIXEL_SIZE_H = 5;
  const int LAYER_SIZE_W = 144;
  const int LAYER_SIZE_H = 168;
  const int X = LAYER_SIZE_W / 2 - PIXEL_SIZE_W * 12;
  const int Y = LAYER_SIZE_H / 2 - PIXEL_SIZE_H * (10 + gap); // - 5;
  const int TEXT_HEIGHT = 30;
  const GSize pixel_size = {PIXEL_SIZE_W, PIXEL_SIZE_H};
#ifdef NUMBER_TEST_MODE
  draw_number(ctx, s_time.tm_sec % 10, GPoint(X, Y - pixel_size.h * gap), pixel_size);
#else
  draw_number(ctx, h / 10, GPoint(X, Y - pixel_size.h * gap), pixel_size);
  draw_number(ctx, h % 10, GPoint(X + pixel_size.w * 12, Y - pixel_size.h * gap), pixel_size);
  draw_number(ctx, m / 10, GPoint(X, Y + pixel_size.h * (10 + gap)), pixel_size);
  draw_number(ctx, m % 10, GPoint(X + pixel_size.w * 12, Y + pixel_size.h * (10 + gap)), pixel_size);
#endif
  // graphics_context_set_fill_color(ctx, GColorDarkGray);
  // graphics_draw_text(ctx, date_string, font, GRect(bounds.origin.x, Y + PIXEL_SIZE_H * (20 + gap * 2), bounds.size.w, TEXT_HEIGHT), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
}

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  // text_layer_set_text_color(s_text_layer, GColorWhite);
  // text_layer_set_background_color(s_text_layer, GColorRed);
  // text_layer_set_text_alignment(s_text_layer, GTextAlignmentCenter);
  // layer_add_child(window_layer, text_layer_get_layer(s_text_layer));

  font = fonts_get_system_font(FONT_KEY_GOTHIC_18);

  s_main_layer = layer_create(bounds);
  layer_add_child(window_layer, s_main_layer);
  layer_set_update_proc(s_main_layer, layer_update_handler);

#ifdef NUMBER_TEST_MODE
  tick_timer_service_subscribe(SECOND_UNIT, main_layer_time_tick_handler);
#else
  tick_timer_service_subscribe(MINUTE_UNIT, main_layer_time_tick_handler);
#endif
  // tick_timer_service_subscribe(DAY_UNIT, text_layer_time_tick_handler);

  time_t now = time(NULL);
  tm *current_time = localtime(&now);
  main_layer_time_tick_handler(current_time, HOUR_UNIT | SECOND_UNIT | MINUTE_UNIT);
  // text_layer_time_tick_handler(current_time, HOUR_UNIT | SECOND_UNIT | MINUTE_UNIT);
}

static void prv_window_unload(Window *window) {
  layer_destroy(s_main_layer);
  text_layer_destroy(s_text_layer);
}

static void prv_init(void) {
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
										   .load = prv_window_load,
										   .unload = prv_window_unload,
									   });
  window_set_background_color(s_window, GColorBlack);
  const bool animated = true;
  window_stack_push(s_window, animated);
}

static void prv_deinit(void) {
  window_destroy(s_window);
}

int main(void) {
  prv_init();

  app_event_loop();
  prv_deinit();
}
