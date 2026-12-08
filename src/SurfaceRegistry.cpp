#include "SurfaceRegistry.h"

namespace rigkit {
namespace gui {

bool SurfaceRegistry::saveWorkspace(const std::string& name, bool notify) {
	return m_backend.saveWorkspace ? m_backend.saveWorkspace(name, notify) : false;
}

bool SurfaceRegistry::loadWorkspace(const std::string& name, bool notify) {
	return m_backend.loadWorkspace ? m_backend.loadWorkspace(name, notify) : false;
}

std::string SurfaceRegistry::currentWorkspace() const {
	return m_backend.currentWorkspace ? m_backend.currentWorkspace() : std::string{};
}

void SurfaceRegistry::openFileDialog(const std::string& title, std::vector<std::string> filters,
									 FileDialogCallback onSelected) {
	if (m_backend.openFileDialog) {
		m_backend.openFileDialog(title, std::move(filters), std::move(onSelected));
	}
}

void SurfaceRegistry::openFilesDialog(const std::string& title, std::vector<std::string> filters,
									  MultiFileDialogCallback onSelected) {
	if (m_backend.openFilesDialog) {
		m_backend.openFilesDialog(title, std::move(filters), std::move(onSelected));
	}
}

void SurfaceRegistry::saveFileDialog(const std::string& title, std::vector<std::string> filters,
									 FileDialogCallback onSelected,
									 const std::string& defaultName) {
	if (m_backend.saveFileDialog) {
		m_backend.saveFileDialog(title, std::move(filters), std::move(onSelected), defaultName);
	}
}

void SurfaceRegistry::openFolderDialog(const std::string& title, FileDialogCallback onSelected,
									   const std::string& startDir) {
	if (m_backend.openFolderDialog) {
		m_backend.openFolderDialog(title, std::move(onSelected), startDir);
	}
}

std::vector<std::string> SurfaceRegistry::fileDialogPinnedFolders() const {
	return m_backend.pinnedFolders ? m_backend.pinnedFolders() : std::vector<std::string>{};
}

void SurfaceRegistry::setFileDialogPinnedFolders(const std::vector<std::string>& paths) {
	if (m_backend.setPinnedFolders) {
		m_backend.setPinnedFolders(paths);
	}
}

std::string SurfaceRegistry::fileDialogView() const {
	return m_backend.fileDialogView ? m_backend.fileDialogView() : std::string{};
}

void SurfaceRegistry::setFileDialogView(const std::string& mode) {
	if (m_backend.setFileDialogView) {
		m_backend.setFileDialogView(mode);
	}
}

void SurfaceRegistry::showNotification(const std::string& message, NotificationType type,
									   float duration) {
	if (m_backend.notify) {
		m_backend.notify(message, type, duration);
	}
}

} // namespace gui
} // namespace rigkit
