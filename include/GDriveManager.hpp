#pragma once
using namespace geode::prelude;

#include "GDrivePopup.hpp"
#include "GDriveSigninPopup.hpp"
#include "GDriveConsts.hpp"

using folderdata_map = std::map<std::string, std::string>;         // var = value
using sizedata_map = std::map<std::string, folderdata_map>;        // username = [var, value]
using slotdata_map = std::unordered_map<std::string, std::string>; // var = value
using metadata_map = std::unordered_map<int, slotdata_map>;        // slot = [var, value]

class GDriveManager : public cocos2d::CCObject
{
  public:
    enum class Status
    {
        Idle,
        Waiting,
        Working
    };

    enum class boxType
    {
        Slot,
        Auto
    };

    struct fileRevision
    {
        std::string id;
        std::string time;
        size_t size;
        bool keepForever;
    };

    GDriveManager(const GDriveManager &) = delete;
    GDriveManager &operator=(const GDriveManager &) = delete;
    static GDriveManager *getInstance();

    void signin();
    void verify();
    arc::Future<void> signout(bool openAgain, std::string error);
    arc::Future<std::string> getEmail();
    async::TaskHolder<std::string> *getEmailListner();

    void setCurrentPopup(GDrivePopup *popup);
    GDrivePopup *getCurrentPopup();
    void setCurrentSigninPopup(GDriveSigninPopup *signinPopup);
    GDriveSigninPopup *getCurrentSigninPopup();

    void addToQueue(GDriveSlotBox *box, int slot = -999);
    void removeFromQueue(int slot);
    void removeBoxPointer(int slot);
    void checkForAutoBackup();
    Status checkStatus(GDriveSlotBox *box);

    void loadData(int slot);
    arc::Future<Result<void>> downloadSave(int slot, web::WebRequest responseReq, GDriveConsts::slotType saveFileType = GDriveConsts::slotType::Old, ByteVector saveFile = {});
    size_t getSaveProgress();
    size_t getSaveTotal();

    arc::Future<Result<void>> getMetadata();
    async::TaskHolder<Result<void>> *getMetadataListner();
    bool getMetadataStatus();
    metadata_map *getMetadataMap();
    arc::Future<Result<sizedata_map>> getSizeInfo();

    arc::Future<Result<std::pair<std::string, GDriveConsts::slotInformation>>> getFileID(int slot, bool autoCreateFolder, std::string defaultParentID = "");
    arc::Future<Result<void>> setDescription(std::string description, int slot);
    arc::Future<Result<void>> deleteFile(int slot);

    void showError(std::string_view title = "GDriveBackup", std::string_view error = "", bool invasive = true, bool includeDefaultBody = true);


    // i feel like im using these wrong... ¯\_(ツ)_/¯
    struct boxPercentageEvent : Event<boxPercentageEvent, bool(size_t size), void(int slot)>
    {
        using Event::Event;
    };
    struct boxMessageEvent : Event<boxMessageEvent, bool(std::string message), void(int slot)>
    {
        using Event::Event;
    };
    struct loadLayerSetPercentageEvent : Event<loadLayerSetPercentageEvent, bool(size_t progress), void()>
    {
        using Event::Event;
    };
    struct loadLayerSetMessageEvent : Event<loadLayerSetMessageEvent, bool(std::string message), void()>
    {
        using Event::Event;
    };
    struct loadLayerShowPercentageEvent : Event<loadLayerShowPercentageEvent, bool(size_t total), void()>
    {
        using Event::Event;
    };
    struct loadLayerhidePercentageEvent : Event<loadLayerhidePercentageEvent, bool(), void()>
    {
        using Event::Event;
    };
    struct loadLayerShowInfoEvent : Event<loadLayerShowInfoEvent, bool(GDriveConsts::slotInformation info), void()>
    {
        using Event::Event;
    };
  private:
    GDriveManager();

    void updateQueue();

    void saveData(int slot);
    arc::Future<Result<void>> uploadSave(int slot, web::WebRequest responseReq);
    bool loadGameManagerData(std::string_view GMString);
    bool loadLocalLevelManagerData(std::string_view LLMString);
    size_t getLoadProgress();
    size_t getLoadTotal();

    void setGettingMetadataStatus(bool status);
    void clearMetadata();

    arc::Future<Result<std::string>> findFolder(std::string name, bool findByaccountID, std::string accountID = "", std::string parentID = "");
    arc::Future<Result<std::string>> createFolder(std::string name, std::string accountID = "", std::string parentID = "");
    arc::Future<Result<void>> renameFolder(std::string fileID, std::string name, std::string accountID);
    arc::Future<Result<std::string>> getMainFolderID(bool autoCreate = true);
    arc::Future<Result<std::string>> getUserFolderID(bool autoCreate = true);
    constexpr std::string getSaveFilename(int slot);

    arc::Future<std::vector<fileRevision>> getRevisionList(int slot);

    arc::Future<std::string> getRefreshToken();
    arc::Future<std::string> getAccessToken();

    std::string m_androidID;

    GDrivePopup *m_currentPopup = nullptr;
    GDriveSigninPopup *m_currentSigninPopup = nullptr;

    async::TaskHolder<Result<void>> m_saveListener;
    async::TaskHolder<Result<void>> m_loadListener;
    async::TaskHolder<Result<void>> m_metadataListener;
    async::TaskHolder<std::string> m_emailListener;

    // std::unordered_map<int, std::pair<CCNode*, boxType>> m_saveQueuePointers;
    // std::vector<int> m_saveBueue;
    std::unordered_map<int, GDriveSlotBox *> m_saveQueue;

    size_t m_saveProgress = 0;
    size_t m_saveTotal = 0;

    size_t m_loadProgress = 0;
    size_t m_loadTotal = 0;
    static constexpr size_t m_chunkSize = 256 * 1024 * 256;

    metadata_map m_metadataMap;
    bool m_gettingMetadata = false;
};