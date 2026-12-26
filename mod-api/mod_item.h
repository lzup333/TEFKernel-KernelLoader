/* SPDX-License-Identifier: MIT */
#ifndef KERNELLOADER_MOD_ITEM_H
#define KERNELLOADER_MOD_ITEM_H

#include "mod_core.h"
#include "tefkernel/terraria/wrapper/mod_content.h"

/* 从当前 KernelLoader Mod 的信息表读取包 ID。 */
static inline bool mod_register_item(kernel_mod_handle_t *mod, terraria_mod_item_t *item) {
    if (!mod || !mod->ops || !mod->ops->get_info)
        return false;

    const kernel_mod_info_t *info = mod->ops->get_info();
    if (!info || !info->pkg_id || !info->pkg_id[0])
        return false;

    const terraria_mod_scope_t scope = {"eternal.future.kernelloader", info->pkg_id};
    return terraria_mod_add_item(&scope, item);
}

#endif
