#include "settings.h"

static Window *s_window;
static Layer *s_main_layer;
static Layer *s_battery_layer = NULL;

static tm s_time;

// #define NUMBER_TEST_MODE
// #define FAKE_HOUR 12
// #define FAKE_MINUTE 29

#define DRAW_RECT(m_x, m_y, m_w, m_h)                                                                                                                                       \
	if (hollow) {                                                                                                                                                           \
		graphics_draw_rect(ctx,                                                                                                                                             \
				(GRect){ { position.x + (m_x) * pixel_size.w - 1, position.y + (m_y) * pixel_size.h - 1 }, { (m_w) * pixel_size.w + 1, (m_h) * pixel_size.h + 1 } });       \
	} else {                                                                                                                                                                \
		graphics_fill_rect(ctx, (GRect){ { position.x + (m_x) * pixel_size.w, position.y + (m_y) * pixel_size.h }, { (m_w) * pixel_size.w, (m_h) * pixel_size.h } }, 0, 0); \
	}
#define DRAW_ARC0(m_x, m_y)                                                                                                                                    \
	graphics_fill_radial(ctx, (GRect){ { position.x + (m_x - 2) * pixel_size.w, position.y + (m_y) * pixel_size.h }, { 4 * pixel_size.w, 4 * pixel_size.h } }, \
			GOvalScaleModeFitCircle, hollow ? 1 : pixel_size.h * 2, DEG_TO_TRIGANGLE(0), DEG_TO_TRIGANGLE(90))
#define DRAW_ARC1(m_x, m_y)                                                                                                                                        \
	graphics_fill_radial(ctx, (GRect){ { position.x + (m_x - 2) * pixel_size.w, position.y + (m_y - 2) * pixel_size.h }, { 4 * pixel_size.w, 4 * pixel_size.h } }, \
			GOvalScaleModeFitCircle, hollow ? 1 : pixel_size.h * 2, DEG_TO_TRIGANGLE(90), DEG_TO_TRIGANGLE(180))
#define DRAW_ARC2(m_x, m_y)                                                                                                                                    \
	graphics_fill_radial(ctx, (GRect){ { position.x + (m_x) * pixel_size.w, position.y + (m_y - 2) * pixel_size.h }, { 4 * pixel_size.w, 4 * pixel_size.h } }, \
			GOvalScaleModeFitCircle, hollow ? 1 : pixel_size.h * 2, DEG_TO_TRIGANGLE(180), DEG_TO_TRIGANGLE(270))
#define DRAW_ARC3(m_x, m_y)                                                                                                                                \
	graphics_fill_radial(ctx, (GRect){ { position.x + (m_x) * pixel_size.w, position.y + (m_y) * pixel_size.h }, { 4 * pixel_size.w, 4 * pixel_size.h } }, \
			GOvalScaleModeFitCircle, hollow ? 1 : pixel_size.h * 2, DEG_TO_TRIGANGLE(270), DEG_TO_TRIGANGLE(360))

#define NUMBER(num) static void draw_##num(GContext *ctx, GPoint position, GSize pixel_size, bool use_wide_style, bool hollow)

NUMBER(0) {
	if (use_wide_style) {
		DRAW_ARC3(0, 0);
		DRAW_RECT(2, 0, 8, 2);
		DRAW_ARC0(10, 0);
		DRAW_RECT(10, 2, 2, 6);
		DRAW_ARC1(10, 8);
		DRAW_RECT(2, 8, 8, 2);
		DRAW_ARC2(0, 8);
		DRAW_RECT(0, 2, 2, 6);
	} else {
		DRAW_ARC3(0, 0);
		DRAW_RECT(2, 0, 6, 2);
		DRAW_ARC0(8, 0);
		DRAW_RECT(8, 2, 2, 6);
		DRAW_ARC1(8, 8);
		DRAW_RECT(2, 8, 6, 2);
		DRAW_ARC2(0, 8);
		DRAW_RECT(0, 2, 2, 6);
	}
}

NUMBER(1) {
	if (use_wide_style) {
		DRAW_RECT(3, 0, 2, 2);
		DRAW_ARC0(5, 0);
		DRAW_RECT(5, 2, 2, 8);
	} else {
		DRAW_RECT(2, 0, 2, 2);
		DRAW_ARC0(4, 0);
		DRAW_RECT(4, 2, 2, 8);
	}
}

