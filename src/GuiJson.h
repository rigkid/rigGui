#pragma once

#include "core/json.h"
#include "GuiShell.h"
#include "LayerModel.h"

#include <vector>

namespace rigkit {
namespace gui {

/**
 * @brief Serialize `GuiShell` state and `LayerRowDesc` stacks to RigKit JSON.
 * @details Allows `rigWebUi` (ESP32, `RigViewer`, `RigPlayer`) or remote
 *          automation to read menus, tools, active context, and layers over
 *          `/api/*` without linking Dear ImGui.
 */
json snapshotContext(const ActiveContext& ctx);
json snapshotCommands(const CommandRegistry& cmds, const ActiveContext& ctx = {});
json snapshotLayers(const std::vector<LayerRowDesc>& rows, const LayerHeaderOpts* header = nullptr);

} // namespace gui
} // namespace rigkit
