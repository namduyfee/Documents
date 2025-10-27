
#include <linux/module.h>

#include <linux/kernel.h>

#include <linux/init.h>


MODULE_AUTHOR("NAMDUY");

MODULE_LICENSE("GPL");

static int __init hello_init (void)
{
    printk(KERN_INFO "hello init\n");
    return 0;
}



static void __exit hello_exit (void)
{
    printk(KERN_INFO "goodbye hello_exit\n");

}

module_init(hello_init);
module_exit(hello_exit);












