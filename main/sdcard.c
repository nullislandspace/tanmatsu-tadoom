#include "sdcard.h"
#include "bsp/storage.h"
#include "esp_log.h"

static const char* TAG = "sdcard";
static bool mounted = false;

esp_err_t sdcard_init(void) {
    if (mounted) return ESP_OK;

    // Mounting goes through the BSP instead of a private SDMMC setup. Since BSP 2,
    // bsp_device_initialize() calls bsp_storage_initialize(), which claims the SD
    // card power control on on-chip LDO channel 4. The private
    // sd_pwr_ctrl_new_on_chip_ldo() could then no longer acquire the channel and
    // /sd never mounted, which showed up as the WAD files being missing. The BSP
    // mount also does the newer card reset, pulling the SD bus lines low before
    // power cycling.
    esp_err_t res = bsp_storage_mount_advanced(BSP_STORAGE_TYPE_SDCARD, "/sd", 10, false);
    if (res != ESP_OK) {
        ESP_LOGE(TAG, "Failed to mount SD card: %s", esp_err_to_name(res));
        ESP_LOGE(TAG, "HINT: Please verify if there is an SD card inserted into the SD slot. Then, try rebooting the board.");
        return res;
    }

    mounted = true;
    return ESP_OK;
}

bool sdcard_is_mounted(void) {
    return mounted;
}
