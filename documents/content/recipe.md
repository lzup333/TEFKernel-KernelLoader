# 配方

在配方注册回调中提交配置：

```c
#include "tefkernel/terraria/wrapper/recipe_manager.h"

static void add_recipes(void) {
    const terraria_recipe_ingredient_t materials[] = {
        {.item = {.id = 20}, .count = 5},
        {.item = {.name = "other.loader:other.mod:gem"}, .count = 1},
    };
    const terraria_recipe_config_t recipe = {
        .result = {.name = "eternal.future.kernelloader:example.charm:copper_charm"},
        .result_count = 1,
        .station = {.name = "other.loader:other.mod:gem_bench"},
        .materials = materials,
        .material_count = 2,
    };
    terraria_recipe_add_config(&recipe, NULL, NULL);
}

/* init_mod */
/* terraria_recipe_manager_register_callback(add_recipes); */
/* cleanup_mod */
/* terraria_recipe_manager_unregister_callback(add_recipes); */
```

原版材料和工作站用 `id`，自定义内容用 `name`。省略工作站表示徒手合成。
第二个参数可传条件回调，第三个参数会原样传给它。卸载时注销配方回调。
