#include "GDriveAutoBox.hpp"

GDriveAutoBox *GDriveAutoBox::create()
{
    auto ret = new GDriveAutoBox();
    if (ret->init())
    {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool GDriveAutoBox::init()
{
    if (!CCNode::init())
        return false;
    this->setContentSize({m_width, m_height});
    this->setAnchorPoint({0.5f, 0.5f});
    this->setID("slot-box-auto"_spr);

    /* Background */
    auto backgroundSpr = NineSlice::create("square02b_001.png");
    backgroundSpr->setInsets({backgroundSpr->getContentWidth() / 3.f, backgroundSpr->getContentHeight() / 3.f, backgroundSpr->getContentWidth() / 3.f, backgroundSpr->getContentHeight() / 3.f});
    backgroundSpr->setAnchorPoint({0.5, 0.5});
    backgroundSpr->setColor({53, 79, 179});
    backgroundSpr->setContentSize({m_width - 5.f, m_height + 10.f});
    backgroundSpr->setID("background"_spr);
    this->addChildAtPosition(backgroundSpr, Anchor::Center);

    /* Borders */
    auto topBorder = NineSlice::createWithSpriteFrameName("GJ_commentTop2_001.png");
    topBorder->setInsetLeft(topBorder->getContentWidth() / 2);
    topBorder->setContentWidth(m_width);
    topBorder->setID("top-border"_spr);
    this->addChildAtPosition(topBorder, Anchor::Top);

    auto bottomBorder = NineSlice::createWithSpriteFrameName("GJ_commentTop2_001.png");
    bottomBorder->setInsetLeft(bottomBorder->getContentWidth() / 2);
    bottomBorder->setContentWidth(m_width);
    bottomBorder->setScaleY(-1.f);
    bottomBorder->setID("bottom-border"_spr);
    this->addChildAtPosition(bottomBorder, Anchor::Bottom);

    auto rightBorder = NineSlice::createWithSpriteFrameName("GJ_commentSide2_001.png");
    rightBorder->setContentHeight(m_height - 20.f);
    rightBorder->setAnchorPoint({0.f, 0.5f});
    rightBorder->setScaleX(-1.f);
    rightBorder->setID("right-border"_spr);
    this->addChildAtPosition(rightBorder, Anchor::Right);

    auto leftBorder = NineSlice::createWithSpriteFrameName("GJ_commentSide2_001.png");
    leftBorder->setContentHeight(m_height - 20.f);
    leftBorder->setAnchorPoint({0., 0.5f});
    leftBorder->setID("left-border"_spr);
    this->addChildAtPosition(leftBorder, Anchor::Left);

    auto mainContainer = CCNode::create();
    mainContainer->setContentSize({m_width - 24.5f, m_height});
    mainContainer->setAnchorPoint({.5f, .5f});
    mainContainer->setID("main-container"_spr);

    /* Left container */
    auto leftContainer = CCNode::create();
    leftContainer->setContentSize({m_width / 2, m_height});
    leftContainer->setID("left-container"_spr);

    /* Title */
    m_slotTitle = Label::createRich("Automatic Saves: <cg>ON</c>", "bigFont.fnt");
    m_slotTitle->setAnchorPoint({0, 0});
    m_slotTitle->setID("slot-title"_spr);
    leftContainer->addChild(m_slotTitle);

    /* Info Row */
    m_infoRow = CCNode::create();
    m_infoRow->setContentWidth(m_width + 17.f);
    m_infoRow->setID("info-row"_spr);

    /* Time Icon */
    auto timeIcon = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
    timeIcon->setLayoutOptions(SimpleAxisLayoutOptions::create()->setMaxRelativeScale(0.6f));
    timeIcon->setID("time-icon"_spr);
    m_infoRow->addChild(timeIcon);

    /* Date Label */
    m_timeLabel = Label::create("Loading... |", "chatFont.fnt");
    m_timeLabel->setID("time-label"_spr);
    m_infoRow->addChild(m_timeLabel);

    /* Size Icon */
    auto sizeIcon = CCSprite::create("size.png"_spr);
    sizeIcon->setLayoutOptions(SimpleAxisLayoutOptions::create()->setMaxRelativeScale(0.6f));
    sizeIcon->setID("size-icon"_spr);
    m_infoRow->addChild(sizeIcon);

    /* Size Label */
    m_sizeLabel = Label::create("Loading...", "chatFont.fnt");
    m_sizeLabel->setID("size-label"_spr);
    m_infoRow->addChild(m_sizeLabel);
    m_infoRow->setLayout(RowLayout::create()->setAxisAlignment(AxisAlignment::Start));
    leftContainer->addChild(m_infoRow);

    for (auto child : leftContainer->getChildrenExt())
        child->setScale(.5f);
    
    /* Right container */
    m_rightContainer = CCNode::create();
    m_rightContainer->setContentSize({m_width / 2, m_height});
    m_rightContainer->setID("right-container"_spr);

    /* Load Button */
    auto loadButtonSprite = ButtonSprite::create("Load", 136, 136, 1.f, false, "goldFont.fnt", "GJ_button_01.png");
    m_loadButton = Button::createWithNode(loadButtonSprite);
    m_loadButton->setScaleMultiplier(1.1f);
    m_loadButton->setScale(.732f);
    m_loadButton->setID("load-button"_spr);
    m_rightContainer->addChild(m_loadButton);

    /* Next Save Label */
    m_nextSaveLabel = Label::createRich("next save in <cy>1</c> hour and <cy>13</c> minutes", "chatFont.fnt");
    m_nextSaveLabel->setID("next-save-label"_spr);
    m_nextSaveLabel->setAnchorPoint({0, 0});
    m_nextSaveLabel->setScale(.4f);
    m_rightContainer->addChild(m_nextSaveLabel);

    /* Loading Spinner */
    m_statusSpinner = LoadingSpinner::create(30.f);
    m_statusSpinner->setID("status-spinner"_spr);
    m_statusSpinner->setContentWidth(40.f);
    m_statusSpinner->setVisible(false);
    m_rightContainer->addChild(m_statusSpinner);

    auto containerLayout = ColumnLayout::create()->setAxisReverse(true)->setAxisAlignment(AxisAlignment::Center)->setAutoScale(false)->setGap(2.f);
    leftContainer->setLayout(containerLayout->setCrossAxisLineAlignment(AxisAlignment::Start));
    m_rightContainer->setLayout(containerLayout->setCrossAxisLineAlignment(AxisAlignment::Center));
    
    mainContainer->addChild(leftContainer);
    mainContainer->addChild(m_rightContainer);

    mainContainer->setLayout(RowLayout::create()->setAxisAlignment(AxisAlignment::Between));
    this->addChildAtPosition(mainContainer, Anchor::Center);

    return true;
}
void GDriveAutoBox::updateStatus()
{
}
