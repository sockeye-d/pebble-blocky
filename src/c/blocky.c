#include <pebble.h>

static Window *s_window;
static Layer *s_main_layer;
static Layer *s_battery_layer;

static tm s_time;

// #define NUMBER_TEST_MODE

#define DRAW_RECT(m_x, m_y, m_w, m_h) graphics_fill_rect(ctx, (GRect){{position.x + (m_x) * pixel_size.w, position.y + (m_y) * pixel_size.h}, {(m_w) * pixel_size.w, (m_h) * pixel_size.h}}, 0, 0)
#define DRAW_ARC0(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x - 2) * pixel_size.w, position.y + (m_y) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(0), DEG_TO_TRIGANGLE(90))
#define DRAW_ARC1(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x - 2) * pixel_size.w, position.y + (m_y - 2) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(90), DEG_TO_TRIGANGLE(180))
#define DRAW_ARC2(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x) * pixel_size.w, position.y + (m_y - 2) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(180), DEG_TO_TRIGANGLE(270))
#define DRAW_ARC3(m_x, m_y) graphics_fill_radial(ctx, (GRect){{position.x + (m_x) * pixel_size.w, position.y + (m_y) * pixel_size.h}, {4 * pixel_size.w, 4 * pixel_size.h}}, GOvalScaleModeFitCircle, pixel_size.h * 2, DEG_TO_TRIGANGLE(270), DEG_TO_TRIGANGLE(360))

#define NUMBER(num) static void draw_##num(GContext *ctx, GPoint position, GSize pixel_size, bool use_wide_style)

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
	draw_0(ctx, position, pixel_size, use_wide_style);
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

typedef void (*NumberDrawer)(GContext *ctx, GPoint position, GSize pixel_size, bool use_wide_style);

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

static BatteryChargeState last_battery_state;

static void battery_handler(BatteryChargeState battery_state) {
	last_battery_state = battery_state;
	layer_mark_dirty(s_battery_layer);
}

static GFont font = NULL;

static void draw_number(GContext *ctx, size_t number, GPoint position, GSize pixel_size, bool use_wide_style) {
	numbers[number % numbers_length](ctx, position, pixel_size, use_wide_style);
}

static bool use_wide_style = false;
static void layer_update_handler(Layer *layer, GContext *ctx) {
	graphics_context_set_fill_color(ctx, GColorWhite);
	GRect bounds = layer_get_bounds(layer);
	int h = (s_time.tm_hour - 1) % 12 + 1;
	int m = s_time.tm_min;
	const int GLYPH_WIDTH = use_wide_style ? 12 : 10;
	const int gap = 0;
	const int PIXEL_SIZE_W = PBL_PLATFORM_TYPE_CURRENT == PlatformTypeChalk ? 5 : PBL_PLATFORM_TYPE_CURRENT == PlatformTypeEmery ? 8
	                                                                                                                             : 6;
	const int PIXEL_SIZE_H = PIXEL_SIZE_W;
	const int layer_size_w = bounds.size.w;
	const int layer_size_h = bounds.size.h;
	const int X = layer_size_w / 2 - PIXEL_SIZE_W * GLYPH_WIDTH;
	const int Y = layer_size_h / 2 - PIXEL_SIZE_H * (10 + gap); // - 5;
	const GSize pixel_size = {PIXEL_SIZE_W, PIXEL_SIZE_H};
#ifdef NUMBER_TEST_MODE
	draw_number(ctx, s_time.tm_sec % 10, GPoint(X, Y - pixel_size.h * gap), pixel_size);
#else
	draw_number(ctx, h / 10, GPoint(X, Y - pixel_size.h * gap), pixel_size, use_wide_style);
	draw_number(ctx, h % 10, GPoint(X + pixel_size.w * GLYPH_WIDTH, Y - pixel_size.h * gap), pixel_size, use_wide_style);
	draw_number(ctx, m / 10, GPoint(X, Y + pixel_size.h * (10 + gap)), pixel_size, use_wide_style);
	draw_number(ctx, m % 10, GPoint(X + pixel_size.w * GLYPH_WIDTH, Y + pixel_size.h * (10 + gap)), pixel_size, use_wide_style);
#endif
	// graphics_context_set_fill_color(ctx, GColorDarkGray);
	// graphics_draw_text(ctx, date_string, font, GRect(bounds.origin.x, Y + PIXEL_SIZE_H * (20 + gap * 2), bounds.size.w, TEXT_HEIGHT), GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
}

static void battery_layer_update_handler(Layer *layer, GContext *ctx) {
	GSize size = layer_get_bounds(layer).size;
	graphics_context_set_fill_color(ctx, last_battery_state.is_charging ? GColorGreen : last_battery_state.is_plugged        ? GColorTiffanyBlue
	                                                                                : last_battery_state.charge_percent < 30 ? GColorRed
	                                                                                                                         : GColorWhite);
	graphics_fill_rect(ctx, GRect(0, 0, size.w * last_battery_state.charge_percent / 100, size.h), 0, GCornerNone);
}

static void prv_window_load(Window *window) {
	Layer *window_layer = window_get_root_layer(window);
	GRect bounds = layer_get_bounds(window_layer);

	s_main_layer = layer_create(bounds);
	layer_add_child(window_layer, s_main_layer);

	s_battery_layer = layer_create((GRect){{bounds.origin.x, bounds.origin.y + bounds.size.h - 2}, bounds.size});
	layer_add_child(window_layer, s_battery_layer);
	layer_set_update_proc(s_main_layer, layer_update_handler);
	layer_set_update_proc(s_battery_layer, battery_layer_update_handler);

#ifdef NUMBER_TEST_MODE
	tick_timer_service_subscribe(SECOND_UNIT, main_layer_time_tick_handler);
#else
	tick_timer_service_subscribe(MINUTE_UNIT, main_layer_time_tick_handler);
#endif

	battery_state_service_subscribe(battery_handler);
	battery_handler(battery_state_service_peek());

	time_t now = time(NULL);
	tm *current_time = localtime(&now);
	main_layer_time_tick_handler(current_time, HOUR_UNIT | SECOND_UNIT | MINUTE_UNIT);
}

static void prv_window_unload(Window *window) {
	layer_destroy(s_main_layer);
	layer_destroy(s_battery_layer);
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
