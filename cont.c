#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/workqueue.h>
#include <linux/slab.h>  




static struct my_data {
    int data;
    int val;
    struct work_struct my_work;
};





static int __init my_init(void){
    struct my_data* obj = kmalloc(sizeof(struct my_data), GFP_KERNEL);
    if (!obj)
        return -ENOMEM;  
        
        
    obj->data = 29;
    obj->val = 30;
    
    
    struct my_data* parent = container_of(&obj->my_work, struct my_data, my_work);
    
   	// container_of ( pointer to actual member of parent, type of parent, name of member  )
    
    pr_info("parent->data: %d\n", parent->data);
    pr_info("parent->val: %d\n", parent->val);
    
    

    pr_info("Module loaded\n");

    return 0;
}

static void __exit my_exit(void){
    pr_info("Module unloaded\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_AUTHOR("asit");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Container of macro example with workqueue");

