#pragma once

/**
 * @file
 * @brief `.rig` codecs for the @c rig.ui\.* PODs in **rigComponent**.
 */

namespace rigkit {
namespace project {
class ComponentSerializerRegistry;
}

namespace gui {

/**
 * @brief File the @c rig.ui\.* codecs on a document registry.
 * @details Call from `rigGui::setup` (or `rigImGui::setup`) with `ecs->serializers()`.
 * Covers `CUiPanel`, `CUiGroup`, `CUiControl`, and `CUiAction`; stored numeric
 * `eN` handles are remapped after `.rig` load and symbolic Contract document ids
 * resolve after Contract import via the group codec's hooks. It does not register
 * the components and does not draw anything.
 */
void registerUiSerializers(project::ComponentSerializerRegistry& registry);

} // namespace gui
} // namespace rigkit
