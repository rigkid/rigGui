#pragma once

/**
 * @file
 * @brief `.rig` codecs for the `rig.ui.*` PODs in **rigComponent**.
 */

namespace rigkit {
namespace project {
class ComponentSerializerRegistry;
}

namespace gui {

/**
 * @brief File the `rig.ui.*` codecs on a document registry.
 * @details Call from `rigGui::setup` with `ecs->serializers()`. Covers
 * `CUiPanel`, `CUiGroup`, `CUiControl`, and `CUiAction`; stored panel / group /
 * target handles are rewritten after load by the group codec's remap. It does
 * not register the components and does not draw anything.
 */
void registerUiSerializers(project::ComponentSerializerRegistry& registry);

} // namespace gui
} // namespace rigkit
