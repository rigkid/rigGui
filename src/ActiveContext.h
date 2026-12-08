#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace rigkit {
namespace gui {

/**
 * @brief Active document / domain context shared across studio chrome.
 * @details Document tabs call `GuiShell::setActiveContext("vector", docId)`
 *          (or `"pixel"`, `"plotter"`, `"layout"`, etc.) on focus so shared
 *          `SlotPanel` roles (`Layers`, `Properties`, `Color`) and the tool
 *          rail automatically follow the active document without duplicate
 *          windows or workspace hacks.
 */
struct ActiveContext {
	std::string domain;
	uint64_t docId = 0;

	bool empty() const { return domain.empty() && docId == 0; }

	/// Empty slot/tool domain always matches; otherwise matches the active domain.
	bool matchesDomain(const std::string& slotDomain) const {
		if (slotDomain.empty()) {
			return true;
		}
		if (domain.empty()) {
			return true;
		}
		return slotDomain == domain;
	}

	bool operator==(const ActiveContext& o) const { return domain == o.domain && docId == o.docId; }
	bool operator!=(const ActiveContext& o) const { return !(*this == o); }
};

using ActiveContextListener = std::function<void(const ActiveContext&)>;

} // namespace gui
} // namespace rigkit
