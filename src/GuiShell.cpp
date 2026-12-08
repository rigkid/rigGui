#include "GuiShell.h"

#include <algorithm>

namespace rigkit {
namespace gui {

void GuiShell::setActiveContext(const std::string& domain, uint64_t docId) {
	ActiveContext next{domain, docId};
	if (next == m_activeContext) {
		return;
	}
	m_activeContext = std::move(next);
	const auto listeners = m_contextListeners;
	for (const auto& entry : listeners) {
		if (entry.fn) {
			entry.fn(m_activeContext);
		}
	}
}

int GuiShell::addActiveContextListener(ActiveContextListener listener) {
	if (!listener) {
		return 0;
	}
	const int id = m_nextListenerId++;
	m_contextListeners.push_back({id, std::move(listener)});
	return id;
}

void GuiShell::removeActiveContextListener(int id) {
	m_contextListeners.erase(std::remove_if(m_contextListeners.begin(), m_contextListeners.end(),
											[id](const ListenerEntry& e) { return e.id == id; }),
							 m_contextListeners.end());
}

void GuiShell::reset() {
	m_commands.clear();
	m_surfaces.unbindBackend();
	m_activeContext = {};
	m_contextListeners.clear();
}

} // namespace gui
} // namespace rigkit
