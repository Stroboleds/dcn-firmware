#ifdef DCN_BRAND

#include "DcnBrandPanels.h"
#include "DcnPanelCommon.h"

void dcnSpectrumPanelInstall(TFTView_320x240 *view);
void dcnVolumePanelInstall(TFTView_320x240 *view);

void dcnBrandPanelsInstall(TFTView_320x240 *view)
{
    dcnPanelSetView(view);
    dcnSpectrumPanelInstall(view);
    dcnVolumePanelInstall(view);
}

#endif