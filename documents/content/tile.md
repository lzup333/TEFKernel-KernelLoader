# 图格

```c
#include "tefkernel/terraria/wrapper/mod_content.h"

static terraria_mod_tile_t bench;

static bool interact(terraria_tile_handle_t *content, int x, int y, int player) {
    return true; /* 已处理交互 */
}

static bool register_bench(const terraria_mod_scope_t *scope) {
    const terraria_mod_tile_config_t config = {
        .name = "gem_bench",
        .name_zh = "宝石工作台", .object_style = TERRARIA_TILE_OBJECT_STYLE_2X2,
        .frame_important = true, .on_interact = interact,
        .has_map_color = true, .map_r = 100, .map_g = 80, .map_b = 220,
    };
    return terraria_mod_add_tile(scope, &bench, &config);
}
```

`texture` 是图集路径。常用属性有 `solid`、`solid_top`、`block_light`、`min_pick`、`mine_resist`。
`object_style` 选择家具布局；也可填 `tile_width`、`tile_height`。
`drop_item_name` 指定掉落物完整名称，`drop_stack` 指定数量。

`on_interact` 自动启用交互，坐标是点击的格子。返回 true 表示已处理。
`get_drop` 可动态决定掉落，`get_light` 可动态设置光色。
`adjacent_ids` / `adjacent_names` 和对应的数量设置工作站邻接；`merge_ids` / `merge_names` 设置合并。
`on_wire`、`random_update`、`can_place`、`can_kill` 可填写回调。
竖排动画用 `animation_frames`、`animation_height`、`animation_ticks`。
容器配置见 `wrapper/tile_manager.h`。箱子使用 2×2 布局。
