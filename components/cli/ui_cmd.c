#include "esp_console.h"
#include "ui.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int cmd_ui(int argc, char **argv)
{
    if (argc == 2 && !strcmp(argv[1], "next"))
        return ui_next_view();
    if (argc == 3 && !strcmp(argv[1], "add"))
        return ui_enable_view(argv[2]);
    if (argc == 3 && !strcmp(argv[1], "remove"))
        return ui_disable_view(argv[2]);
    if (argc == 5 && !strcmp(argv[1], "set")) {
        const char *name = argv[2], *key = argv[3], *value = argv[4];
        if (!strcmp(key, "theme"))
            return ui_set_theme(name, value);
        if (!strcmp(key, "duration")) {
            char *end;
            long seconds = strtol(value, &end, 10);
            if (!*end && seconds >= 1 && seconds <= 300)
                return ui_set_duration(name, seconds * 1000);
        }
        if (!strcmp(name, "rain")) {
            bool color = !strcmp(key, "color");
            if (color && (strlen(value) != 6 || strspn(value, "0123456789abcdefABCDEF") != 6))
                return ESP_ERR_INVALID_ARG;
            char *end;
            errno = 0;
            long number = strtol(value, &end, color ? 16 : 10);
            if (errno || end == value || *end || number < -60 || number > 0xffffff)
                return ESP_ERR_INVALID_ARG;
            return ui_set_option(name, key, number);
        }
        if (!strcmp(name, "spotify") && !strcmp(key, "exclusive")) {
            if (!strcmp(value, "on") || !strcmp(value, "1"))
                return ui_set_priority(name);
            if (!strcmp(value, "off") || !strcmp(value, "0"))
                return ui_clear_priority();
        }
    }
    puts("ui next | add/remove <id> | set <id> theme <name> | set <id> duration <seconds> | set "
         "spotify exclusive on/off | set rain min_angle|max_angle|min_drops|max_drops|"
         "min_length|max_length|min_speed|max_speed <integer> | set rain color RRGGBB");
    return ESP_ERR_INVALID_ARG;
}

void register_ui_cmd(void)
{
    const esp_console_cmd_t cmd = {
        .command = "ui",
        .help = "Control view rotation, themes, duration and Spotify priority",
        .hint = "<add|remove|set|next> [id] [key] [value]",
        .func = cmd_ui,
    };
    ESP_ERROR_CHECK(esp_console_cmd_register(&cmd));
}
