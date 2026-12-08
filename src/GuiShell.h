#pragma once

#include "ActiveContext.h"
#include "CommandRegistry.h"
#include "PanelIds.h"
#include "SurfaceRegistry.h"

#include <cstdint>
#include <string>
#include <vector>

namespace rigkit {
namespace gui {

/**
 * @brief Single concrete toolkit-free GUI shell shared across UI fulfillments.
 * @details Owns `CommandRegistry`, `ActiveContext`, and `SurfaceRegistry`.
 *          `rigImGui`, `rigImTui`, and (via `GuiJson`) `rigWebUi` read and
 *          fulfill the exact same shell state without duplicating action lists
 *          or pulling Dear ImGui into core/data packs.
 */
class GuiShell {
  public:
	CommandRegistry& commands() { return m_commands; }
	const CommandRegistry& commands() const { return m_commands; }

	SurfaceRegistry& surfaces() { return m_surfaces; }
	const SurfaceRegistry& surfaces() const { return m_surfaces; }

	/// Update the active document / domain context (e.g. "vector", "pixel", "layout").
	void setActiveContext(const std::string& domain, uint64_t docId = 0);
	const ActiveContext& activeContext() const { return m_activeContext; }
	const std::string& activeContextDomain() const { return m_activeContext.domain; }
	uint64_t activeContextDocId() const { return m_activeContext.docId; }

	/// Subscribe to active context changes (returns listener id; 0 = invalid).
	int addActiveContextListener(ActiveContextListener listener);
	void removeActiveContextListener(int id);

	// Convenience pass-throughs (mirrors ergonomic registration style).
	void setUndoStack(UndoStack* stack) { m_commands.setUndoStack(stack); }
	UndoStack* undoStack() const { return m_commands.undoStack(); }

	void setEditMode(bool enabled) { m_commands.setEditMode(enabled); }
	bool editMode() const { return m_commands.editMode(); }

	bool saveWorkspace(const std::string& name, bool notify = true) {
		return m_surfaces.saveWorkspace(name, notify);
	}
	bool loadWorkspace(const std::string& name, bool notify = true) {
		return m_surfaces.loadWorkspace(name, notify);
	}
	std::string currentWorkspace() const { return m_surfaces.currentWorkspace(); }

	void openFileDialog(const std::string& title, std::vector<std::string> filters,
						FileDialogCallback onSelected) {
		m_surfaces.openFileDialog(title, std::move(filters), std::move(onSelected));
	}
	void openFilesDialog(const std::string& title, std::vector<std::string> filters,
						 MultiFileDialogCallback onSelected) {
		m_surfaces.openFilesDialog(title, std::move(filters), std::move(onSelected));
	}
	void saveFileDialog(const std::string& title, std::vector<std::string> filters,
						FileDialogCallback onSelected, const std::string& defaultName = {}) {
		m_surfaces.saveFileDialog(title, std::move(filters), std::move(onSelected), defaultName);
	}
	void openFolderDialog(const std::string& title, FileDialogCallback onSelected,
						  const std::string& startDir = {}) {
		m_surfaces.openFolderDialog(title, std::move(onSelected), startDir);
	}

	void showNotification(const std::string& message,
						  NotificationType type = NotificationType::Info, float duration = -1.f) {
		m_surfaces.showNotification(message, type, duration);
	}

	void reset();

  private:
	struct ListenerEntry {
		int id = 0;
		ActiveContextListener fn;
	};

	CommandRegistry m_commands;
	SurfaceRegistry m_surfaces;
	ActiveContext m_activeContext;
	std::vector<ListenerEntry> m_contextListeners;
	int m_nextListenerId = 1;
};

} // namespace gui
} // namespace rigkit
