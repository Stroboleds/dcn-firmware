#ifdef DCN_BRAND

#include "DcnSpectrumPanel.h"
#include "DcnPanelCommon.h"
#include "graphics/view/TFT/TFTView_320x240.h"
#include "screens.h"

#include <stdio.h>

extern "C" {
int dcn_spectrum_is_busy(void);
int dcn_spectrum_request_sweep(float start_mhz, float end_mhz, float step_mhz);
void dcn_spectrum_set_rx_boost(int on);
int dcn_spectrum_bin_count(void);
float dcn_spectrum_bin_mhz(int index);
float dcn_spectrum_bin_dbm(int index);
float dcn_spectrum_min_dbm(void);
float dcn_spectrum_max_dbm(void);
}

namespace
{
lv_obj_t *gToolsBtn = nullptr;
lv_obj_t *gPanel = nullptr;
lv_obj_t *gTopBar = nullptr;
lv_obj_t *gGraphLbl = nullptr;
lv_obj_t *gStartSlider = nullptr;
lv_obj_t *gEndSlider = nullptr;
lv_obj_t *gBoostSw = nullptr;
lv_obj_t *gLiveSw = nullptr;
lv_obj_t *gStatusLbl = nullptr;
lv_obj_t *gStartValLbl = nullptr;
lv_obj_t *gEndValLbl = nullptr;
lv_timer_t *gTimer = nullptr;
bool gLive = false;

float sliderToMhz(int32_t v)
{
    return 850.0f + (v / 10.0f);
}

void updateMhzLabels()
{
    if (gStartValLbl)
        lv_label_set_text_fmt(gStartValLbl, "%.1f", sliderToMhz(lv_slider_get_value(gStartSlider)));
    if (gEndValLbl)
        lv_label_set_text_fmt(gEndValLbl, "%.1f", sliderToMhz(lv_slider_get_value(gEndSlider)));
}

void refreshGraph()
{
    if (!gGraphLbl)
        return;
    const int n = dcn_spectrum_bin_count();
    if (n <= 0) {
        lv_label_set_text(gGraphLbl, "(pulsa Escanear o espera…)");
        return;
    }
    const float ymin = dcn_spectrum_min_dbm();
    const float ymax = dcn_spectrum_max_dbm();
    float span = ymax - ymin;
    if (span < 6)
        span = 6;
    char block[720];
    char *w = block;
    const size_t cap = sizeof(block);
    for (int i = 0; i < n && i < 16 && (size_t)(w - block) < cap - 24; i++) {
        int bars = (int)((dcn_spectrum_bin_dbm(i) - ymin) * 10.0f / span);
        if (bars < 0)
            bars = 0;
        if (bars > 10)
            bars = 10;
        int m = snprintf(w, cap - (size_t)(w - block), "%.1f ", dcn_spectrum_bin_mhz(i));
        if (m > 0)
            w += m;
        for (int b = 0; b < bars; b++)
            *w++ = 0xE2, *w++ = 0x96, *w++ = 0x88;
        *w++ = '\n';
        *w = 0;
    }
    lv_label_set_text(gGraphLbl, block);
}

bool requestSpectrumScan()
{
    if (!gStartSlider || !gEndSlider)
        return false;
    dcn_spectrum_set_rx_boost(lv_obj_has_state(gBoostSw, LV_STATE_CHECKED) ? 1 : 0);
    int32_t a = lv_slider_get_value(gStartSlider);
    int32_t b = lv_slider_get_value(gEndSlider);
    float start = sliderToMhz(a < b ? a : b);
    float end = sliderToMhz(a < b ? b : a);
    if (dcn_spectrum_request_sweep(start, end, 0.25f)) {
        if (gStatusLbl)
            lv_label_set_text(gStatusLbl, "Escaneando…");
        return true;
    }
    if (gStatusLbl)
        lv_label_set_text(gStatusLbl, "Radio ocupada");
    return false;
}

void timerCb(lv_timer_t *)
{
    if (dcn_spectrum_is_busy()) {
        if (gStatusLbl)
            lv_label_set_text(gStatusLbl, "Escaneando…");
        return;
    }
    refreshGraph();
    if (gLive && !dcn_spectrum_is_busy())
        requestSpectrumScan();
    else if (gStatusLbl && dcn_spectrum_bin_count() > 0)
        lv_label_set_text(gStatusLbl, "Listo");
}

void onSlider(lv_event_t *e)
{
    (void)e;
    updateMhzLabels();
}

void onStart(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
        return;
    gLive = lv_obj_has_state(gLiveSw, LV_STATE_CHECKED);
    requestSpectrumScan();
}

void onClose(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
        return;
    dcnPanelBackToTools(gToolsBtn);
}

void openPanel(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
        return;
    TFTView_320x240 *view = static_cast<TFTView_320x240 *>(lv_event_get_user_data(e));
    if (!view)
        return;
    view->dcnSpectrumShowPanel(gToolsBtn, gPanel, gTopBar);
    gLive = false;
    if (gLiveSw)
        lv_obj_clear_state(gLiveSw, LV_STATE_CHECKED);
    updateMhzLabels();
    requestSpectrumScan();
}

void styleRow(lv_obj_t *row)
{
    lv_obj_set_width(row, LV_PCT(100));
    lv_obj_set_height(row, LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(row, 0, 0);
    lv_obj_set_style_pad_all(row, 0, 0);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(row, 6, 0);
}

void buildPanel(TFTView_320x240 *view)
{
    (void)view;
    lv_obj_t *root = objects.main_screen ? objects.main_screen : lv_screen_active();
    gPanel = lv_obj_create(root);
    lv_obj_add_flag(gPanel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_size(gPanel, LV_PCT(100), LV_PCT(100));
    lv_obj_set_flex_flow(gPanel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(gPanel, 4, 0);
    lv_obj_set_style_border_width(gPanel, 0, 0);

    gTopBar = dcnPanelCreateTopBar(gPanel, "DCN Espectro", onClose);
    lv_obj_t *body = dcnPanelCreateScrollBody(gPanel);

    lv_obj_t *hint = lv_label_create(body);
    lv_label_set_text(hint, "Rango MHz (SX1262 850-930)");

    lv_obj_t *r1 = lv_obj_create(body);
    styleRow(r1);
    lv_obj_t *ls = lv_label_create(r1);
    lv_label_set_text(ls, "Ini");
    gStartValLbl = lv_label_create(r1);
    gStartSlider = lv_slider_create(body);
    lv_obj_set_width(gStartSlider, LV_PCT(95));
    lv_slider_set_range(gStartSlider, 0, 800);
    lv_slider_set_value(gStartSlider, 130, LV_ANIM_OFF);
    lv_obj_add_event_cb(gStartSlider, onSlider, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *r2 = lv_obj_create(body);
    styleRow(r2);
    lv_obj_t *le = lv_label_create(r2);
    lv_label_set_text(le, "Fin");
    gEndValLbl = lv_label_create(r2);
    gEndSlider = lv_slider_create(body);
    lv_obj_set_width(gEndSlider, LV_PCT(95));
    lv_slider_set_range(gEndSlider, 0, 800);
    lv_slider_set_value(gEndSlider, 200, LV_ANIM_OFF);
    lv_obj_add_event_cb(gEndSlider, onSlider, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *row = lv_obj_create(body);
    styleRow(row);
    lv_obj_set_height(row, 32);
    gBoostSw = lv_switch_create(row);
    lv_obj_add_state(gBoostSw, LV_STATE_CHECKED);
    lv_label_create(row);
    lv_label_set_text(lv_obj_get_child(row, -1), "Boost");
    gLiveSw = lv_switch_create(row);
    lv_label_create(row);
    lv_label_set_text(lv_obj_get_child(row, -1), "Live");

    lv_obj_t *btn = lv_button_create(body);
    lv_obj_set_width(btn, LV_PCT(60));
    lv_obj_add_event_cb(btn, onStart, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bl = lv_label_create(btn);
    lv_label_set_text(bl, "Escanear");
    lv_obj_center(bl);

    gGraphLbl = lv_label_create(body);
    lv_obj_set_width(gGraphLbl, LV_PCT(95));
    lv_label_set_long_mode(gGraphLbl, LV_LABEL_LONG_WRAP);
    lv_label_set_text(gGraphLbl, "---");

    gStatusLbl = lv_label_create(body);
    lv_label_set_text(gStatusLbl, "EU ~868 MHz");

    updateMhzLabels();
    gTimer = lv_timer_create(timerCb, 400, NULL);
}

void buildToolsButton(TFTView_320x240 *view)
{
    if (!objects.tools_signal_scanner_button)
        return;
    lv_obj_t *parent = lv_obj_get_parent(objects.tools_signal_scanner_button);
    gToolsBtn = lv_button_create(parent);
    lv_obj_set_size(gToolsBtn, lv_obj_get_width(objects.tools_signal_scanner_button),
                    lv_obj_get_height(objects.tools_signal_scanner_button));
    lv_obj_t *lbl = lv_label_create(gToolsBtn);
    lv_label_set_text(lbl, "DCN\nEspectro");
    lv_obj_center(lbl);
    lv_obj_add_event_cb(gToolsBtn, openPanel, LV_EVENT_CLICKED, view);
}

} // namespace

void dcnSpectrumPanelInstall(TFTView_320x240 *view)
{
    buildPanel(view);
    buildToolsButton(view);
}

#endif