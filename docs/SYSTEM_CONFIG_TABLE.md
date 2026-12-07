# 系统信息与配置表

屏上：**设置 → 系统信息**（列表最后一项）— 产品 / 设备固件 / **已编入**功能 On·Off /（仅 HA 编入时）HA 连接。

**落地过程 / 仿写设置子页：** [HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md](./HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md)  
**开发者编辑入口：** [`main/app/app_system_profile.h`](../main/app/app_system_profile.h)

| `.h` 分区 | 屏上？ | 用途 |
|-----------|--------|------|
| `APP_SYS_PRODUCT_*` | 是 | 品名 / SKU / 板型 / 备注 |
| `APP_SYS_FEATURE_TABLE` | 条件 | `supported=0` 不显示；HA/Bemfa 还要求对应 `APP_FEATURE_*` |
| `APP_SYS_CONFIG_TABLE` | **否** | 改哪里 / P0–P2，避免与网络页重复刷屏 |

### HA 代码结论（customer_sdk）

| 项 | 事实 |
|----|------|
| 是否有 HA 源码 | **有**：`components/cloud_wifi/src/wifi_ha_mqtt_client.c`（完整实现 + stub） |
| 开关 | `CONFIG_APP_FEATURE_HA_MQTT`（`app_features.h` → `APP_FEATURE_HA_MQTT`） |
| Kconfig 默认 | 当前工程 **default y**（与 `customer_ha_panel` 同路径） |
| 系统页规则 | **未编入则不显示**「HA MQTT」行与「HA 连接」分区；勿再刷「不支持」 |

关 HA：`idf.py menuconfig` 清 `APP_FEATURE_HA_MQTT`，或 defaults 写 `# CONFIG_APP_FEATURE_HA_MQTT is not set` 后重配。
