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

#pragma once

#include "ui/pages/modplatform/ModPage.h"
#include "ui/pages/modplatform/ResourcePackPage.h"
#include "ui/pages/modplatform/ShaderPackPage.h"

/**
 * Horizon's registry (HorizonAPI) in the launcher's download dialogs, beside Modrinth and CurseForge: its mods for an
 * instance launched with Horizon, and its resource packs and shader packs.
 */
namespace ResourceDownload {

namespace Horizon {
static inline QString displayName()
{
    return "Horizon";
}
static inline QIcon icon()
{
    return QIcon::fromTheme("horizon");
}
static inline QString id()
{
    return "horizon";
}
static inline QString debugName()
{
    return "Horizon";
}
static inline QString metaEntryBase()
{
    return "HorizonPacks";
}

ModPage* createModPage(ResourceDownloadDialog* dialog, BaseInstance& instance);
ResourcePackResourcePage* createResourcePackResourcePage(ResourceDownloadDialog* dialog, BaseInstance& instance);
ShaderPackResourcePage* createShaderPackResourcePage(ResourceDownloadDialog* dialog, BaseInstance& instance);
}  // namespace Horizon

}  // namespace ResourceDownload
