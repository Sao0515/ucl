/*
 * 基於官方 iBeacon 範例修改：第三週輪播任務
 */

#include <zephyr/types.h>
#include <stddef.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>



// ==========================================
// 1. 第一組：加密姓名組 (Jason)
// UUID 最後一個 Byte (特徵位) 設為 0x01
// ==========================================
static const struct bt_data ad_name[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_MANUFACTURER_DATA,
              0x4c, 0x00, /* Apple */
              0x02, 0x15, /* iBeacon */
              /* 加密姓名: J, a, s, o, n */
              0x4a, 0x61, 0x73, 0x6f, 0x6e, 
              0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
              0x01,       /* UUID[0]: 特徵位，0x01 代表加密姓名 */
              0xaa, 0xaa, /* Major */
              0xbb, 0xbb, /* Minor */
              0xc3)
};

// ==========================================
// 2. 第二組：普通數據組
// UUID 最後一個 Byte (特徵位) 設為 0x00
// ==========================================
static const struct bt_data ad_data[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_MANUFACTURER_DATA,
              0x4c, 0x00, /* Apple */
              0x02, 0x15, /* iBeacon */
              /* 普通隨機 UUID */
              0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
              0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
              0x00,       /* UUID[0]: 特徵位，0x00 代表普通數據 */
              0xaa, 0xaa, /* Major */
              0xbb, 0xbb, /* Minor */
              0xc3)
};

int main(void)
{
    int err;

    /* 1. 初始化藍牙，這裡改用同步方式 (傳入 NULL) 以便在 main 控制迴圈 */
    err = bt_enable(NULL);
    if (err) {
        printk("Bluetooth init failed (err %d)\n", err);
        return 0;
    }

    printk("Bluetooth initialized\n");

    /* 2. 輪播主迴圈 */
    while (1) {
        // --- 廣播第二組：Normal Data ---
        printk("Broadcasting Data (0x00)...\n");
        err = bt_le_adv_start(BT_LE_ADV_NCONN, ad_data, ARRAY_SIZE(ad_data), NULL, 0);
        if (err) {
            printk("Adv start failed (err %d)\n", err);
            return 0;
        }
        k_msleep(1000); // 廣播 1 秒
        bt_le_adv_stop();

		// --- 廣播第一組：name ---
        printk("Broadcasting Name (0x01)...\n");
        err = bt_le_adv_start(BT_LE_ADV_NCONN, ad_name, ARRAY_SIZE(ad_name), NULL, 0);
        if (err) {
            printk("Adv start failed (err %d)\n", err);
            return 0;
        }
        k_msleep(1000); // 廣播 1 秒
        bt_le_adv_stop();
    }

    return 0;
}