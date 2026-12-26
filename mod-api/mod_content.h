/* SPDX-License-Identifier: MIT */
#ifndef KERNELLOADER_MOD_CONTENT_H
#define KERNELLOADER_MOD_CONTENT_H

#include "mod_core.h"
#include "tefkernel/terraria/wrapper/mod_content.h"
#include "tefkernel/terraria/wrapper/mod_control.h"
#include "tefkernel/terraria/wrapper/recipe_manager.h"
#include "tefkernel/terraria/mod_settings.h"

/* 从当前 KernelLoader Mod 的信息表读取包 ID。 */
static inline bool mod_get_content_scope(kernel_mod_handle_t *mod, terraria_mod_scope_t *scope) {
    if (!mod || !mod->ops || !mod->ops->get_info)
        return false;

    const kernel_mod_info_t *info = mod->ops->get_info();
    if (!info || !info->pkg_id || !info->pkg_id[0])
        return false;

    scope->modloader_id = "eternal.future.kernelloader";
    scope->mod_id = info->pkg_id;
    return true;
}

static inline bool mod_register_item(kernel_mod_handle_t *mod, terraria_mod_item_t *item) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_add_item(&scope, item);
}

static inline bool mod_register_projectile(kernel_mod_handle_t *mod,
        terraria_mod_projectile_t *content, const terraria_mod_projectile_config_t *config) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_add_projectile(&scope, content, config);
}

static inline bool mod_register_npc(kernel_mod_handle_t *mod,
        terraria_mod_npc_t *content, const terraria_mod_npc_config_t *config) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_add_npc(&scope, content, config);
}

static inline bool mod_register_buff(kernel_mod_handle_t *mod,
        terraria_mod_buff_t *content, const terraria_mod_buff_config_t *config) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_add_buff(&scope, content, config);
}

static inline bool mod_register_tile(kernel_mod_handle_t *mod,
        terraria_mod_tile_t *content, const terraria_mod_tile_config_t *config) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_add_tile(&scope, content, config);
}

static inline bool mod_register_prefix(kernel_mod_handle_t *mod,
        terraria_mod_prefix_t *content, const terraria_mod_prefix_config_t *config) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_add_prefix(&scope, content, config);
}

static inline bool mod_register_control(kernel_mod_handle_t *mod,
        const terraria_mod_control_config_t *config) {
    terraria_mod_scope_t scope;
    return mod_get_content_scope(mod, &scope) && terraria_mod_control_register(&scope, config);
}

#endif
