#pragma once

#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace rigkit {
class UndoStack;
} // namespace rigkit

namespace rigkit {
namespace gui {

/// Menu row for File / App / View menus.
struct MenuAction {
	std::string label;
	std::string shortcut;
	std::string group;		   ///< Submenu label; empty = top-level row.
	std::string contextDomain; ///< Empty = always active; non-empty = domain-scoped.
	std::function<void()> action;
	std::function<bool()> isChecked; ///< Optional checkmark predicate.
};

/// Tool rail action (optionally grouped into a flyout and scoped to a domain).
struct ToolAction {
	std::string id;
	std::string label;
	std::string shortcut;
	std::string icon;		   ///< Optional icon glyph (e.g. FontAwesome UTF-8).
	std::string group;		   ///< Optional flyout group id.
	std::string contextDomain; ///< Empty = global tool; non-empty = domain-scoped.
	std::function<bool()> isActive;
	std::function<void()> action;
};

/// Menu row for Edit / Image / Item menus (supports enable predicate).
struct EditAction {
	std::string label;
	std::string shortcut;
	std::string group;		   ///< Submenu label; empty = top-level row.
	std::string contextDomain; ///< Empty = always active; non-empty = domain-scoped.
	std::function<bool()> isEnabled;
	std::function<void()> action;
};

/// Named keyboard shortcut registration.
struct ShortcutAction {
	std::string id;
	std::string label;
	std::string chord;
	std::function<void()> action;
};

/**
 * @brief Toolkit-free command, menu, tool, shortcut, and undo registry.
 * @details Owned by `GuiShell`. Shared by `rigImGui`, `rigImTui`, and (via
 *          `GuiJson`) `rigWebUi` so chrome fulfillments never duplicate action
 *          storage and chrome swaps preserve registered commands.
 */
class CommandRegistry {
  public:
	static constexpr size_t kMaxRecentFiles = 12;

	void registerFileAction(const std::string& label, std::function<void()> action,
							const std::string& shortcut = {}, const std::string& group = {},
							const std::string& contextDomain = {});
	void registerAppAction(const std::string& label, std::function<void()> action,
						   const std::string& shortcut = {}, const std::string& group = {},
						   const std::string& contextDomain = {});
	void registerViewAction(const std::string& label, std::function<void()> action,
							const std::string& shortcut = {}, const std::string& group = {},
							std::function<bool()> isChecked = {},
							const std::string& contextDomain = {});
	void registerExportAction(const std::string& label, std::function<void()> action);
	void registerToolAction(const std::string& id, const std::string& label,
							const std::string& shortcut, std::function<bool()> isActive,
							std::function<void()> action, const std::string& icon = {},
							const std::string& group = {}, const std::string& contextDomain = {});
	void registerEditAction(const std::string& label, const std::string& shortcut,
							std::function<bool()> isEnabled, std::function<void()> action,
							const std::string& group = {}, const std::string& contextDomain = {});
	void registerImageAction(const std::string& label, const std::string& shortcut,
							 std::function<bool()> isEnabled, std::function<void()> action,
							 const std::string& group = {}, const std::string& contextDomain = {});
	void registerItemAction(const std::string& label, const std::string& shortcut,
							std::function<bool()> isEnabled, std::function<void()> action,
							const std::string& group = {}, const std::string& contextDomain = {});
	void registerShortcut(const std::string& id, const std::string& label, const std::string& chord,
						  std::function<void()> action);

	/// Recent files (newest first; duplicates promoted to front).
	void noteRecentFile(const std::string& path);
	void clearRecentFiles();
	void setRecentFiles(std::vector<std::string> files);
	void setRecentFileOpenHandler(std::function<void(const std::string& path)> handler);

	/// Hook invoked when recent files change (used by fulfillment for persistence).
	void setOnRecentFilesChanged(std::function<void()> cb) { m_onRecentChanged = std::move(cb); }
	/// Hook invoked when a shortcut is registered/updated (fulfillment binds key chord).
	void setOnShortcutRegistered(std::function<void(const ShortcutAction&)> cb) {
		m_onShortcutRegistered = std::move(cb);
	}

	void setUndoStack(UndoStack* stack) { m_undoStack = stack; }
	UndoStack* undoStack() const { return m_undoStack; }

	void setEditMode(bool enabled) { m_editMode = enabled; }
	bool editMode() const { return m_editMode; }

	void setAboutIntro(std::string text) { m_aboutIntro = std::move(text); }
	const std::string& aboutIntro() const { return m_aboutIntro; }

	void setQuitHandler(std::function<void()> handler) { m_quitHandler = std::move(handler); }
	const std::function<void()>& quitHandler() const { return m_quitHandler; }

	const std::vector<MenuAction>& fileActions() const { return m_fileActions; }
	const std::vector<MenuAction>& appActions() const { return m_appActions; }
	const std::vector<MenuAction>& viewActions() const { return m_viewActions; }
	const std::vector<ToolAction>& toolActions() const { return m_toolActions; }
	const std::vector<EditAction>& editActions() const { return m_editActions; }
	const std::vector<EditAction>& imageActions() const { return m_imageActions; }
	const std::vector<EditAction>& itemActions() const { return m_itemActions; }
	const std::vector<std::pair<std::string, std::function<void()>>>& exportActions() const {
		return m_exportActions;
	}
	const std::vector<ShortcutAction>& shortcuts() const { return m_shortcuts; }
	const std::vector<std::string>& recentFiles() const { return m_recentFiles; }
	const std::function<void(const std::string&)>& recentFileOpenHandler() const {
		return m_recentOpenHandler;
	}

	void clear();

  private:
	static void upsertMenu(std::vector<MenuAction>& list, MenuAction row);
	static void upsertEdit(std::vector<EditAction>& list, EditAction row);

	std::vector<MenuAction> m_fileActions;
	std::vector<MenuAction> m_appActions;
	std::vector<MenuAction> m_viewActions;
	std::vector<ToolAction> m_toolActions;
	std::vector<EditAction> m_editActions;
	std::vector<EditAction> m_imageActions;
	std::vector<EditAction> m_itemActions;
	std::vector<std::pair<std::string, std::function<void()>>> m_exportActions;
	std::vector<ShortcutAction> m_shortcuts;
	std::vector<std::string> m_recentFiles;
	std::function<void(const std::string&)> m_recentOpenHandler;
	std::function<void()> m_onRecentChanged;
	std::function<void(const ShortcutAction&)> m_onShortcutRegistered;
	std::function<void()> m_quitHandler;
	UndoStack* m_undoStack = nullptr;
	bool m_editMode = false;
	std::string m_aboutIntro;
};

} // namespace gui
} // namespace rigkit
