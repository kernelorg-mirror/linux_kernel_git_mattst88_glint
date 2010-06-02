#include "drmP.h"
#include "drm.h"

irqreturn_t glint_driver_irq_handler(DRM_IRQ_ARGS)
{
	return IRQ_NONE;
}

void glint_driver_irq_preinstall(struct drm_device *dev)
{
}

int glint_driver_irq_postinstall(struct drm_device *dev)
{
	return 0;
}

void glint_driver_irq_uninstall(struct drm_device *dev)
{
}
