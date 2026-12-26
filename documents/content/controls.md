# 按键和触摸按钮

用一份配置同时描述 PC 按键和 PE 按钮：

在 `init_mod` 中传入 `handle`。

```c
#include "mod-api/mod_content.h"

static void open_panel(const terraria_control_scope_t *scope, const char *id, void *user) {
    /* 打开面板。 */
}

static bool register_controls(kernel_mod_handle_t *handle) {
    const terraria_mod_control_config_t config = {
        .id = "open_panel", .name = "铜护符：打开面板",
        .default_key = "K", .on_press = open_panel,
    };
    return mod_register_control(handle, &config);
}
```

`default_key` 使用 XNA 键名；省略时由玩家绑定。PE 可通过 `icon` 提供 RGBA8 图标，
玩家在触控布局编辑器中绑定动作。图标像素在注册时复制。
`on_press`、`on_release` 分别在按下和松开时调用，`user` 原样传给回调。
卸载时用 `terraria_mod_control_unregister` 注销。
