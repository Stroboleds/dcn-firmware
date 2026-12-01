#include "DcnAudioBridge.h"

#if defined(DCN_BRAND) && DCN_BRAND && defined(HAS_I2S)

#include "AudioThread.h"
#include "buzz/buzz.h"
#include "main.h"

static int sVolPct = 20;

int dcn_audio_get_volume_pct(void)
{
    return sVolPct;
}

void dcn_audio_set_volume_pct(int pct)
{
    if (pct < 0)
        pct = 0;
    if (pct > 100)
        pct = 100;
    sVolPct = pct;
    if (audioThread)
        audioThread->dcnSetOutputGain(sVolPct / 100.0f);
}

void dcn_audio_play_test_beep(void)
{
    playBeep();
}

#elif defined(DCN_BRAND) && DCN_BRAND

int dcn_audio_get_volume_pct(void)
{
    return 50;
}

void dcn_audio_set_volume_pct(int) {}

void dcn_audio_play_test_beep(void) {}

#else

int dcn_audio_get_volume_pct(void)
{
    return 0;
}

void dcn_audio_set_volume_pct(int) {}

void dcn_audio_play_test_beep(void) {}

#endif