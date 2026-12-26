# 弹幕

```c
#include "tefkernel/terraria/wrapper/mod_content.h"

static terraria_mod_projectile_t orb;

static void orb_ai(terraria_projectile_handle_t *content, patch_handle_t projectile) {
    /* 在这里更新弹幕行为。 */
}

static bool register_orb(const terraria_mod_scope_t *scope) {
    const terraria_mod_projectile_config_t config = {
        .name = "green_orb",
        .name_zh = "绿光球", .width = 16, .height = 16,
        .damage = 18, .timeLeft = 300, .friendly = true, .tileCollide = true,
        .ai = orb_ai,
    };
    return terraria_mod_add_projectile(scope, &orb, &config);
}
```

`ai` 默认替换原版 AI；设 `vanilla_ai = true` 可在原版 AI 后执行。省略 `ai` 时沿用原版。
`frames` 是竖排帧数，`texture` 是 PNG 路径。

可选回调：`pre_ai`、`post_ai`、`pre_draw`、`post_draw`、`on_spawn`、
`on_hit_npc`、`on_hit_player`、`on_tile_collide`、`on_kill`。
前置回调返回 false 跳过对应原版逻辑。命中回调收到实际伤害。
联机生成弹幕时注意所属端，生成接口见 `wrapper/projectile_manager.h`。
