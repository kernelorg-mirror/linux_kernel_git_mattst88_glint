#include "drmP.h"
#include "drm.h"
#include "drm_crtc_helper.h"

#include <video/pm3fb.h>

#include "glint.h"
#include "glint_drv.h"
#include "glint_mode.h"

static int glint_vga_get_modes(struct drm_connector *connector)
{
	/* return 0 modes, so that we don't have to implement DDC/I2C yet. */
	return 0;
}

static int glint_vga_mode_valid(struct drm_connector *connector,
				struct drm_display_mode *mode)
{
	/* XXX check mode bandwidth */
	/* XXX verify against max DAC output frequency */
	return MODE_OK;
}

struct drm_encoder *glint_connector_best_encoder(struct drm_connector *connector)
{
	int enc_id = connector->encoder_ids[0];
	struct drm_mode_object *obj;
	struct drm_encoder *encoder;

	/* pick the encoder ids */
	if (enc_id) {
		obj = drm_mode_object_find(connector->dev, enc_id, DRM_MODE_OBJECT_ENCODER);
		if (!obj)
			return NULL;
		encoder = obj_to_encoder(obj);
		return encoder;
	}
	return NULL;
}

static enum drm_connector_status glint_vga_detect(struct drm_connector *connector,
						  bool force)
{
	return connector_status_connected;
}

static void glint_connector_destroy(struct drm_connector *connector)
{
	drm_connector_cleanup(connector);
	kfree(connector);
}

struct drm_connector_helper_funcs glint_vga_connector_helper_funcs = {
	.get_modes = glint_vga_get_modes,
	.mode_valid = glint_vga_mode_valid,
	.best_encoder = glint_connector_best_encoder,
};

struct drm_connector_funcs glint_vga_connector_funcs = {
	.dpms = drm_helper_connector_dpms,
	.detect = glint_vga_detect,
	.fill_modes = drm_helper_probe_single_connector_modes,
	.destroy = glint_connector_destroy,
};

struct drm_connector *glint_vga_init(struct drm_device *dev)
{
	struct drm_connector *connector;
	struct glint_connector *glint_connector;

	glint_connector = kzalloc(sizeof(struct glint_connector), GFP_KERNEL);
	if (!glint_connector)
		return NULL;

	connector = &glint_connector->base;

	drm_connector_init(dev, connector,
		&glint_vga_connector_funcs, DRM_MODE_CONNECTOR_VGA);

	drm_connector_helper_add(connector, &glint_vga_connector_helper_funcs);

	return connector;
}
