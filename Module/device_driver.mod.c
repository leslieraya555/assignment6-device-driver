#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xe8213e80, "_printk" },
	{ 0x08efe4ad, "__register_chrdev" },
	{ 0x52b15b3b, "__unregister_chrdev" },
	{ 0xaa47b76e, "__arch_copy_from_user" },
	{ 0x0e9cab28, "memset" },
	{ 0x9c4ed43a, "alt_cb_patch_nops" },
	{ 0x546c19d9, "validate_usercopy_range" },
	{ 0xa61fd7aa, "__check_object_size" },
	{ 0xf64ac983, "__copy_overflow" },
	{ 0xd272d446, "__stack_chk_fail" },
	{ 0x30c65558, "strnlen" },
	{ 0xaa47b76e, "__arch_copy_to_user" },
	{ 0xe54e0a6b, "__fortify_panic" },
	{ 0xdc1bea0d, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0xe8213e80,
	0x08efe4ad,
	0x52b15b3b,
	0xaa47b76e,
	0x0e9cab28,
	0x9c4ed43a,
	0x546c19d9,
	0xa61fd7aa,
	0xf64ac983,
	0xd272d446,
	0x30c65558,
	0xaa47b76e,
	0xe54e0a6b,
	0xdc1bea0d,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"_printk\0"
	"__register_chrdev\0"
	"__unregister_chrdev\0"
	"__arch_copy_from_user\0"
	"memset\0"
	"alt_cb_patch_nops\0"
	"validate_usercopy_range\0"
	"__check_object_size\0"
	"__copy_overflow\0"
	"__stack_chk_fail\0"
	"strnlen\0"
	"__arch_copy_to_user\0"
	"__fortify_panic\0"
	"module_layout\0"
;

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "BB2E9474FD9EC0324F8468A");