NUMBER(2) {
	if (use_wide_style) {
		DRAW_RECT(2, 0, 8, 2);
		DRAW_ARC0(10, 0);
		DRAW_RECT(10, 2, 2, 2);
		DRAW_ARC1(10, 4);
		DRAW_RECT(2, 4, 8, 2);
		DRAW_ARC3(0, 4);
		DRAW_RECT(0, 6, 2, 2);
		DRAW_ARC2(0, 8);
		DRAW_RECT(2, 8, 10, 2);
	} else {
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
}

NUMBER(3) {
	if (use_wide_style) {
		DRAW_RECT(0, 0, 10, 2);
		DRAW_ARC0(10, 0);
		DRAW_RECT(10, 2, 2, 6);
		DRAW_RECT(2, 4, 8, 2);
		DRAW_ARC1(10, 8);
		DRAW_RECT(0, 8, 10, 2);
	} else {
		DRAW_RECT(0, 0, 8, 2);
		DRAW_ARC0(8, 0);
		DRAW_RECT(8, 2, 2, 6);
		DRAW_RECT(2, 4, 6, 2);
		DRAW_ARC1(8, 8);
		DRAW_RECT(0, 8, 8, 2);
	}
}

NUMBER(4) {
	if (use_wide_style) {
		DRAW_RECT(0, 0, 2, 4);
		DRAW_ARC2(0, 4);
		DRAW_RECT(2, 4, 8, 2);
		DRAW_RECT(10, 0, 2, 10);
	} else {
		DRAW_RECT(0, 0, 2, 4);
		DRAW_ARC2(0, 4);
		DRAW_RECT(2, 4, 6, 2);
		DRAW_RECT(8, 0, 2, 10);
	}
}

NUMBER(5) {
	if (use_wide_style) {
		DRAW_RECT(2, 0, 8, 2);
		DRAW_ARC3(0, 0);
		DRAW_RECT(0, 2, 2, 2);
		DRAW_ARC2(0, 4);
		DRAW_RECT(2, 4, 8, 2);
		DRAW_ARC0(10, 4);
		DRAW_RECT(10, 6, 2, 2);
		DRAW_ARC1(10, 8);
		DRAW_RECT(0, 8, 10, 2);
	} else {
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
}

NUMBER(6) {
	if (use_wide_style) {
		DRAW_RECT(2, 0, 10, 2);
		DRAW_ARC3(0, 0);
		DRAW_RECT(0, 2, 2, 6);
		DRAW_ARC2(0, 8);
		DRAW_RECT(2, 8, 8, 2);
		DRAW_ARC1(10, 8);
		DRAW_RECT(10, 6, 2, 2);
		DRAW_ARC0(10, 4);
		DRAW_RECT(2, 4, 8, 2);
	} else {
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
}

NUMBER(7) {
	if (use_wide_style) {
		DRAW_RECT(0, 0, 10, 2);
		DRAW_ARC0(10, 0);
		DRAW_RECT(10, 2, 2, 8);
	} else {
		DRAW_RECT(0, 0, 8, 2);
		DRAW_ARC0(8, 0);
		DRAW_RECT(8, 2, 2, 8);
	}
}

NUMBER(8) {
	draw_0(ctx, position, pixel_size, use_wide_style, hollow);
	if (use_wide_style) {
		DRAW_RECT(2, 4, 8, 2);
	} else {
		DRAW_RECT(2, 4, 6, 2);
	}
}

NUMBER(9) {
	if (use_wide_style) {
		DRAW_RECT(0, 8, 10, 2);
		DRAW_ARC1(10, 8);
		DRAW_RECT(10, 2, 2, 6);
		DRAW_ARC0(10, 0);
		DRAW_RECT(2, 0, 8, 2);
		DRAW_ARC3(0, 0);
		DRAW_RECT(0, 2, 2, 2);
		DRAW_ARC2(0, 4);
		DRAW_RECT(2, 4, 8, 2);
	} else {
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
}

typedef void (*NumberDrawer)(GContext *ctx, GPoint position, GSize pixel_size, bool use_wide_style, bool hollow);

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

static void main_layer_time_tick_handler(struct tm *tick_time, TimeUnits units_changed) {
#if defined(FAKE_HOUR) && defined(FAKE_MINUTE)
	s_time.tm_hour = FAKE_HOUR;
	s_time.tm_min = FAKE_MINUTE;
#else
	s_time = *tick_time;
#endif
	layer_mark_dirty(s_main_layer);
}

static BatteryChargeState last_battery_state;

static bool is_battery_charging() {
	return last_battery_state.is_charging && last_battery_state.charge_percent < 95;
}

static bool is_battery_critical() {
	return last_battery_state.charge_percent < 30;
}

static void battery_animation_handler(void *data) {
	if (!is_battery_charging()) {
		return;
	}

	layer_mark_dirty(s_battery_layer);
	app_timer_register(settings.battery_bar_animation_speed, battery_animation_handler, NULL);
}

static void battery_handler(BatteryChargeState battery_state) {
	last_battery_state = battery_state;
	layer_mark_dirty(s_battery_layer);
	if (is_battery_charging()) {
		battery_animation_handler(NULL);
	}
}

static bool bluetooth_connected;

static void bluetooth_handler(bool connected) {
	bluetooth_connected = connected;
	layer_mark_dirty(s_main_layer);
}

static GRect get_battery_layer_bounds() {
	Layer *window_layer = window_get_root_layer(s_window);
	GRect bounds = layer_get_bounds(window_layer);
#ifdef PBL_ROUND
	return bounds;
#else
	return (GRect){ { bounds.origin.x, bounds.origin.y + bounds.size.h - settings.battery_bar_thickness }, bounds.size };
#endif
}

static void settings_changed() {
	layer_mark_dirty(s_main_layer);
	layer_set_frame(s_battery_layer, get_battery_layer_bounds());
}

static GFont font = NULL;

static void draw_number(GContext *ctx, size_t number, GPoint position, GSize pixel_size, bool use_wide_style, bool hollow) {
	numbers[number % numbers_length](ctx, position, pixel_size, use_wide_style, hollow);
}

#define POSMOD(x, n) (((x) % (n) + (n)) % (n))

static bool use_wide_style = false;

static void layer_update_handler(Layer *layer, GContext *ctx) {
	GRect bounds = layer_get_bounds(layer);
	int h = POSMOD(s_time.tm_hour - 1, 12) + 1;
	int m = s_time.tm_min;
	const int GLYPH_WIDTH = use_wide_style ? 12 : 10;
	const int gap = 0;
	const int PIXEL_SIZE_W = PBL_PLATFORM_TYPE_CURRENT == PlatformTypeChalk ? 5 : PBL_PLATFORM_TYPE_CURRENT == PlatformTypeEmery ? 7
																																 : 5;
	const int PIXEL_SIZE_H = PIXEL_SIZE_W;
	const int layer_size_w = bounds.size.w;
	const int layer_size_h = bounds.size.h;
	const int X = layer_size_w / 2 - PIXEL_SIZE_W * GLYPH_WIDTH;
	const int Y = layer_size_h / 2 - PIXEL_SIZE_H * (10 + gap); // - 5;
	const GSize pixel_size = { PIXEL_SIZE_W, PIXEL_SIZE_H };
#ifdef NUMBER_TEST_MODE
	draw_number(ctx, s_time.tm_sec % 10, GPoint(X, Y - pixel_size.h * gap), pixel_size);
#else
	bool hollow = !bluetooth_connected && settings.hollow_on_disconnect;
	graphics_context_set_fill_color(ctx, settings.color1);
	graphics_context_set_stroke_color(ctx, settings.color1);
	draw_number(ctx, h / 10, GPoint(X, Y - pixel_size.h * gap), pixel_size, use_wide_style, hollow);
	graphics_context_set_fill_color(ctx, settings.color2);
	graphics_context_set_stroke_color(ctx, settings.color2);
	draw_number(ctx, h % 10, GPoint(X + pixel_size.w * GLYPH_WIDTH, Y - pixel_size.h * gap), pixel_size, use_wide_style, hollow);
	graphics_context_set_fill_color(ctx, settings.color3);
	graphics_context_set_stroke_color(ctx, settings.color3);
	draw_number(ctx, m / 10, GPoint(X, Y + pixel_size.h * (10 + gap)), pixel_size, use_wide_style, hollow);
	graphics_context_set_fill_color(ctx, settings.color4);
	graphics_context_set_stroke_color(ctx, settings.color4);
	draw_number(ctx, m % 10, GPoint(X + pixel_size.w * GLYPH_WIDTH, Y + pixel_size.h * (10 + gap)), pixel_size, use_wide_style, hollow);
#endif
}

static GColor get_battery_bar_color() {
	if (is_battery_charging()) {
		return settings.battery_bar_charging_color;
	}
	if (is_battery_critical()) {
		return settings.battery_bar_critical_color;
	}
	return settings.battery_bar_color;
}

static int battery_x_offset;

static int maxi(int a, int b) {
	return a < b ? b : a;
}

static int mini(int a, int b) {
	return a < b ? a : b;
}

static void battery_layer_update_handler(Layer *layer, GContext *ctx) {
	if (!settings.show_battery_bar) {
		return;
	}
	GRect bounds = layer_get_bounds(layer);
	GSize size = bounds.size;
	graphics_context_set_fill_color(ctx, get_battery_bar_color());
#ifdef PBL_ROUND
	int bar_width = TRIG_MAX_ANGLE / 10 * last_battery_state.charge_percent / 10;
	if (is_battery_charging()) {
		const int rect_width = settings.battery_bar_thickness * DEG_TO_TRIGANGLE(10);
		battery_x_offset = (battery_x_offset + DEG_TO_TRIGANGLE(1)) % rect_width;
		int x = battery_x_offset;
		for (; x + rect_width < bar_width; x += rect_width) {
			graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, settings.battery_bar_thickness, x, x + rect_width / 2);
		}
		graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, settings.battery_bar_thickness, 0, battery_x_offset - rect_width / 2);
		graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, settings.battery_bar_thickness, x, x + mini((bar_width - x), rect_width / 2));
	} else {
		graphics_fill_rect(ctx, GRect(0, 0, bar_width, size.h), 0, 0);
		graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, settings.battery_bar_thickness, 0, bar_width);
	}
#else
	int bar_width = size.w * last_battery_state.charge_percent / 100;
	if (is_battery_charging()) {
		const int rect_width = settings.battery_bar_thickness * 6;
		battery_x_offset = (battery_x_offset + 1) % rect_width;
		int x = battery_x_offset;
		for (; x + rect_width < bar_width; x += rect_width) {
			graphics_fill_rect(ctx, GRect(x, 0, rect_width / 2, size.h), 0, 0);
		}
		graphics_fill_rect(ctx, GRect(0, 0, battery_x_offset - rect_width / 2, size.h), 0, 0);
		graphics_fill_rect(ctx, GRect(x, 0, mini((bar_width - x), rect_width / 2), size.h), 0, 0);
	} else {
		graphics_fill_rect(ctx, GRect(0, 0, bar_width, size.h), 0, 0);
	}
#endif
}

