#include "drmP.h"
#include "drm.h"

int glint_driver_load(struct drm_device *dev, unsigned long flags)
{
	return 0;
}

int glint_driver_unload(struct drm_device *dev)
{
	return 0;
}

struct drm_ioctl_desc glint_ioctls[] = {
};
int glint_max_ioctl = DRM_ARRAY_SIZE(glint_ioctls);
