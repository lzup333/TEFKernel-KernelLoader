# 物品

**把物品结构体声明在函数外，建议加 `static`。** 内核会保留它的地址，写成 `init_mod` 的普通局部变量会在函数返回后失效。

```c
#include "mod-api/mod_content.h"

static terraria_mod_item_t test_item = {
    .name = "test_item",
    .display_name = "Test Item",
    .damage = 20,
    .knockBack = 1.0f,
    .useTime = 20,
    .useAnimation = 20,
    .useStyle = 1,
};

static void init_mod(kernel_mod_handle_t *handle) {
    mod_register_item(handle, &test_item);
}
```

清理时调用 `terraria_mod_remove_item(&test_item)`。`name` 是存档和引用使用的内部名，在同一 Mod 的物品中必须唯一。

## 常用属性

| 想做什么 | 填什么 |
| --- | --- |
| 设置显示名、提示和贴图 | `display_name` 是默认名称，`name_zh`、`name_en` 可覆盖。提示用 `description_zh`、`description_en`，贴图用 `texture` 填 PNG 路径。 |
| 设置战斗属性 | `damage` 是伤害，`crit` 是暴击率，`knockBack` 是击退，`mana` 是魔力消耗。 |
| 设置使用方式 | `useTime` 和 `useAnimation` 分别是使用间隔和动画时长，单位为帧。`useStyle` 选动作，`autoReuse` 开启连用，`use_sound` 填原版音效名。 |
| 发射弹幕或放置图格 | `shoot`、`create_tile` 填自定义内容的完整名称。原版内容用 `shoot_id`、`create_tile_id`。`shootSpeed` 是发射速度。 |
| 设置堆叠、消耗和稀有度 | `maxStack` 是堆叠上限，`consumable` 启用使用消耗，`rare` 是稀有度。 |

## 自定义行为

回调直接填在物品结构体里。例如，想把每次射击的伤害加 5，可以写：

```c
static void modify_shot(patch_handle_t player, patch_handle_t item,
                        terraria_item_shoot_stats_t *stats) {
    (void)player;
    (void)item;
    stats->damage += 5;
}
```

在物品里填 `.modify_shoot_stats = modify_shot`。同一个回调也能改位置、速度、弹幕类型和击退。想取消默认射击，让 `shoot_callback` 返回 `false`。

- **使用和装备**：`can_use` 返回 `false` 禁止使用，`use` 在使用时执行。`hold`、`update_inventory`、`update_accessory` 分别处理手持、背包和饰品效果。
- **消耗和拾取**：`consume`、`can_pickup`、`can_stack` 返回 `false` 时阻止对应动作。`open_bag` 处理宝藏袋，`tooltip` 返回附加提示文字。
- **其他事件**：`events` 可设置替代使用、弹药消耗、近战命中和重铸回调。游戏对象句柄仅在回调期间有效。