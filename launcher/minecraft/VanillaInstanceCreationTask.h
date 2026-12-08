#pragma once

#include <memory>
#include "BaseVersion.h"
#include "InstanceTask.h"
#include "minecraft/MinecraftInstance.h"

class VanillaCreationTask final : public InstanceTask {
    Q_OBJECT
   public:
    explicit VanillaCreationTask(BaseVersion::Ptr version) : m_version(std::move(version)) {}
    VanillaCreationTask(BaseVersion::Ptr version, QString loader, BaseVersion::Ptr loaderVersion);

    void executeTask() override;

    /// Makes the instance one that is launched with Horizon, the game rewritten in Rust, instead of Java.
    /// @param version the Horizon it plays: a release's tag, or nothing for the newest Nightly.
    void setUseHorizon(bool useHorizon, QString version = {})
    {
        m_useHorizon = useHorizon;
        m_horizonVersion = std::move(version);
    }

   private:
    std::unique_ptr<MinecraftInstance> m_instance;
    bool m_useHorizon = false;
    QString m_horizonVersion;

    // Version to update to / create of the instance.
    BaseVersion::Ptr m_version;

    bool m_usingLoader = false;
    QString m_loader;
    BaseVersion::Ptr m_loaderVersion;
};
