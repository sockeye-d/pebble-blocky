#include <pebble.h>

#define SETTINGS_KEY 1

typedef struct ClaySettings {
	GColor background_color;

	GColor color1;
	GColor color2;
	GColor color3;
	GColor color4;

	bool hollow_on_disconnect;

	bool show_battery_bar;
	int battery_bar_thickness;
	int battery_bar_animation_speed;
	GColor battery_bar_color;
	GColor battery_bar_critical_color;
	GColor battery_bar_charging_color;
	GColor battery_bar_plugged_color;
} ClaySettings;

static ClaySettings settings;

static void default_settings() {
	settings.background_color = GColorBlack;

	settings.color1 = GColorWhite;
	settings.color2 = GColorWhite;
	settings.color3 = GColorWhite;
	settings.color4 = GColorWhite;

	settings.hollow_on_disconnect = true;

	settings.show_battery_bar = true;
	settings.battery_bar_animation_speed = 100;
	settings.battery_bar_thickness = 2;
	settings.battery_bar_color = GColorWhite;
	settings.battery_bar_critical_color = GColorRed;
	settings.battery_bar_charging_color = GColorTiffanyBlue;
	settings.battery_bar_plugged_color = GColorGreen;
}

static void load_settings() {
	default_settings();
	persist_read_data(SETTINGS_KEY, &settings, sizeof(settings));
}

static void save_settings() {
	persist_write_data(SETTINGS_KEY, &settings, sizeof(settings));
}

#define LOAD_INT(name)                                     \
	do {                                                   \
		Tuple *name = dict_find(iter, MESSAGE_KEY_##name); \
		if (name)                                          \
			settings.name = name->value->int32;            \
	} while (false)

#define LOAD_COLOR(name)                                       \
	do {                                                       \
		Tuple *name = dict_find(iter, MESSAGE_KEY_##name);     \
		if (name)                                              \
			settings.name = GColorFromHEX(name->value->int32); \
	} while (false)

#define LOAD_BOOL(name)                                    \
	do {                                                   \
		Tuple *name = dict_find(iter, MESSAGE_KEY_##name); \
		if (name)                                          \
			settings.name = name->value->int32 == 1;       \
	} while (false)

static void settings_changed();

static void inbox_received_handler(DictionaryIterator *iter, void *context) {
	LOAD_COLOR(background_color);

	LOAD_COLOR(color1);
	LOAD_COLOR(color2);
	LOAD_COLOR(color3);
	LOAD_COLOR(color4);

	LOAD_BOOL(hollow_on_disconnect);

	LOAD_BOOL(show_battery_bar);
	LOAD_INT(battery_bar_animation_speed);
	LOAD_INT(battery_bar_thickness);
	LOAD_COLOR(battery_bar_color);
	LOAD_COLOR(battery_bar_critical_color);
	LOAD_COLOR(battery_bar_charging_color);
	LOAD_COLOR(battery_bar_plugged_color);

	save_settings();
	settings_changed();
}
