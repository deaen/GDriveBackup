#pragma once
using namespace geode::prelude;

class GDriveAutoBox : public CCNode
{
  public:
    static GDriveAutoBox *create();

  protected:
    bool init();
    void updateStatus();

    static constexpr int m_slot = 0;

    static constexpr float m_width = 400.f;
    static constexpr float m_height = 35.f;

    Label *m_slotTitle;
    CCNode *m_infoRow;
    Label *m_timeLabel;
    Label *m_sizeLabel;

    CCNode *m_rightContainer;
    Button *m_loadButton;
    Label *m_nextSaveLabel;
    LoadingSpinner *m_statusSpinner;
};