static void create_battery_layer() {
	if (s_battery_layer != NULL) {
		layer_destroy(s_battery_layer);
	}
	Layer *window_layer = window_get_root_layer(s_window);
	s_battery_layer = layer_create(get_battery_layer_bounds());
	layer_add_child(window_layer, s_battery_layer);
	layer_set_update_proc(s_battery_layer, battery_layer_update_handler);
}

static void window_load(Window *window) {
	Layer *window_layer = window_get_root_layer(window);
	GRect bounds = layer_get_bounds(window_layer);

	s_main_layer = layer_create(bounds);
	layer_add_child(window_layer, s_main_layer);
	layer_set_update_proc(s_main_layer, layer_update_handler);

	create_battery_layer();

#ifdef NUMBER_TEST_MODE
	tick_timer_service_subscribe(SECOND_UNIT, main_layer_time_tick_handler);
#else
	tick_timer_service_subscribe(MINUTE_UNIT, main_layer_time_tick_handler);
#endif

	battery_state_service_subscribe(battery_handler);
	battery_handler(battery_state_service_peek());

	connection_service_subscribe((ConnectionHandlers){ .pebble_app_connection_handler = bluetooth_handler, .pebblekit_connection_handler = NULL });
	bluetooth_handler(connection_service_peek_pebble_app_connection());

	time_t now = time(NULL);
	tm *current_time = localtime(&now);
	main_layer_time_tick_handler(current_time, HOUR_UNIT | SECOND_UNIT | MINUTE_UNIT);
}

static void window_unload(Window *window) {
	layer_destroy(s_main_layer);
	layer_destroy(s_battery_layer);
}

static void prv_init(void) {
	load_settings();
	app_message_open(dict_calc_buffer_size(12), 0);
	app_message_register_inbox_received(inbox_received_handler);
	s_window = window_create();
	window_set_window_handlers(s_window, (WindowHandlers){
												 .load = window_load,
												 .unload = window_unload,
										 });
	window_set_background_color(s_window, GColorBlack);
	const bool animated = true;
	window_stack_push(s_window, animated);
}

static void deinit(void) {
	window_destroy(s_window);
	app_message_deregister_callbacks();
}

int main(void) {
	prv_init();

	app_event_loop();
	deinit();
}
