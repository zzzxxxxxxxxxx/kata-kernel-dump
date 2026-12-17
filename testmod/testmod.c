#include <linux/module.h>
#include <linux/init.h>

static int testmod_value = 42;
static const char testmod_msg[] = "hello testmod";
static int __ro_after_init testmod_ro = 7;

int testmod_add(int x)
{
    return x + testmod_value + testmod_ro + testmod_msg[0];
}

static int __init testmod_init(void)
{
    return 0;
}

static void __exit testmod_exit(void)
{
}

module_init(testmod_init);
module_exit(testmod_exit);
MODULE_LICENSE("GPL");
