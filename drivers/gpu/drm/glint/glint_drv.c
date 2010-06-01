#include "drmP.h"
#include "drm.h"

#include "glint_drv.h"
#include "glint_family.h"

#include "drm_pciids.h"

static struct pci_device_id pciidlist[] = {
	glint_PCI_IDS
};

static int __init
glint_init(void)
{
	printk(KERN_INFO "Hello, GLint\n");
	return 0;
}

static void __exit
glint_exit(void)
{
	printk(KERN_INFO "Bye, GLint\n");
}

module_init(glint_init);
module_exit(glint_exit);

MODULE_AUTHOR(DRIVER_AUTHOR);
MODULE_DESCRIPTION(DRIVER_DESC);
MODULE_LICENSE("Dual MIT/GPL");
