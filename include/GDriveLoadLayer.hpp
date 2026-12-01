#pragma once
using namespace geode::prelude;

class GDriveLoadLayer : public Popup
{
  public:
    static GDriveLoadLayer *create();
    
  private:
    bool init() override;

    size_t m_total = 0;
    size_t m_progress = 0;
    CCMenu *m_menu;
    CCLabelBMFont *m_statusMessage;
    CCLabelBMFont *m_statusPercentage;

    ListenerHandle m_setPercentageHandle;
    ListenerHandle m_setMessageHandle;
    ListenerHandle m_showPercentageHandle;
    ListenerHandle m_hidePercentageHandle;
    ListenerHandle m_showInfoHandle;
};