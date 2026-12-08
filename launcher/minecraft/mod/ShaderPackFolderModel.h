#pragma once

#include "ResourceFolderModel.h"
#include "minecraft/mod/ShaderPack.h"
#include "minecraft/mod/tasks/LocalShaderPackParseTask.h"

class ShaderPackFolderModel : public ResourceFolderModel {
    Q_OBJECT

   public:
    explicit ShaderPackFolderModel(const QDir& dir, MinecraftInstance* instance, bool isIndexed, bool createDir, QObject* parent = nullptr);

    QString id() const override { return "shaderpacks"; }

    /** The pack's image, before its name: Horizon's packs have one, and so may the platform it came from */
    QList<MultiDecorationItemDelegate::Icon> icons(int row) const override;
    bool supportsImage() const override { return true; }

    [[nodiscard]] Resource* createResource(const QFileInfo& info) override { return new ShaderPack(info); }

    [[nodiscard]] Task* createParseTask(Resource& resource) override
    {
        return new LocalShaderPackParseTask(m_nextResolutionTicket, static_cast<ShaderPack&>(resource));
    }

    QDir indexDir() const override { return m_dir; }

    Task* createPreUpdateTask() override;

    // avoid watching twice
    virtual bool startWatching() override { return ResourceFolderModel::startWatching({ m_dir.absolutePath() }); }
    virtual bool stopWatching() override { return ResourceFolderModel::stopWatching({ m_dir.absolutePath() }); }

    RESOURCE_HELPERS(ShaderPack);

   private:
    QMutex m_migrateLock;
};
