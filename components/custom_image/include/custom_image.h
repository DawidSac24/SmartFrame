#pragma once

#define CUSTOM_IMAGE_PATH "/fs/custom.img"
#define CUSTOM_IMAGE_LEGACY "/fs/custom.png"
#define CUSTOM_IMAGE_MAGIC "SFR1"
#define CUSTOM_IMAGE_BYTES (4 + 64 * 64 * 3 + 64 * 64 / 8)

#ifdef __cplusplus
extern "C" {
#endif
void custom_image_changed(void);
#ifdef __cplusplus
}
#endif
