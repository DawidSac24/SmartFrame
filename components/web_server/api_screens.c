#include "api_screens.h"
#include "ui.h"
#include "cJSON.h"
#include <stdlib.h>

static esp_err_t screens_get_handler(httpd_req_t *req)
{
    struct ui_settings settings;
    if (ui_snapshot(&settings) != ESP_OK)
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "UI unavailable");

    cJSON *root = cJSON_CreateObject();
    cJSON *screens = cJSON_AddArrayToObject(root, "screens");
    if (!screens || !cJSON_AddBoolToObject(root, "spotify_exclusive", settings.spotify_exclusive) ||
        !cJSON_AddNumberToObject(root, "brightness", settings.brightness) ||
        !cJSON_AddNumberToObject(root, "orientation", settings.orientation))
        goto failed;

    size_t offset = 0;
    for (size_t i = 0; i < settings.count; i++) {
        const struct ui_screen *s = &settings.screens[i];
        cJSON *item = cJSON_CreateObject();
        if (!item || !cJSON_AddItemToArray(screens, item) ||
            !cJSON_AddStringToObject(item, "id", s->id) ||
            !cJSON_AddBoolToObject(item, "active", s->active) ||
            !cJSON_AddNumberToObject(item, "duration", s->duration_ms / 1000) ||
            !cJSON_AddStringToObject(item, "theme", s->theme))
            goto failed;
        if (s->option_count) {
            cJSON *options = cJSON_AddObjectToObject(item, "options");
            if (!options)
                goto failed;
            for (size_t j = 0; j < s->option_count; ++j) {
                const struct ui_option *option = &settings.options[offset++];
                if (!cJSON_AddNumberToObject(options, option->key, option->value))
                    goto failed;
            }
        }
        cJSON *themes = cJSON_AddArrayToObject(item, "themes");
        if (!themes)
            goto failed;
        for (size_t j = 0; j < s->theme_count; j++)
            if (!cJSON_AddItemToArray(themes, cJSON_CreateString(s->themes[j])))
                goto failed;
    }
    char *json = cJSON_PrintUnformatted(root);
    if (!json)
        goto failed;
    cJSON_Delete(root);
    httpd_resp_set_type(req, "application/json");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    esp_err_t result = httpd_resp_sendstr(req, json);
    cJSON_free(json);
    return result;

failed:
    cJSON_Delete(root);
    return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Cannot build snapshot");
}

static bool integer_in_range(cJSON *value, int min, int max)
{
    return cJSON_IsNumber(value) && value->valuedouble == value->valueint &&
           value->valueint >= min && value->valueint <= max;
}

static esp_err_t apply_settings(cJSON *root)
{
    struct ui_settings settings = {.brightness = -1, .orientation = -1, .spotify_exclusive = -1};
    cJSON *brightness = cJSON_GetObjectItem(root, "brightness");
    cJSON *orientation = cJSON_GetObjectItem(root, "orientation");
    cJSON *exclusive = cJSON_GetObjectItem(root, "spotify_exclusive");
    cJSON *screens = cJSON_GetObjectItem(root, "screens");
    if (!cJSON_IsObject(root) || (brightness && !integer_in_range(brightness, 0, 255)) ||
        (orientation && !integer_in_range(orientation, 0, 3)) ||
        (exclusive && !cJSON_IsBool(exclusive)) || (screens && !cJSON_IsArray(screens)))
        return ESP_ERR_INVALID_ARG;

    if (brightness)
        settings.brightness = brightness->valueint;
    if (orientation)
        settings.orientation = orientation->valueint;
    if (exclusive)
        settings.spotify_exclusive = cJSON_IsTrue(exclusive);

    size_t offset = 0;
    cJSON *item;
    cJSON_ArrayForEach(item, screens)
    {
        cJSON *id = cJSON_GetObjectItem(item, "id");
        cJSON *active = cJSON_GetObjectItem(item, "active");
        cJSON *duration = cJSON_GetObjectItem(item, "duration");
        cJSON *theme = cJSON_GetObjectItem(item, "theme");
        if (settings.count == UI_MAX_VIEWS || !cJSON_IsString(id) ||
            (active && !cJSON_IsBool(active)) || (theme && !cJSON_IsString(theme)) ||
            (duration && !integer_in_range(duration, 1, 300)))
            return ESP_ERR_INVALID_ARG;

        struct ui_screen *s = &settings.screens[settings.count++];
        cJSON *options = cJSON_GetObjectItem(item, "options");
        if (options && !cJSON_IsObject(options))
            return ESP_ERR_INVALID_ARG;
        cJSON *option;
        cJSON_ArrayForEach(option, options) {
            if (offset >= UI_MAX_OPTIONS || !integer_in_range(option, INT32_MIN, INT32_MAX))
                return ESP_ERR_INVALID_ARG;
            settings.options[offset++] = (struct ui_option){option->string, option->valueint};
            ++s->option_count;
        }
        s->id = id->valuestring;
        s->active = active ? cJSON_IsTrue(active) : -1;
        s->theme = theme ? theme->valuestring : NULL;
        s->duration_ms = duration ? duration->valueint * 1000 : 0;
    }
    return ui_apply(&settings);
}

static esp_err_t screens_post_handler(httpd_req_t *req)
{
    if (!req->content_len || req->content_len > 4096)
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Invalid body length");
    char *body = malloc(req->content_len + 1);
    if (!body)
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Out of memory");
    size_t read = 0;
    while (read < req->content_len) {
        int n = httpd_req_recv(req, body + read, req->content_len - read);
        if (n <= 0) {
            free(body);
            return ESP_FAIL;
        }
        read += n;
    }
    body[read] = 0;
    cJSON *root = cJSON_ParseWithOpts(body, NULL, true);
    free(body);
    esp_err_t result = apply_settings(root);
    cJSON_Delete(root);
    if (result == ESP_ERR_TIMEOUT)
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "UI busy");
    if (result != ESP_OK)
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Invalid screen settings");
    return httpd_resp_sendstr(req, "OK");
}

void register_screens_api_uri_handler(httpd_handle_t server)
{
    static const httpd_uri_t uri_get = {.uri = "/api/screens",
                                        .method = HTTP_GET,
                                        .handler = screens_get_handler,
                                        .user_ctx = NULL};

    static const httpd_uri_t uri_post = {.uri = "/api/screens",
                                         .method = HTTP_POST,
                                         .handler = screens_post_handler,
                                         .user_ctx = NULL};

    httpd_register_uri_handler(server, &uri_get);
    httpd_register_uri_handler(server, &uri_post);
}