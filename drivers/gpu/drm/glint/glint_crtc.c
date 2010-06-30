#include "drmP.h"
#include "drm.h"
#include "drm_crtc_helper.h"

#include <video/pm3fb.h>

#include "glint.h"
#include "glint_drv.h"
#include "glint_mode.h"

static void glint_crtc_load_lut(struct drm_crtc *crtc)
{
	struct glint_crtc *glint_crtc = to_glint_crtc(crtc);
	struct drm_device *dev = crtc->dev;
	struct glint_device *gdev = dev->dev_private;
	int i;

	if (!crtc->enabled)
		return;

	for (i = 0; i < 256; i++) {
		WREG8(PM3RD_PaletteWriteAddress, i);
		WREG8(PM3RD_PaletteData, glint_crtc->lut_r[i]);
		WREG8(PM3RD_PaletteData, glint_crtc->lut_b[i]);
		WREG8(PM3RD_PaletteData, glint_crtc->lut_g[i]);
	}
}

static void glint_crtc_gamma_set(struct drm_crtc *crtc, u16 *red, u16 *green,
				  u16 *blue, uint32_t size)
{
	struct glint_crtc *glint_crtc = to_glint_crtc(crtc);
	int i;

	if (size != 256) {
		return;
	}

	for (i = 0; i < 256; i++) {
		glint_crtc->lut_r[i] = red[i];
		glint_crtc->lut_g[i] = green[i];
		glint_crtc->lut_b[i] = blue[i];
	}
	glint_crtc_load_lut(crtc);
}

static void glint_crtc_destroy(struct drm_crtc *crtc)
{
	struct glint_crtc *glint_crtc = to_glint_crtc(crtc);

	drm_crtc_cleanup(crtc);
	kfree(glint_crtc);
}

static const struct drm_crtc_funcs glint_crtc_funcs = {
	/*
	.cursor_set = glint_crtc_cursor_set,
	.cursor_move = glint_crtc_cursor_move,
	*/
	.cursor_set = NULL,
	.cursor_move = NULL,
	.gamma_set = glint_crtc_gamma_set,
	.set_config = drm_crtc_helper_set_config,
	.destroy = glint_crtc_destroy,
};

void glint_crtc_init(struct drm_device *dev, int index)
{
	struct glint_device *gdev = dev->dev_private;
	struct glint_crtc *glint_crtc;
	int i;

	glint_crtc = kzalloc(sizeof(struct glint_crtc) + (GLINTFB_CONN_LIMIT * sizeof(struct drm_connector *)), GFP_KERNEL);
	if (glint_crtc == NULL)
		return;

	drm_crtc_init(dev, &glint_crtc->base, &glint_crtc_funcs);

	drm_mode_crtc_set_gamma_size(&glint_crtc->base, 256);
	glint_crtc->crtc_id = index;
	gdev->mode_info.crtcs[index] = glint_crtc;

	for (i = 0; i < 256; i++) {
		glint_crtc->lut_r[i] = i;
		glint_crtc->lut_g[i] = i;
		glint_crtc->lut_b[i] = i;
	}
}
