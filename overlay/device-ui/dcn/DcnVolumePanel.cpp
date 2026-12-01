#ifdef DCN_BRAND

#include "DcnVolumePanel.h"
#include "DcnPanelCommon.h"
#include "graphics/view/TFT/TFTView_320x240.h"
#include "screens.h"

extern "C" {
int dcn_audio_get_volume_pct(void);
void dcn_audio_set_volume_pct(int pct);
void dcn_audio_play_test_beep(void);
}

namespace
{
lv_obj_t *gVolToolsBtn = nullptr;
lv_obj_t *gPanel = nullptr;
lv_obj_t *gTopBar = nullptr;
lv_obj_t *gSlider = nullptr;
lv_obj_t *gValLbl = nullptr;

void updateVolLabel()
{
    if (!gValLbl || !gSlider)
        return;
    const int pct = (int)lv_slider_get_value(gSlider);
    lv_label_set_text_fmt(gValLbl, "%d %%", pct);
}

void onSlider(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED)
        return;
    const int pct = (int)lv_slider_get_value(gSlider);
    dcn_audio_set_volume_pct(pct);
    updateVolLabel();
}

void onMinus(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED || !gSlider)
        return;
    int v = (int)lv_slider_get_value(gSlider) - 5;
    if (v < 0)
        v = 0;
    lv_slider_set_value(gSlider, v, LV_ANIM_ON);
    dcn_audio_set_volume_pct(v);
    updateVolLabel();
    (void)e;
}

void onPlus(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED || !gSlider)
        return;
    int v = (int)lv_slider_get_value(gSlider) + 5;
    if (v > 100)
        v = 100;
    lv_slider_set_value(gSlider, v, LV_ANIM_ON);
    dcn_audio_set_volume_pct(v);
    updateVolLabel();
    (void)e;
}

void onTest(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
        return;
    dcn_audio_play_test_beep();
}

void onClose(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
        return;
    dcnPanelBackToTools(gVolToolsBtn);
}

void openPanel(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
        return;
    TFTView_320x240 *view = static_cast<TFTView_320x240 *>(lv_event_get_user_data(e));
    if (!view)
        return;
    view->dcnSpectrumShowPanel(gVolToolsBtn, gPanel, gTopBar);
}

void buildPanel()
{
    lv_obj_t *root = objects.main_screen ? objects.main_screen : lv_screen_active();
    gPanel = lv_obj_create(root);
    lv_obj_add_flag(gPanel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_size(gPanel, LV_PCT(100), LV_PCT(100));
    lv_obj_set_flex_flow(gPanel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(gPanel, 4, 0);
    lv_obj_set_style_border_width(gPanel, 0, 0);

    gTopBar = dcnPanelCreateTopBar(gPanel, "DCN Volumen", onClose);
    lv_obj_t *body = dcnPanelCreateScrollBody(gPanel);

    lv_obj_t *hint = lv_label_create(body);
    lv_label_set_text(hint, "Altavoz / pitidos I2S");

    gValLbl = lv_label_create(body);

    gSlider = lv_slider_create(body);
    lv_obj_set_width(gSlider, LV_PCT(95));
    lv_slider_set_range(gSlider, 0, 100);
    const int cur = dcn_audio_get_volume_pct();
    lv_slider_set_value(gSlider, cur > 0 ? cur : 20, LV_ANIM_OFF);
    lv_obj_add_event_cb(gSlider, onSlider, LV_EVENT_VALUE_CHANGED, NULL);
    updateVolLabel();

    lv_obj_t *row = lv_obj_create(body);
    lv_obj_set_width(row, LV_PCT(100));
    lv_obj_set_style_border_width(row, 0, 0);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(row, 8, 0);

    lv_obj_t *minus = lv_button_create(row);
    lv_obj_add_event_cb(minus, onMinus, LV_EVENT_CLICKED, NULL);
    lv_label_create(minus);
    lv_label_set_text(lv_obj_get_child(minus, 0), "-");
    lv_obj_center(lv_obj_get_child(minus, 0));

    lv_obj_t *plus = lv_button_create(row);
    lv_obj_add_event_cb(plus, onPlus, LV_EVENT_CLICKED, NULL);
    lv_label_create(plus);
    lv_label_set_text(lv_obj_get_child(plus, 0), "+");
    lv_obj_center(lv_obj_get_child(plus, 0));

    lv_obj_t *test = lv_button_create(body);
    lv_obj_set_width(test, LV_PCT(70));
    lv_obj_add_event_cb(test, onTest, LV_EVENT_CLICKED, NULL);
    lv_obj_t *tl = lv_label_create(test);
    lv_label_set_text(tl, "Probar sonido");
    lv_obj_center(tl);
}

void buildToolsButton(TFTView_320x240 *view)
{
    if (!objects.tools_packet_log_button)
        return;
    lv_obj_t *parent = lv_obj_get_parent(objects.tools_packet_log_button);
    gVolToolsBtn = lv_button_create(parent);
    lv_obj_t *ref = objects.tools_packet_log_button;
    lv_obj_set_size(gVolToolsBtn, lv_obj_get_width(ref), lv_obj_get_height(ref));
    lv_obj_t *lbl = lv_label_create(gVolToolsBtn);
    lv_label_set_text(lbl, "DCN\nVolumen");
    lv_obj_center(lbl);
    lv_obj_add_event_cb(gVolToolsBtn, openPanel, LV_EVENT_CLICKED, view);
}

} // namespace

void dcnVolumePanelInstall(TFTView_320x240 *view)
{
    buildPanel();
    buildToolsButton(view);
}

#endif