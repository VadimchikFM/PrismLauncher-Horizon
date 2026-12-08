// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "HorizonResourcePages.h"

#include "minecraft/MinecraftInstance.h"
#include "modplatform/horizon/HorizonAPI.h"
#include "ui/dialogs/ResourceDownloadDialog.h"

namespace ResourceDownload {

static ResourceProviderData prepareHorizon()
{
    return {
        .displayName = Horizon::displayName(),
        .icon = Horizon::icon(),
        .id = Horizon::id(),
        .metaEntryBase = Horizon::metaEntryBase(),
        .debugName = Horizon::debugName(),
    };
}

ModPage* Horizon::createModPage(ResourceDownloadDialog* dialog, BaseInstance& instance)
{
    auto* filter = ModFilterWidget::create(&static_cast<MinecraftInstance&>(instance), true);
    // A Horizon mod runs on Horizon, on both sides: there is no loader or side to choose
    filter->hideLoaderAndSideFilters();
    return new ModPage(dialog, instance, prepareHorizon(), &HorizonAPI::get(), filter);
}

ResourcePackResourcePage* Horizon::createResourcePackResourcePage(ResourceDownloadDialog* dialog, BaseInstance& instance)
{
    return new ResourcePackResourcePage(dialog, instance, prepareHorizon(), &HorizonAPI::get());
}

ShaderPackResourcePage* Horizon::createShaderPackResourcePage(ResourceDownloadDialog* dialog, BaseInstance& instance)
{
    return new ShaderPackResourcePage(dialog, instance, prepareHorizon(), &HorizonAPI::get());
}

}  // namespace ResourceDownload
