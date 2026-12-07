#pragma once

/**
 * @file app_system_profile.h
 * @brief 产品 / 系统信息配置表（开发者编辑此文件即可，无需改 UI 代码）
 *
 * 屏上只显示：产品字段、**已编入**功能的 On/Off、设备/固件；
 * HA / Bemfa 等云能力：**仅当对应 APP_FEATURE_* 编进固件时**才出现在功能表与连接分区。
 * FEATURE note / CONFIG 整表、以及 supported=0 的行：只给人读，UI 不渲染。
 *
 * 增设同类设置页 / 路由接线步骤：docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md
 */

#ifdef __cplusplus
extern "C" {
#endif

/* =============================================================================
 * 1) 产品与硬件标注（屏上「产品」分区）
 * ============================================================================= */
#ifndef APP_SYS_PRODUCT_NAME
#define APP_SYS_PRODUCT_NAME "YC-SM43P Hub Panel"
#endif
#ifndef APP_SYS_PRODUCT_SKU
#define APP_SYS_PRODUCT_SKU "SM43P-HUB"
#endif
#ifndef APP_SYS_BOARD_NAME
#define APP_SYS_BOARD_NAME "395HSD · ESP32-S3 · 480x480"
#endif
#ifndef APP_SYS_DISPLAY
#define APP_SYS_DISPLAY "ST7701 RGB + GT911"
#endif
#ifndef APP_SYS_ETH
#define APP_SYS_ETH "CH390 SPI-ETH (optional)"
#endif
#ifndef APP_SYS_RELEASE_NOTE_ZH
#define APP_SYS_RELEASE_NOTE_ZH "Hub UI · Wi-Fi · 功能以本机构建为准"
#endif
#ifndef APP_SYS_RELEASE_NOTE_EN
#define APP_SYS_RELEASE_NOTE_EN "Hub UI · Wi-Fi · features follow this build"
#endif

/* =============================================================================
 * 2) 功能支持表 — 改 supported / note 即可
 *    supported: 1=宣称支持（屏上显示，再对照是否编入）
 *               0=仅文档备注（屏上跳过）
 *    「HA MQTT」「Bemfa MQTT」即使 supported=1，UI 仍要求 APP_FEATURE_* 已编入才显示
 * ============================================================================= */
typedef struct {
    const char *id;
    int supported;
    const char *note_zh;
    const char *note_en;
} app_sys_feature_row_t;

#ifndef APP_SYS_FEATURE_TABLE
#define APP_SYS_FEATURE_TABLE                                                                     \
    { "Bemfa MQTT", 1, "CONFIG_APP_FEATURE_MQTT；密钥在 NVS/网络页", "Needs APP_FEATURE_MQTT" }, \
    { "HA MQTT", 1, "CONFIG_APP_FEATURE_HA_MQTT；本地 Broker", "Needs APP_FEATURE_HA_MQTT" },    \
    { "Wi-Fi STA", 1, "配网页 / NVS", "Provision UI / NVS" },                                      \
    { "Ethernet CH390", 1, "可选 SPI-ETH", "Optional SPI-ETH" },                                   \
    { "BLE", 1, "受 Kconfig 控制", "Gated by Kconfig" },                                            \
    { "BLE Mesh", 1, "受 Kconfig 控制", "Gated by Kconfig" },                                       \
    { "RS485/Modbus", 1, "点表默认写总线", "Map writes bus" },                                      \
    { "Climate AHT20", 1, "有模块则校准页可用", "Cal page if module present" },                    \
    { "Engineer edit", 0, "量产建议关 CONFIG_HUB_UI_ENGINEER_EDIT", "Keep off for production" }
#endif

/* =============================================================================
 * 3) 配置入口表 — 仅本文件 / 文档查阅，不渲染到系统页
 * ============================================================================= */
typedef struct {
    const char *key;
    const char *where;
    int priority;
    const char *note_zh;
    const char *note_en;
} app_sys_config_row_t;

#ifndef APP_SYS_CONFIG_TABLE
#define APP_SYS_CONFIG_TABLE                                                                      \
    { "Wi-Fi / MQTT", "设置→网络 或 NVS", 0,                                                      \
      "配网；云凭据随已编入的 MQTT/HA 功能", "Provision; cloud creds if feature built" },        \
    { "UI theme", "main/app_ui_theme_select.h", 1,                                                 \
      "改 APP_UI_THEME_ID 后重编译", "Change APP_UI_THEME_ID + rebuild" },                        \
    { "Feature flags", "sdkconfig / app_features.h", 0,                                            \
      "关 HA 则系统页不显示 HA 行/连接区", "HA off → no HA rows on System page" },               \
    { "Product labels", "main/app/app_system_profile.h", 1,                                        \
      "本文件：品名/功能注/配置表", "This file: SKU / feature notes / config map" },               \
    { "Modbus map", "main/app/app_modbus_map_config.h", 1,                                         \
      "点表与从站", "Point map / slave" },                                                        \
    { "Board pins", "config/sdkconfig.board.395hsd.defaults", 1,                                   \
      "RGB / I2C / ETH 引脚", "RGB / I2C / ETH pins" },                                           \
    { "Engineer edit", "sdkconfig CONFIG_HUB_UI_ENGINEER_EDIT", 2,                                 \
      "量产关", "Off for production" }
#endif

#ifdef __cplusplus
}
#endif
