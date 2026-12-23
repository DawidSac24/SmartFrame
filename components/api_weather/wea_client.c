#include "wea_priv.h"
#include "secrets.h"
#include <stdlib.h>
#include "esp_log.h"
#include "http_client.h"

#define WEATHER_API_URL "https://api.openweathermap.org/data/2.5/weather?lat=%.5f&lon=%.5f&appid=%s&units=metric"
static const char *TAG = "wea_client";

esp_err_t wea_client_fetch_weather(float lat, float lon, char **out_json)
{
    char url_buffer[200];
    snprintf(url_buffer, sizeof(url_buffer), WEATHER_API_URL, lat, lon, WEATHER_API_KEY);

    int status = 0;
    esp_err_t err = http_client_request(url_buffer, HTTP_CLIENT_GET, NULL, NULL,
                                        NULL, out_json, &status);
    if (err != ESP_OK)
        return err;
    if (status != 200 || !*out_json)
    {
        ESP_LOGE(TAG, "Weather HTTP status: %d", status);
        free(*out_json);
        *out_json = NULL;
        return ESP_ERR_INVALID_RESPONSE;
    }
    return ESP_OK;
}

esp_err_t wea_client_download_img(const char *icon_code, const char *dest_path)
{
    if (!icon_code || !dest_path)
        return ESP_ERR_INVALID_ARG;

    char icon_url[128];
    snprintf(icon_url, sizeof(icon_url), "https://openweathermap.org/img/wn/%s.png", icon_code);

    ESP_LOGI(TAG, "Downloading weather icon from: %s", icon_url);
    return http_client_download_file(icon_url, dest_path);
}