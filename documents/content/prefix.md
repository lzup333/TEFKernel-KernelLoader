# 词缀

```c
#include "tefkernel/terraria/wrapper/mod_content.h"

static terraria_mod_prefix_t sharp;

static bool apply_stats(terraria_prefix_handle_t *content, patch_handle_t item,
        float *damage, float *knockback, float *use_time, float *scale,
        float *speed, float *mana, int *crit, int *tag, int *armor) {
    *damage *= 1.1f;
    return true;
}

static bool register_sharp(const terraria_mod_scope_t *scope) {
    const terraria_mod_prefix_config_t config = {
        .name = "sharp",
        .name_zh = "锋利", .category = TERRARIA_PREFIX_CAT_MELEE,
        .callbacks = {.apply_stats = apply_stats},
    };
    return terraria_mod_add_prefix(scope, &sharp, &config);
}
```

`category` 选择词缀池。物品通过 `prefix_class` 声明所属类别。
`callbacks` 中可填写 `can_roll`、`roll_chance`、`apply_stats` 和 `modify_value`。
