#ifdef DCN_BRAND

#include "DcnPanelCommon.h"
#include "graphics/view/TFT/TFTView_320x240.h"
#include "screens.h"

namespace
{
TFTView_320x240 *gView = nullptr;
} // namespace

void dcnPanelSetView(TFTView_320x240 *view)
{
    gView = view;
}

lv_obj_t *dcnPanelCreateTopBar(lv_obj_t *parent, const char *title, lv_event_cb_t onClose)
{
    lv_obj_t *bar = lv_obj_create(parent);
    lv_obj_set_width(bar, LV_PCT(100));
    lv_obj_set_height(bar, 28);
    lv_obj_set_style_pad_hor(bar, 4, 0);
    lv_obj_set_style_pad_ver(bar, 2, 0);
    lv_obj_set_style_border_width(bar, 0, 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *tit = lv_label_create(bar);
    lv_label_set_text(tit, title);

    lv_obj_t *closeBtn = lv_button_create(bar);
    lv_obj_set_size(closeBtn, 32, 26);
    lv_obj_t *x = lv_label_create(closeBtn);
    lv_label_set_text(x, LV_SYMBOL_CLOSE);
    lv_obj_center(x);
    lv_obj_add_event_cb(closeBtn, onClose, LV_EVENT_CLICKED, NULL);
    return bar;
}

lv_obj_t *dcnPanelCreateScrollBody(lv_obj_t *parent)
{
    lv_obj_t *body = lv_obj_create(parent);
    lv_obj_set_width(body, LV_PCT(100));
    lv_obj_set_flex_grow(body, 1);
    lv_obj_set_style_min_height(body, 160, 0);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(body, 4, 0);
    lv_obj_set_style_pad_all(body, 4, 0);
    lv_obj_set_style_border_width(body, 0, 0);
    lv_obj_add_flag(body, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(body, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_AUTO);
    return body;
}

void dcnPanelBackToTools(lv_obj_t *highlightButton)
{
    if (!gView || !objects.tab_page_tools || !objects.top_settings_panel)
        return;
    lv_obj_t *btn = highlightButton ? highlightButton : objects.tools_signal_scanner_button;
    if (!btn)
        btn = objects.tools_statistics_button;
    gView->dcnSpectrumShowPanel(btn, objects.tab_page_tools, objects.top_settings_panel);
}

#endif