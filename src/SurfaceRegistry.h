#pragma once

#include "core/IMui.h"

#include <functional>
#include <string>
#include <vector>

namespace rigkit {
namespace gui {

using FileDialogCallback = std::function<void(const std::string& path)>;
using MultiFileDialogCallback = std::function<void(const std::vector<std::string>& paths)>;

/**
 * @brief Toolkit-free dispatch for workspaces, file/folder dialogs, and notifications.
 * @details Fulfillments (`rigImGui`, `rigImTui`, or remote/web adapters) bind
 *          concrete handlers here on attach and clear them on detach. Callers
 *          never need Dear ImGui headers to request dialogs, switch workspaces,
 *          or emit notifications.
 */
class SurfaceRegistry {
  public:
	struct Backend {
		std::function<bool(const std::string& name, bool notify)> saveWorkspace;
		std::function<bool(const std::string& name, bool notify)> loadWorkspace;
		std::function<std::string()> currentWorkspace;

		std::function<void(const std::string& title, std::vector<std::string> filters,
						   FileDialogCallback onSelected)>
			openFileDialog;
		std::function<void(const std::string& title, std::vector<std::string> filters,
						   MultiFileDialogCallback onSelected)>
			openFilesDialog;
		std::function<void(const std::string& title, std::vector<std::string> filters,
						   FileDialogCallback onSelected, const std::string& defaultName)>
			saveFileDialog;
		std::function<void(const std::string& title, FileDialogCallback onSelected,
						   const std::string& startDir)>
			openFolderDialog;

		std::function<std::vector<std::string>()> pinnedFolders;
		std::function<void(const std::vector<std::string>&)> setPinnedFolders;
		std::function<std::string()> fileDialogView;
		std::function<void(const std::string&)> setFileDialogView;

		std::function<void(const std::string& message, NotificationType type, float duration)>
			notify;
	};

	void bindBackend(Backend backend) { m_backend = std::move(backend); }
	void unbindBackend() { m_backend = {}; }

	bool saveWorkspace(const std::string& name, bool notify = true);
	bool loadWorkspace(const std::string& name, bool notify = true);
	std::string currentWorkspace() const;

	void openFileDialog(const std::string& title, std::vector<std::string> filters,
						FileDialogCallback onSelected);
	void openFilesDialog(const std::string& title, std::vector<std::string> filters,
						 MultiFileDialogCallback onSelected);
	void saveFileDialog(const std::string& title, std::vector<std::string> filters,
						FileDialogCallback onSelected, const std::string& defaultName = {});
	void openFolderDialog(const std::string& title, FileDialogCallback onSelected,
						  const std::string& startDir = {});

	std::vector<std::string> fileDialogPinnedFolders() const;
	void setFileDialogPinnedFolders(const std::vector<std::string>& paths);
	std::string fileDialogView() const;
	void setFileDialogView(const std::string& mode);

	void showNotification(const std::string& message,
						  NotificationType type = NotificationType::Info, float duration = -1.f);

  private:
	Backend m_backend;
};

} // namespace gui
} // namespace rigkit
