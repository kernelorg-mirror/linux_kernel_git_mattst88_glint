#include "drmP.h"
#include "drm.h"

#include "glint.h"
#include "glint_drv.h"

int glint_device_init(struct glint_device *gdev,
		      struct drm_device *ddev,
		      struct pci_dev *pdev,
		      uint32_t flags)
{
	gdev->dev = &pdev->dev;
	gdev->ddev = ddev;
	gdev->pdev = pdev;
	gdev->flags = flags;

	/* Registers mapping */
	/* TODO: block userspace mapping of io register */
	gdev->rmmio_base = pci_resource_start(gdev->ddev->pdev, 0);
	gdev->rmmio_size = PM3_REGS_SIZE;
	/* The first 64 KiB provides little-endian access, the second
	 * provides big-endian access. */
#if defined(__BIG_ENDIAN)
	gdev->rmmio_base += PM3_REGS_SIZE;
	GLINT_INFO("Adjusting register base for big-endian.\n");
#endif

	gdev->rmmio = ioremap(gdev->rmmio_base, gdev->rmmio_size);
	if (gdev->rmmio == NULL) {
		return -ENOMEM;
	}
	GLINT_INFO("register mmio base: 0x%08X\n", (uint32_t)gdev->rmmio_base);
	GLINT_INFO("register mmio size: %u\n", (unsigned)gdev->rmmio_size);

	return 0;
}

void glint_device_fini(struct glint_device *gdev)
{
	iounmap(gdev->rmmio);
	gdev->rmmio = NULL;
}
