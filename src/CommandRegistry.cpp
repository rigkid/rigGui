#include "CommandRegistry.h"

#include <algorithm>

namespace rigkit {
namespace gui {

void CommandRegistry::upsertMenu(std::vector<MenuAction>& list, MenuAction row) {
	if (row.label.empty() || !row.action) {
		return;
	}
	for (auto& existing : list) {
		if (existing.label == row.label && existing.group == row.group &&
			existing.contextDomain == row.contextDomain) {
			existing = std::move(row);
			return;
		}
	}
	list.push_back(std::move(row));
}

void CommandRegistry::upsertEdit(std::vector<EditAction>& list, EditAction row) {
	if (row.label.empty() || !row.action) {
		return;
	}
	for (auto& existing : list) {
		if (existing.label == row.label && existing.group == row.group &&
			existing.contextDomain == row.contextDomain) {
			existing = std::move(row);
			return;
		}
	}
	list.push_back(std::move(row));
}

void CommandRegistry::registerFileAction(const std::string& label, std::function<void()> action,
										 const std::string& shortcut, const std::string& group,
										 const std::string& contextDomain) {
	upsertMenu(m_fileActions, {label, shortcut, group, contextDomain, std::move(action), {}});
}

void CommandRegistry::registerAppAction(const std::string& label, std::function<void()> action,
										const std::string& shortcut, const std::string& group,
										const std::string& contextDomain) {
	upsertMenu(m_appActions, {label, shortcut, group, contextDomain, std::move(action), {}});
}

void CommandRegistry::registerViewAction(const std::string& label, std::function<void()> action,
										 const std::string& shortcut, const std::string& group,
										 std::function<bool()> isChecked,
										 const std::string& contextDomain) {
	upsertMenu(m_viewActions,
			   {label, shortcut, group, contextDomain, std::move(action), std::move(isChecked)});
}

void CommandRegistry::registerExportAction(const std::string& label, std::function<void()> action) {
	if (label.empty() || !action) {
		return;
	}
	for (auto& pair : m_exportActions) {
		if (pair.first == label) {
			pair.second = std::move(action);
			return;
		}
	}
	m_exportActions.emplace_back(label, std::move(action));
}

void CommandRegistry::registerToolAction(const std::string& id, const std::string& label,
										 const std::string& shortcut,
										 std::function<bool()> isActive,
										 std::function<void()> action, const std::string& icon,
										 const std::string& group,
										 const std::string& contextDomain) {
	if (id.empty() || !action) {
		return;
	}
	ToolAction row{id,
				   label.empty() ? id : label,
				   shortcut,
				   icon,
				   group,
				   contextDomain,
				   std::move(isActive),
				   std::move(action)};
	for (auto& existing : m_toolActions) {
		if (existing.id == row.id) {
			existing = std::move(row);
			return;
		}
	}
	m_toolActions.push_back(std::move(row));
}

void CommandRegistry::registerEditAction(const std::string& label, const std::string& shortcut,
										 std::function<bool()> isEnabled,
										 std::function<void()> action, const std::string& group,
										 const std::string& contextDomain) {
	upsertEdit(m_editActions,
			   {label, shortcut, group, contextDomain, std::move(isEnabled), std::move(action)});
}

void CommandRegistry::registerImageAction(const std::string& label, const std::string& shortcut,
										  std::function<bool()> isEnabled,
										  std::function<void()> action, const std::string& group,
										  const std::string& contextDomain) {
	upsertEdit(m_imageActions,
			   {label, shortcut, group, contextDomain, std::move(isEnabled), std::move(action)});
}

void CommandRegistry::registerItemAction(const std::string& label, const std::string& shortcut,
										 std::function<bool()> isEnabled,
										 std::function<void()> action, const std::string& group,
										 const std::string& contextDomain) {
	upsertEdit(m_itemActions,
			   {label, shortcut, group, contextDomain, std::move(isEnabled), std::move(action)});
}

void CommandRegistry::registerShortcut(const std::string& id, const std::string& label,
									   const std::string& chord, std::function<void()> action) {
	if (id.empty() || !action) {
		return;
	}
	ShortcutAction entry{id, label.empty() ? id : label, chord, std::move(action)};
	bool replaced = false;
	for (auto& existing : m_shortcuts) {
		if (existing.id == entry.id) {
			existing = entry;
			replaced = true;
			break;
		}
	}
	if (!replaced) {
		m_shortcuts.push_back(entry);
	}
	if (m_onShortcutRegistered) {
		m_onShortcutRegistered(entry);
	}
}

void CommandRegistry::noteRecentFile(const std::string& path) {
	if (path.empty()) {
		return;
	}
	m_recentFiles.erase(std::remove(m_recentFiles.begin(), m_recentFiles.end(), path),
						m_recentFiles.end());
	m_recentFiles.insert(m_recentFiles.begin(), path);
	if (m_recentFiles.size() > kMaxRecentFiles) {
		m_recentFiles.resize(kMaxRecentFiles);
	}
	if (m_onRecentChanged) {
		m_onRecentChanged();
	}
}

void CommandRegistry::clearRecentFiles() {
	if (m_recentFiles.empty()) {
		return;
	}
	m_recentFiles.clear();
	if (m_onRecentChanged) {
		m_onRecentChanged();
	}
}

void CommandRegistry::setRecentFiles(std::vector<std::string> files) {
	m_recentFiles = std::move(files);
	if (m_recentFiles.size() > kMaxRecentFiles) {
		m_recentFiles.resize(kMaxRecentFiles);
	}
}

void CommandRegistry::setRecentFileOpenHandler(
	std::function<void(const std::string& path)> handler) {
	m_recentOpenHandler = std::move(handler);
}

void CommandRegistry::clear() {
	m_fileActions.clear();
	m_appActions.clear();
	m_viewActions.clear();
	m_toolActions.clear();
	m_editActions.clear();
	m_imageActions.clear();
	m_itemActions.clear();
	m_exportActions.clear();
	m_shortcuts.clear();
	m_recentFiles.clear();
	m_recentOpenHandler = nullptr;
	m_quitHandler = nullptr;
	m_undoStack = nullptr;
	m_editMode = false;
	m_aboutIntro.clear();
}

} // namespace gui
} // namespace rigkit
