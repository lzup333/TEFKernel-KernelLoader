# 内容开发

KernelLoader 的 Mod 可用结构体填写内容属性和回调。内核负责分配 ID、加载贴图和接入游戏。

## 开始

在已有的 KernelLoader Mod 中包含 `mod-api/mod_item.h`。以下代码放在 Mod 的 C 文件中；`tef_api_imp.c` 仍按 KernelLoader 的方式编译一次。

```c
#include "mod-api/mod_logger.h"
#include "mod-api/mod_item.h"

void (*mod_logger_write)(mod_log_level_t, const char *, const char *, ...) = NULL;
static terraria_mod_item_t charm = {
    .name = "copper_charm",
    .name_zh = "铜护符",
    .name_en = "Copper Charm",
    .damage = 12,
    .useTime = 20,
    .useAnimation = 20,
    .useStyle = 1,
    .autoReuse = true,
};
static kernel_mod_info_t mod_info = {
    .pkg_id = "example.charm", .version_code = 1, .api_version = 1, .version = "1.0.0",
};

static void init_mod(kernel_mod_handle_t *handle) {
    if (!mod_register_item(handle, &charm) && mod_logger_write)
        mod_logger_write(MOD_LOG_LEVEL_ERROR, "Charm", "注册铜护符失败");
}

static void cleanup_mod(kernel_mod_handle_t *handle) {
    (void)handle;
    terraria_mod_remove_item(&charm);
}

static kernel_mod_info_t *get_info(void) { return &mod_info; }

kernel_mod_ops_t *create_kernel_mod(void) {
    static kernel_mod_ops_t ops = {
        .init_mod = init_mod, .cleanup_mod = cleanup_mod, .get_info = get_info,
    };
    return &ops;
}
```

注册失败时 `mod_register_item` 返回 `false`，可用 `mod_logger_write` 记录错误。
`mod_register_item` 从当前 Mod 的 `get_info()` 读取包 ID，并使用 KernelLoader 的包 ID。其他加载器通过通用接口传入各自的身份。
`mod_info.pkg_id` 应与 Mod 清单中的包 ID 一致。内容须在游戏分配 ID 前注册。
贴图使用 `texture` 填 PNG 路径，可从 Mod 资源目录拼接。物品可以直接声明为静态结构体。其他内容的配置可以是局部变量，但注册句柄、名称和路径须在注册期间保持有效。
卸载时调用 `terraria_mod_remove_item(&charm)`。其他内容也有对应的 `remove` 函数。

## 开发功能

| 功能 | 文档 |
|---|---|
| 物品、装备 | [item.md](content/item.md) |
| 弹幕 | [projectile.md](content/projectile.md) |
| NPC | [npc.md](content/npc.md) |
| Buff | [buff.md](content/buff.md) |
| 图格 | [tile.md](content/tile.md) |
| 词缀 | [prefix.md](content/prefix.md) |
| 配方 | [recipe.md](content/recipe.md) |
| 按键和触摸按钮 | [controls.md](content/controls.md) |
| 游戏内设置 | [settings.md](content/settings.md) |

自定义内容引用写成 `loader_id:mod_id:name`。注册时不需要知道运行时 ID。
布尔属性使用 C 的 `true`、`false`，省略时为 `false`。物品稀有度 `rare` 省略时为 0。
其他数值属性省略时沿用游戏默认值。需要明确写入 0 时，在 `zero_fields` 中列出对应的游戏字段名。
回调中的游戏对象只在回调期间有效。需要修改额外的原版字段时可使用 [PatchLib](https://github.com/eternalfuture-e38299/TEFKernel/blob/main/documents/patchlib.md)。
