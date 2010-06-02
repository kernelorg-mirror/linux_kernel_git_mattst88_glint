#ifndef __GLINT_DRV_H__
#define __GLINT_DRV_H__

#define DRIVER_AUTHOR		"Matt Turner"

#define DRIVER_NAME		"glint"
#define DRIVER_DESC		"3DLabs GLint"
#define DRIVER_DATE		"20100526"

#define DRIVER_MAJOR		1
#define DRIVER_MINOR		0
#define DRIVER_PATCHLEVEL	0

				/* glint_irq.c */
void glint_driver_irq_preinstall(struct drm_device *dev);
int glint_driver_irq_postinstall(struct drm_device *dev);
void glint_driver_irq_uninstall(struct drm_device *dev);
irqreturn_t glint_driver_irq_handler(DRM_IRQ_ARGS);

				/* glint_kms.c */
int glint_driver_load(struct drm_device *dev, unsigned long flags);
int glint_driver_unload(struct drm_device *dev);
extern struct drm_ioctl_desc glint_ioctls[];
extern int glint_max_ioctl;

#endif				/* __GLINT_DRV_H__ */
