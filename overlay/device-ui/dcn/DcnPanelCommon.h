#pragma once

#include "lvgl.h"

class TFTView_320x240;

#ifdef DCN_BRAND

void dcnPanelSetView(TFTView_320x240 *view);

/** Cabecera fija: título + botón X (esquina derecha). */
lv_obj_t *dcnPanelCreateTopBar(lv_obj_t *parent, const char *title, lv_event_cb_t onClose);

/** Cuerpo desplazable para pantallas 320×240. */
lv_obj_t *dcnPanelCreateScrollBody(lv_obj_t *parent);

/** Vuelve a Herramientas (pestaña tools en Ajustes). */
void dcnPanelBackToTools(lv_obj_t *highlightButton);

#endif