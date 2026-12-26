# Buff

```c
#include "tefkernel/terraria/wrapper/mod_content.h"

static terraria_mod_buff_t steady;

static void update_steady(terraria_buff_handle_t *content, patch_handle_t player, int slot) {
    /* Buff 激活期间每帧执行。 */
}

static bool register_steady(const terraria_mod_scope_t *scope) {
    const terraria_mod_buff_config_t config = {
        .name = "steady",
        .name_zh = "沉稳", .description_zh = "增加少量魔力。",
        .update = update_steady, .reapply_cap = 600,
    };
    return terraria_mod_add_buff(scope, &steady, &config);
}
```

`texture` 填图标路径，省略时使用内核占位图。
`debuff`、`no_time_display`、`pvp`、`persist_on_death` 控制显示和行为。
`group` 和 `priority` 用于同组互斥；`reapply_cap`、`npc_reapply_cap` 是重复施加的累加上限，单位为帧。
`apply` 在施加成功时调用，`update` 和 `update_npc` 在效果激活期间调用。

使用 `wrapper/buff_manager.h` 的施加和移除接口；对 NPC 可使用内容完整名称。
