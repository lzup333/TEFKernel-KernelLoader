# 游戏内设置

用结构体描述设置项，通过回调读取和写入配置：

```c
#include "tefkernel/terraria/mod_settings.h"

static int volume = 80;
static int get_setting(size_t index) { return volume; }
static bool set_setting(size_t index, int value) {
    volume = value;
    return true;
}

static const terraria_mod_setting_t rows[] = {
    {.label = "音量", .min = 0, .max = 100, .step = 5},
};
static const terraria_mod_settings_t page = {
    .title = "铜护符", .settings = rows, .count = 1,
    .get = get_setting, .set = set_setting,
};

static bool register_settings(void) {
    return terraria_mod_settings_register_page(&page);
}
```

`choices` 可提供从 `min` 到 `max` 的选项文字；省略时使用数字输入。
`editable` 可按下标禁用设置。设置值的保存由 Mod 的配置系统负责。
页面、设置数组和字符串须保持有效，卸载时调用
`terraria_mod_settings_unregister_page(&page)`。
