#ifndef __GLINT_H__
#define __GLINT_H__

#include "glint_family.h"

struct glint_device {
	struct device			*dev;
	struct drm_device		*ddev;
	struct pci_dev			*pdev;
	enum glint_family		family;
	unsigned long			flags;

	resource_size_t			rmmio_base;
	resource_size_t			rmmio_size;
	void				*rmmio;
};

#endif				/* __GLINT_H__ */
