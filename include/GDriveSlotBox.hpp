#pragma once
using namespace geode::prelude;

class GDriveSlotBox : public CCNode
{
  public:
    static GDriveSlotBox *create(int slot, bool enableEditMode = false);
    void onExitTransitionDidStart() override;

    int getSlot();
    void setStatusMessage(std::string_view message);
    void setStatusPercentage(const size_t progress);
    void showPercentage(const size_t total);
    void setStatusVisiblity(bool visible);
    void loadMetadata();

    void updateInfo();
    void setEditMode(bool on);
    void setShouldEditMode(bool should);
    void setWorkingStatus(bool busy);
    void setMetadataStatus(bool gettingMetadata);

    bool getEditMode();
    bool getShouldEditMode();

  private:
    CCMenu *m_menu;
    TextInput *m_slotTitle;
    CCNode *m_timeColumn;
    CCLabelBMFont *m_dateLabel;
    NineSlice *m_separator;
    ButtonSprite *m_saveButtonSprite;
    CCMenuItemSpriteExtra *m_saveButton;

    CCNode *m_editMenu;
    CCMenuItemSpriteExtra *m_slotInfoButton;
    CCMenuItemSpriteExtra *m_titleButton;
    CCMenuItemSpriteExtra *m_deleteButton;
    CCMenuItemSpriteExtra *m_historyButton;

  protected:
    bool init(int slot, bool enableEditMode);

    CCNode *m_infoRow;
    ButtonSprite *m_loadButtonSprite;
    CCMenuItemSpriteExtra *m_loadButton;

    CCLabelBMFont *m_timeLabel;
    CCLabelBMFont *m_sizeLabel;

    CCLabelBMFont *m_statusMessage;
    CCLabelBMFont *m_statusPercentage;
    LoadingSpinner *m_statusSpinner;
    CCMenuItemSpriteExtra *m_statusCancel;

    static constexpr float m_width = 136.6f;
    static constexpr float m_height = 100.f;
    int m_slot = 0;
    size_t m_total = 0;
    size_t m_progress = 0;

    time_t m_savedTimestamp = 0;
    size_t m_savedSize = 0;
    std::string m_savedDescription;

    bool m_busy = false;
    bool m_empty = false;
    bool m_gettingMetadata = false;
    bool m_editMode = false;
    bool m_shouldEditMode = false;
    bool m_seenDialog = false;

    void updateStatus();

    void onSave(CCObject *sender);
    void onLoad(CCObject *sender);
    void onCancel(CCObject *sender);
    void onDelete(CCObject *sender);
    void onConfirmTitle(CCObject *sender);
    void onSlotInfo(CCObject *sender);
    void onHistory(CCObject *sender);

    float getCalculatedScale(float childWidth, float childScale);

    ListenerHandle m_percentageHandle;
    ListenerHandle m_messageHandle;
};
