#pragma once

#ifdef __cplusplus
extern "C" {
#endif

int dcn_audio_get_volume_pct(void);
void dcn_audio_set_volume_pct(int pct);
void dcn_audio_play_test_beep(void);

#ifdef __cplusplus
}
#endif