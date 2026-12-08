#include "ShaderPackFolderModel.h"

#include <QIcon>

#include "FileSystem.h"
#include "modplatform/ResourceRemoteInfo.h"

ShaderPackFolderModel::ShaderPackFolderModel(const QDir& dir, MinecraftInstance* instance, bool isIndexed, bool createDir, QObject* parent)
    : ResourceFolderModel(dir, instance, isIndexed, createDir, parent)
{
    // Shader packs mostly say nothing of themselves: what the platform they came from says of them fills in
    new ResourceRemoteInfo(
        this,
        [](Resource& resource, const ResourceRemoteInfo::Info& info) {
            auto& pack = static_cast<ShaderPack&>(resource);
            auto details = pack.details();
            if (details.description.isEmpty()) {
                details.description = info.summary;
            }
            if (details.authors.isEmpty()) {
                details.authors = info.authors;
            }
            if (details.license.isEmpty()) {
                details.license = info.license;
            }
            pack.setDetails(details);
        },
        [](Resource& resource, const QImage& image, const QString& path) {
            auto& pack = static_cast<ShaderPack&>(resource);
            // The pack's own icon comes first
            if (!pack.hasImage() || (!pack.imageSource().isEmpty() && pack.imageSource() != path)) {
                pack.setImage(image, path);
            }
        });
}

QList<MultiDecorationItemDelegate::Icon> ShaderPackFolderModel::icons(int row) const
{
    auto result = ResourceFolderModel::icons(row);

    if (m_showImages) {
        static const QSize s_iconSize = { 32, 32 };

        QIcon icon;
        if (const auto pixmap = at(row).image(s_iconSize, Qt::KeepAspectRatio); !pixmap.isNull()) {
            icon = pixmap;
        } else {
            icon = QIcon::fromTheme("shaderpacks");
        }

        result.prepend({ .icon = icon, .size = s_iconSize });
    }

    return result;
}

namespace {
class ShaderPackIndexMigrateTask : public Task {
    Q_OBJECT
   public:
    ShaderPackIndexMigrateTask(QDir resourceDir, QDir indexDir) : m_resourceDir(std::move(resourceDir)), m_indexDir(std::move(indexDir)) {}

    void executeTask() override
    {
        if (!m_indexDir.exists()) {
            qDebug() << m_indexDir.absolutePath() << "does not exist; nothing to migrate";
            emitSucceeded();
            return;
        }

        QStringList pwFiles = m_indexDir.entryList({ "*.pw.toml" }, QDir::Files);
        bool movedAll = true;

        for (const auto& file : pwFiles) {
            QString src = m_indexDir.filePath(file);
            QString dest = m_resourceDir.filePath(file);

            if (FS::move(src, dest)) {
                qDebug() << "Moved" << src << "to" << dest;
            } else {
                movedAll = false;
            }
        }

        if (!movedAll) {
            // FIXME: not shown in the UI
            emitFailed(tr("Failed to migrate shaderpack metadata from .index"));
            return;
        }

        if (!FS::deletePath(m_indexDir.absolutePath())) {
            emitFailed(tr("Failed to remove old .index dir"));
            return;
        }

        emitSucceeded();
    }

   private:
    QDir m_resourceDir, m_indexDir;
};
}  // namespace

Task* ShaderPackFolderModel::createPreUpdateTask()
{
    return new ShaderPackIndexMigrateTask(m_dir, ResourceFolderModel::indexDir());
}

#include "ShaderPackFolderModel.moc"
