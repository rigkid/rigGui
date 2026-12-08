#include "GuiJson.h"

namespace rigkit {
namespace gui {

json snapshotContext(const ActiveContext& ctx) {
	return json{{"domain", ctx.domain}, {"docId", ctx.docId}};
}

json snapshotCommands(const CommandRegistry& cmds, const ActiveContext& ctx) {
	auto menuArr = [&](const std::vector<MenuAction>& rows) {
		json arr = json::array();
		for (const auto& r : rows) {
			if (!ctx.matchesDomain(r.contextDomain)) {
				continue;
			}
			json item = {{"label", r.label}, {"shortcut", r.shortcut}, {"group", r.group}};
			if (!r.contextDomain.empty()) {
				item["domain"] = r.contextDomain;
			}
			if (r.isChecked) {
				item["checked"] = r.isChecked();
			}
			arr.push_back(std::move(item));
		}
		return arr;
	};
	auto editArr = [&](const std::vector<EditAction>& rows) {
		json arr = json::array();
		for (const auto& r : rows) {
			if (!ctx.matchesDomain(r.contextDomain)) {
				continue;
			}
			json item = {{"label", r.label},
						 {"shortcut", r.shortcut},
						 {"group", r.group},
						 {"enabled", r.isEnabled ? r.isEnabled() : true}};
			if (!r.contextDomain.empty()) {
				item["domain"] = r.contextDomain;
			}
			arr.push_back(std::move(item));
		}
		return arr;
	};
	json tools = json::array();
	for (const auto& t : cmds.toolActions()) {
		if (!ctx.matchesDomain(t.contextDomain)) {
			continue;
		}
		tools.push_back({{"id", t.id},
						 {"label", t.label},
						 {"shortcut", t.shortcut},
						 {"group", t.group},
						 {"domain", t.contextDomain},
						 {"active", t.isActive ? t.isActive() : false}});
	}
	json exports = json::array();
	for (const auto& e : cmds.exportActions()) {
		exports.push_back(e.first);
	}
	return json{{"file", menuArr(cmds.fileActions())},
				{"app", menuArr(cmds.appActions())},
				{"view", menuArr(cmds.viewActions())},
				{"edit", editArr(cmds.editActions())},
				{"image", editArr(cmds.imageActions())},
				{"item", editArr(cmds.itemActions())},
				{"tools", std::move(tools)},
				{"exports", std::move(exports)},
				{"recentFiles", cmds.recentFiles()},
				{"editMode", cmds.editMode()}};
}

json snapshotLayers(const std::vector<LayerRowDesc>& rows, const LayerHeaderOpts* header) {
	json arr = json::array();
	for (const auto& r : rows) {
		json item = {{"id", r.id},
					 {"name", r.name},
					 {"visible", r.visible},
					 {"locked", r.locked},
					 {"selected", r.selected},
					 {"depth", r.depth},
					 {"hasChildren", r.hasChildren},
					 {"expanded", r.expanded},
					 {"isGroup", r.isGroup},
					 {"clipped", r.clipped},
					 {"dimmed", r.dimmed}};
		if (r.hasColorChip) {
			item["color"] = {r.colorRgba[0], r.colorRgba[1], r.colorRgba[2], r.colorRgba[3]};
		}
		if (!r.badge.empty()) {
			item["badge"] = r.badge;
		}
		if (r.hasMask) {
			item["mask"] = {{"selected", r.maskSelected},
							{"disabled", r.maskDisabled},
							{"linked", r.maskLinked}};
		}
		arr.push_back(std::move(item));
	}
	json out = {{"layers", std::move(arr)}};
	if (header && header->anyEnabled()) {
		json h = json::object();
		if (header->showOpacity) {
			h["opacity"] = header->opacity;
		}
		if (header->showFillOpacity) {
			h["fillOpacity"] = header->fillOpacity;
		}
		if (header->showBlendMode) {
			h["blendMode"] = header->blendModeIndex;
		}
		out["header"] = std::move(h);
	}
	return out;
}

} // namespace gui
} // namespace rigkit
