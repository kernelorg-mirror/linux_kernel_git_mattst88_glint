#include "drmP.h"
#include "drm.h"

#include "glint.h"
#include "glint_drv.h"

int glint_driver_load(struct drm_device *dev, unsigned long flags)
{
	struct glint_device *gdev;
	int r;

	gdev = kzalloc(sizeof(struct glint_device), GFP_KERNEL);
	if (gdev == NULL) {
		return -ENOMEM;
	}
	dev->dev_private = (void *)gdev;

	r = glint_device_init(gdev, dev, dev->pdev, flags);
	if (r) {
		dev_err(&dev->pdev->dev, "Fatal error during GPU init\n");
		goto out;
	}

	r = glint_modeset_init(gdev);
	if (r)
		dev_err(&dev->pdev->dev, "Fatal error during modeset init\n");
out:
	if (r)
		glint_driver_unload(dev);
	return r;
}

int glint_driver_unload(struct drm_device *dev)
{
	struct glint_device *gdev = dev->dev_private;

	if (gdev == NULL)
		return 0;
	glint_modeset_fini(gdev);
	glint_device_fini(gdev);
	kfree(gdev);
	dev->dev_private = NULL;
	return 0;
}

struct drm_ioctl_desc glint_ioctls[] = {
};
int glint_max_ioctl = DRM_ARRAY_SIZE(glint_ioctls);
