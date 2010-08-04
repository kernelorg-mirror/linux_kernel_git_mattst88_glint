#ifndef __GLINT_H__
#define __GLINT_H__

#include "glint_family.h"
#include "glint_mode.h"

#include <ttm/ttm_bo_api.h>
#include <ttm/ttm_bo_driver.h>
#include <ttm/ttm_placement.h>
#include <ttm/ttm_module.h>
#include <ttm/ttm_page_alloc.h>

#define DRM_FILE_PAGE_OFFSET (0x100000000ULL >> PAGE_SHIFT)
struct glint_mman {
	struct ttm_global_reference	mem_global_ref;
	struct ttm_bo_global_ref	bo_global_ref;
	struct ttm_bo_device		bdev;
};

struct glint_mc {
	resource_size_t			vram_size;
	resource_size_t			vram_base;
};

struct glint_device {
	struct device			*dev;
	struct drm_device		*ddev;
	struct pci_dev			*pdev;
	enum glint_family		family;
	unsigned long			flags;

	resource_size_t			rmmio_base;
	resource_size_t			rmmio_size;
	void __iomem			*rmmio;

	drm_local_map_t			*framebuffer;

	struct glint_mc			mc;
	struct glint_mode_info		mode_info;
	struct glint_mman		mman;

	int				num_crtc;
};

#endif				/* __GLINT_H__ */
