#include "esp_http_server.h"
#include "esp_log.h"
#include "custom_image.h"
#include <errno.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

static const char *TAG = "api_upload";

static bool valid_header(size_t length)
{
    FILE *file = fopen("/fs/custom.tmp", "rb");
    if (!file)
        return false;
    unsigned char header[24];
    size_t read = fread(header, 1, sizeof(header), file);
    fclose(file);
    if (read == sizeof(header) && !memcmp(header, CUSTOM_IMAGE_MAGIC, 4))
        return length == CUSTOM_IMAGE_BYTES;
    if (read != sizeof(header) || memcmp(header, "\x89PNG\r\n\x1a\n", 8) ||
        memcmp(header + 12, "IHDR", 4) || header[16] || header[17] || header[20] || header[21])
        return false;
    unsigned width = header[18] * 256 + header[19];
    unsigned height = header[22] * 256 + header[23];
    return width >= 64 && height >= 64 && width * height <= 16384;
}

esp_err_t image_upload_post_handler(httpd_req_t *req)
{
    ESP_LOGI(TAG, "Receiving custom image... Size: %d bytes", req->content_len);

    if (!req->content_len || req->content_len > 65536)
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Invalid image size");
    FILE *fd = fopen("/fs/custom.tmp", "wb");
    if (!fd)
        return ESP_FAIL;

    char buf[1024];
    int remaining = req->content_len;
    while (remaining > 0) {
        int to_read = (remaining < sizeof(buf)) ? remaining : sizeof(buf);
        int ret = httpd_req_recv(req, buf, to_read);
        if (ret <= 0 || fwrite(buf, 1, ret, fd) != (size_t)ret) {
            fclose(fd);
            remove("/fs/custom.tmp");
            return ESP_FAIL;
        }

        remaining -= ret;
    }
    if (fclose(fd) != 0) {
        remove("/fs/custom.tmp");
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Write failed");
    }
    if (!valid_header(req->content_len)) {
        remove("/fs/custom.tmp");
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST,
                                   "Expected a complete SFR1 frame or a valid PNG header");
    }
    if (rename("/fs/custom.tmp", CUSTOM_IMAGE_PATH)) {
        remove("/fs/custom.tmp");
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Save failed");
    }

    remove(CUSTOM_IMAGE_LEGACY);
    ESP_LOGI(TAG, "Image saved! Notifying UI...");
    custom_image_changed();
    httpd_resp_sendstr(req, "OK");
    return ESP_OK;
}

esp_err_t image_clear_post_handler(httpd_req_t *req)
{
    ESP_LOGI(TAG, "Clearing custom image...");
    if ((remove(CUSTOM_IMAGE_LEGACY) && errno != ENOENT) ||
        (remove(CUSTOM_IMAGE_PATH) && errno != ENOENT))
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Clear failed");

    // Force the screen to reload. It will see the file is missing and draw "No Image"
    custom_image_changed();

    httpd_resp_sendstr(req, "OK");
    return ESP_OK;
}

void register_upload_api_uri_handler(httpd_handle_t server)
{
    static const httpd_uri_t uri_post = {.uri = "/api/upload_image",
                                         .method = HTTP_POST,
                                         .handler = image_upload_post_handler,
                                         .user_ctx = NULL};

    static const httpd_uri_t uri_clear = {.uri = "/api/clear_image",
                                          .method = HTTP_POST,
                                          .handler = image_clear_post_handler,
                                          .user_ctx = NULL};

    httpd_register_uri_handler(server, &uri_post);
    httpd_register_uri_handler(server, &uri_clear);
}
