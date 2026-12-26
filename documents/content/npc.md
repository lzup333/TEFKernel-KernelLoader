# NPC

```c
#include "tefkernel/terraria/wrapper/mod_content.h"

static terraria_mod_npc_t slime;

static void slime_ai(terraria_npc_handle_t *content, patch_handle_t npc) {
    /* 每帧执行自定义 AI。 */
}

static bool register_slime(const terraria_mod_scope_t *scope) {
    const terraria_mod_npc_config_t config = {
        .name = "green_slime",
        .name_zh = "绿史莱姆", .description_zh = "一只小史莱姆。",
        .width = 32, .height = 24, .lifeMax = 40, .damage = 8, .defense = 2,
        .aiStyle = 1, .vanilla_ai = true, .ai = slime_ai,
        .hit_sound = "NPCHit1", .death_sound = "NPCDeath1",
    };
    return terraria_mod_add_npc(scope, &slime, &config);
}
```

`ai` 默认替换原版 AI；`vanilla_ai = true` 先运行原版 AI。
`frames` 设置竖排帧数。可用 `pre_ai`、`post_ai`、`pre_draw`、`post_draw`、
`on_spawn`、`on_death`、`can_spawn`。涉及生成或修改世界时，请按回调时机判断联机端。

`spawn_weight` 设置自然生成权重；`spawn_time`、`spawn_depth`、`spawn_biomes` 可限制生成条件。
`town` 配置城镇对话和入住，`loot` / `loot_count` 配置掉落。
城镇商店可用 `shop` / `shop_count` 填完整物品名称；数量须与 `town->shop_count` 一致。
`extra` 配置名字池、交互、描边、救援等，`extra_refs` 可填写跨 Mod 的名称引用。
扩展名称在 ID 分配后解析。城镇配置中的字符串、名字池及 `extra_refs` 的名称须在注册期间保持有效。
难度属性可用 `wrapper/content_defaults.h` 设置。
`town_moods = true` 为城镇 NPC 添加默认心情文本。
