#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace rigkit {
namespace gui {

/// Drop target zone relative to a layer row during drag-drop reorder.
enum class LayerDropZone { None, Before, Into, After };

/**
 * @brief Opt-in header bar descriptor for a unified Layers panel.
 * @details All fields default off. Domains opt in only to what they need
 *          (e.g. Pixel opts into Blend Mode + Opacity + Fill + Clip-to).
 */
struct LayerHeaderOpts {
	bool showBlendMode = false;
	int blendModeIndex = 0;
	std::vector<const char*> blendModeNames;
	std::function<void(int)> onBlendModeChanged;

	bool showOpacity = false;
	float opacity = 1.0f; ///< 0..1
	const char* opacityLabel = "Opacity";
	std::function<void(float)> onOpacityChanged;
	std::function<void()> onOpacityActivated;
	std::function<void()> onOpacityDeactivated;

	bool showFillOpacity = false;
	float fillOpacity = 1.0f; ///< 0..1
	std::function<void(float)> onFillOpacityChanged;
	std::function<void()> onFillOpacityActivated;
	std::function<void()> onFillOpacityDeactivated;

	bool disabled = false; ///< True when no active layer supports header controls.

	bool anyEnabled() const { return showBlendMode || showOpacity || showFillOpacity; }
};

/**
 * @brief Declarative descriptor for one row in a unified Layers stack.
 * @details Baseline row (zero opt-ins): `[eye (left)] [lock] [name]` with
 *          full-row selection highlight and **top = front** ordering.
 *          Every extra visual/interaction feature defaults off.
 */
struct LayerRowDesc {
	// --- Baseline (always active) ---
	uint64_t id = 0; ///< Stable row ID (entity id or domain index).
	std::string name;
	bool visible = true;
	bool locked = false;
	bool selected = false;

	/// Baseline chrome controls (leave true for layers; may disable on sub-items).
	bool showEye = true;
	bool showLock = true;
	bool eyeDisabled = false;
	bool lockDisabled = false;

	// --- Opt-in extras (all default off) ---
	int depth = 0; ///< Tree indentation depth (0 = top-level).
	bool hasChildren = false;
	bool expanded = false;
	bool isGroup = false; ///< Draws group/folder accent when true.
	bool clipped = false; ///< Draws clip-to-below indicator when true.

	bool hasColorChip = false;
	std::array<float, 4> colorRgba = {0.f, 0.f, 0.f, 1.f};
	bool colorEditable = false;

	/// Opaque GPU texture handle (ImTextureID cast to uint64_t; 0 = no thumb).
	uint64_t thumbHandle = 0;
	bool thumbChecker = true;
	bool thumbFlipY = false;

	bool hasMask = false;
	uint64_t maskHandle = 0; ///< 0 draws a neutral mask tile when hasMask == true.
	bool maskSelected = false;
	bool maskDisabled = false;
	bool maskLinked = false;

	bool allowRename = false; ///< Double-click inline rename.
	bool dimmed = false;	  ///< Muted name styling (e.g. hidden ancestor or locked).
	std::string badge;		  ///< Optional right-aligned muted label (path count, fx, etc.).
	std::string tooltip;	  ///< Optional hover tooltip on name.

	// Drag-drop reorder opt-in (default off).
	bool allowDrag = false;
	bool allowDropBefore = true;
	bool allowDropAfter = true;
	bool allowDropInto = false;
};

/**
 * @brief Pinned footer descriptor for a unified Layers panel.
 * @details Baseline ships `+` (new layer) and `Delete` (trash).
 */
struct LayerFooterOpts {
	bool showAdd = true;
	bool canAdd = true;
	const char* addTooltip = "New layer";
	std::function<void()> onAdd;

	bool showDelete = true;
	bool canDelete = true;
	const char* deleteTooltip = "Delete layer";
	std::function<void()> onDelete;
};

/**
 * @brief Interaction callbacks invoked by the fulfillment when the user interacts with rows.
 */
struct LayerStackCallbacks {
	std::function<void(uint64_t id, bool visible)> onToggleVisible;
	std::function<void(uint64_t id, bool locked)> onToggleLock;
	/// Click selection (`ctrl`, `shift` modifiers passed for opt-in multi-select).
	std::function<void(uint64_t id, bool ctrl, bool shift)> onSelect;
	std::function<void(uint64_t id, bool expanded)> onToggleExpand;
	std::function<void(uint64_t id, const std::string& newName)> onRename;
	std::function<void(uint64_t id, const std::array<float, 4>& rgba)> onColorChanged;
	std::function<void(uint64_t id)> onSelectMask;
	std::function<void(uint64_t id)> onToggleMaskDisabled;
	std::function<void(uint64_t id)> onToggleMaskLinked;
	std::function<void(uint64_t draggedId, uint64_t targetId, LayerDropZone zone)> onDrop;
	/// Optional right-click context menu drawer (fulfillment-specific).
	std::function<void(uint64_t id)> onContextMenu;
	/// Optional extra inline widget drawn on the right side of the row (before badge).
	std::function<void(uint64_t id)> onRowTrailing;
};

} // namespace gui
} // namespace rigkit
