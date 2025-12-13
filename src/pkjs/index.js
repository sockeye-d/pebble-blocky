const Clay = require("pebble-clay");

new Clay(
    [
        {
            type: "color",
            messageKey: "background_color",
            defaultValue: "0x000000",
            label: "Background color",
        },
        {
            type: "color",
            messageKey: "color1",
            defaultValue: "0xFFFFFF",
            label: "Color 1",
        },
        {
            type: "color",
            messageKey: "color2",
            defaultValue: "0xFFFFFF",
            label: "Color 2",
        },
        {
            type: "color",
            messageKey: "color3",
            defaultValue: "0xFFFFFF",
            label: "Color 3",
        },
        {
            type: "color",
            messageKey: "color4",
            defaultValue: "0xFFFFFF",
            label: "Color 4",
        },
        {
            type: "toggle",
            messageKey: "hollow_on_disconnect",
            defaultValue: "true",
            label: "Turn numbers hollow on Bluetooth disconnect",
        },
        {
            type: "toggle",
            messageKey: "show_battery_bar",
            defaultValue: "true",
            label: "Show battery indicator",
        },
        {
            type: "section",
            items: [
                {
                    type: "slider",
                    messageKey: "battery_bar_animation_speed",
                    defaultValue: 100,
                    min: 32,
                    max: 1000,
                    label: "Battery bar animation time",
                },
                {
                    type: "slider",
                    messageKey: "battery_bar_thickness",
                    defaultValue: 2,
                    min: 1,
                    max: 10,
                    label: "Battery bar thickness",
                },
                {
                    type: "color",
                    messageKey: "battery_bar_color",
                    defaultValue: "0xFFFFFF",
                    label: "Battery bar color",
                },
                {
                    type: "color",
                    messageKey: "battery_bar_critical_color",
                    defaultValue: "0xFF0000",
                    label: "Battery bar critical color",
                },
                {
                    type: "color",
                    messageKey: "battery_bar_charging_color",
                    defaultValue: "0x00AAAA",
                    label: "Battery bar charging color",
                },
                {
                    type: "color",
                    messageKey: "battery_bar_plugged_color",
                    defaultValue: "0x00FF00",
                    label: "Battery bar plugged in color",
                },
            ],
        },
        {
            type: "submit",
            defaultValue: "Save settings and exit",
        },
    ]
);
